// Stand-ins for the radios and the clock in the simulator: a pretend crew, a
// pretend phone fed from STOPWATCH_PHONE, and a pretend flight into Boise.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

#include "app/Version.h"
#include "fx/crew.h"
#include "fx/flight.h"
#include "platform/Platform.h"

namespace {

// ---------------------------------------------------------------- the crew ---
bool crewOn = false;
uint32_t nextFriendMs = 0;
int nextFriend = 0;

struct Friend {
  const char* name;
  uint8_t id[6];
  float period, phase;  // how their signal wanders, in seconds
};
const Friend kFriends[] = {
    {"Molly", {0x02, 0, 0, 0, 0, 1}, 23.0f, 0.0f},
    {"Justin", {0x02, 0, 0, 0, 0, 2}, 31.0f, 2.0f},
};

// STOPWATCH_CREW_EVENTS="note:3@4,meet@6,help@8-14,fell@10,shout@12,fun:11@2"
// has Molly do things at those times (seconds from the start): send a
// ready-made message (by number), a meet-up spot, ask for help (from-to),
// fall, ask this watch to strobe, set her fun level. With it, she doesn't
// call. "cue:2@5" has her start a swarm cue (fx::Cue, 2 is the wave),
// "cue:6:170@5" Colour with hue 170, and "show:49@3" has her (and Justin)
// show that pattern from then on. "lead@3" has her lead (follow the leader),
// "mood:40@2" pick a mood colour (Justin picks one a little round the wheel),
// and "potato@3" start a hot potato game holding it; whoever of them holds it
// throws it to this watch two seconds later. On Heartbeat they send a tempo,
// and their firefly clocks fall into step with this watch's.
const char* crewEvents() { return std::getenv("STOPWATCH_CREW_EVENTS"); }
bool crewEventsAsked() { return crewEvents() != nullptr; }

float potatoAskedAt = -1.0f;

// What this watch last sent, and the swarm the pretend friends play along with.
fx::CrewMessage mine;
float mineAt = 0.0f;
fx::Potato simPotato;
float potatoHeldAt = 0.0f, potatoEndsAt = 0.0f;
bool potatoStarted = false;
fx::FireflyClock flies[2];
float fliesAt = -1.0f;
constexpr uint16_t kFireflies = 53, kHeartbeat = 54;

void mollyEvents(float t, fx::CrewMessage* m) {
  const char* p = crewEvents();
  while (p != nullptr && *p != '\0') {
    char kind[16] = "";
    int value = 0, value2 = 0;
    float at = 0.0f, until = 1e9f;
    const char* at_ = std::strchr(p, '@');
    if (at_ == nullptr) break;
    std::snprintf(kind, sizeof(kind), "%.*s", static_cast<int>(at_ - p), p);
    char* colon = std::strchr(kind, ':');
    if (colon != nullptr) {
      value = std::atoi(colon + 1);
      const char* second = std::strchr(colon + 1, ':');
      if (second != nullptr) value2 = std::atoi(second + 1);
      *colon = '\0';
    }
    char* end = nullptr;
    at = std::strtof(at_ + 1, &end);
    if (end != nullptr && *end == '-') until = std::strtof(end + 1, &end);
    if (t >= at) {
      if (std::strcmp(kind, "note") == 0) {
        m->note = static_cast<uint8_t>(value);
        m->notes += 1;
      } else if (std::strcmp(kind, "meet") == 0) {
        std::snprintf(m->meet, sizeof(m->meet), "%s", "9:00 & Esplanade");
        m->meets += 1;
      } else if (std::strcmp(kind, "help") == 0) {
        m->help = m->help || t < until;
      } else if (std::strcmp(kind, "fell") == 0) {
        m->falls += 1;
      } else if (std::strcmp(kind, "shout") == 0) {
        const uint8_t me[6] = {0x02, 0, 0, 0, 0, 0x99};
        m->shoutTo = fx::idHash(me);
        m->shouts += 1;
      } else if (std::strcmp(kind, "fun") == 0) {
        m->fun = static_cast<uint8_t>(value);
      } else if (std::strcmp(kind, "cue") == 0) {
        m->cue = static_cast<uint8_t>(value);
        m->cueArg = static_cast<uint8_t>(value2);
        m->cues += 1;
        const float age = t - at;
        m->cueAgeMs = static_cast<uint16_t>(age > 60.0f ? 60000.0f : age * 1000.0f);
      } else if (std::strcmp(kind, "show") == 0) {
        m->pattern = static_cast<uint16_t>(value);
      } else if (std::strcmp(kind, "lead") == 0) {
        m->leading = t < until;
        m->leads = 1;
      } else if (std::strcmp(kind, "mood") == 0) {
        m->mood = static_cast<uint8_t>(value);
      } else if (std::strcmp(kind, "potato") == 0) {
        potatoAskedAt = at;
      }
    }
    p = std::strchr(p, ',');
    if (p != nullptr) ++p;
  }
}

bool crewWanted() {
  const char* v = std::getenv("STOPWATCH_CREW");
  return v == nullptr || std::strcmp(v, "off") != 0;
}

// ------------------------------------------------------------ the phone ---
std::string phoneInput;
bool phoneFed = false;

// ----------------------------------------------------------- the flight ---
bool wifiOn = false;
platform::FetchState fetchNow = platform::FetchState::Idle;
std::string answer;
uint32_t firstLookupMs = 0;
bool lookedUp = false;
int64_t clockOffset = 0;

// A pretend Southwest flight in from the north-east, landing about 16
// seconds after the first look-up.
std::string pretendFlight(const char* callSign) {
  const float t = (platform::millis() - firstLookupMs) * 0.001f;
  constexpr float kLanding = 16.0f;
  const float left = kLanding - t;  // seconds to touchdown
  char json[512];
  if (left <= 0.0f) {
    std::snprintf(json, sizeof(json),
                  "{\"ac\":[{\"hex\":\"a1b2c3\",\"flight\":\"%-8s\",\"alt_baro\":\"ground\",\"gs\":18,"
                  "\"lat\":%.4f,\"lon\":%.4f}],\"msg\":\"No error\"}",
                  callSign, fx::kBoiseLat + 0.003, fx::kBoiseLon);
  } else {
    // 60 miles out at the start, coming down a straight line.
    const float miles = 60.0f * left / kLanding;
    const double lat = fx::kBoiseLat + miles * 0.0102 * 0.7;
    const double lon = fx::kBoiseLon + miles * 0.0141 * 0.7;
    const float alt = fx::kBoiseElevationFt + miles * 110.0f;
    std::snprintf(json, sizeof(json),
                  "{\"ac\":[{\"hex\":\"a1b2c3\",\"flight\":\"%-8s\",\"alt_baro\":%.0f,\"gs\":%.0f,"
                  "\"track\":225,\"baro_rate\":-1600,\"lat\":%.5f,\"lon\":%.5f}],\"msg\":\"No error\"}",
                  callSign, alt, 140.0f + miles * 4.0f, lat, lon);
  }
  return json;
}

}  // namespace

namespace platform {

bool crewStart() {
  crewOn = true;
  return true;
}

void crewStop() { crewOn = false; }

void crewId(uint8_t id[6]) {
  const uint8_t me[6] = {0x02, 0, 0, 0, 0, 0x99};
  std::memcpy(id, me, 6);
}

uint32_t simSent = 0, simHeard = 0;

void crewSend(const uint8_t* data, size_t size) {
  if (crewOn) ++simSent;
  fx::CrewMessage m;
  if (!fx::decodeCrew(data, size, &m)) return;
  const float t = millis() * 0.001f;
  mine = m;
  mineAt = t;
  if (m.potato.game != 0 && simPotato.olderThan(m.potato)) {
    simPotato = m.potato;
    potatoHeldAt = t;
    potatoEndsAt = t + m.potato.leftDs * 0.1f;
  }
}

CrewRadioStats crewStats() {
  CrewRadioStats stats;
  stats.on = crewOn;
  stats.channel = crewOn ? 1 : 0;
  stats.sent = simSent;
  stats.out = simSent;
  stats.awake = crewOn;
  stats.heard = simHeard;
  return stats;
}

size_t crewReceive(uint8_t* data, size_t size, uint8_t from[6], int* rssi) {
  if (!crewOn || !crewWanted()) return 0;
  const uint32_t now = millis();
  if (now < nextFriendMs) return 0;
  // One message every half second, taking turns.
  nextFriendMs = now + 500;
  ++simHeard;
  const Friend& f = kFriends[nextFriend];
  nextFriend = (nextFriend + 1) % 2;
  const float t = now * 0.001f;
  fx::CrewMessage m;
  m.crew = fx::crewHash(PUCK_CREW_CODE);  // the pretend crew shares the build's code
  std::strcpy(m.name, f.name);
  m.calls = (&f == &kFriends[0] && t > 6.0f && !crewEventsAsked()) ? 1 : 0;  // Molly calls once, after 6 seconds
  const int who = &f == &kFriends[0] ? 0 : 1;
  if (who == 0) {
    mollyEvents(t, &m);
  } else {
    // Justin shows what Molly shows.
    fx::CrewMessage molly;
    mollyEvents(t, &molly);
    m.pattern = molly.pattern;
    if (molly.mood != 0) m.mood = static_cast<uint8_t>(1 + (molly.mood - 1 + 30) % 254);
  }
  if (m.pattern == kHeartbeat) m.bpm = who == 0 ? 126 : 122;

  // Fireflies: each friend's clock pulled toward the other's and, while it
  // shows Fireflies, this watch's.
  if (fliesAt < 0.0f) {
    flies[0].setPhase(0.3f);
    flies[1].setPhase(0.75f);
    fliesAt = t;
  }
  const float dt = t - fliesAt;
  fliesAt = t;
  for (int k = 0; k < 2; ++k) {
    float others[2];
    int n = 0;
    others[n++] = flies[1 - k].phase();
    if (mine.pattern == kFireflies) {
      const float p = mine.phase / 255.0f + (t - mineAt) / fx::FireflyClock::kPeriod;
      others[n++] = p - std::floor(p);
    }
    for (float s = 0.0f; s < dt; s += 0.02f) flies[k].update(0.02f < dt - s ? 0.02f : dt - s, others, n);
  }
  m.phase = static_cast<uint8_t>(flies[who].phase() * 255.0f);

  // Hot potato: Molly starts one if asked; whoever holds it throws it here.
  const uint32_t friendHash = fx::idHash(f.id);
  if (potatoAskedAt >= 0.0f && t >= potatoAskedAt && !potatoStarted) {
    potatoStarted = true;
    simPotato.game = static_cast<uint16_t>(mine.potato.game + 1);
    simPotato.pass = 0;
    simPotato.holder = fx::idHash(kFriends[0].id);
    potatoHeldAt = t;
    potatoEndsAt = t + 11.0f;
  }
  if (simPotato.game != 0) {
    const float left = potatoEndsAt - t;
    simPotato.leftDs = static_cast<uint16_t>(left > 0.0f ? std::ceil(left * 10.0f) : 0.0f);
    if (simPotato.holder == friendHash && simPotato.leftDs > 0 && t - potatoHeldAt > 2.0f) {
      const uint8_t me[6] = {0x02, 0, 0, 0, 0, 0x99};
      simPotato.holder = fx::idHash(me);
      simPotato.pass = static_cast<uint16_t>(simPotato.pass + 1);
      potatoHeldAt = t;
    }
    m.potato = simPotato;
  }
  std::memcpy(from, f.id, 6);
  *rssi = static_cast<int>(-72.0f + 22.0f * std::sin(6.2832f * (t / f.period) + f.phase));
  return fx::encodeCrew(m, data, size);
}

void phoneStart(const char*) {
  const char* lines = std::getenv("STOPWATCH_PHONE");
  if (lines != nullptr && !phoneFed) {
    phoneInput = lines;
    for (char& c : phoneInput) {
      if (c == ';') c = '\n';
    }
    phoneInput += '\n';
    phoneFed = true;
  }
}

void phoneStop() {}

void phoneRename(const char* deviceName) { std::printf("Bluetooth name: %s\n", deviceName); }

void powerOff() {
  std::printf("Turned off\n");
  std::exit(0);
}

bool phoneConnected() { return phoneFed; }

size_t phoneRead(char* data, size_t size) {
  const size_t n = phoneInput.size() < size ? phoneInput.size() : size;
  std::memcpy(data, phoneInput.data(), n);
  phoneInput.erase(0, n);
  return n;
}

void phoneWrite(const char* line) { logf("to phone: %s", line); }

void wifiStart(const char*, const char*) { wifiOn = true; }
void wifiStop() { wifiOn = false; }
bool wifiConnected() { return wifiOn; }

bool fetchStart(const char* url) {
  if (!wifiOn) return false;
  if (!lookedUp) {
    lookedUp = true;
    firstLookupMs = millis();
  }
  const char* callSign = std::strstr(url, "/callsign/");
  answer = pretendFlight(callSign != nullptr ? callSign + 10 : "SWA1234");
  fetchNow = FetchState::Done;
  return true;
}

FetchState fetchState() { return fetchNow; }

const char* fetchResult(size_t* length) {
  *length = answer.size();
  return answer.c_str();
}

bool clockNow(int64_t* utcSeconds) {
  *utcSeconds = static_cast<int64_t>(std::time(nullptr)) + clockOffset;
  return true;
}

void clockSet(int64_t utcSeconds) { clockOffset = utcSeconds - static_cast<int64_t>(std::time(nullptr)); }

// STOPWATCH_CHARGING=<from>-<to> pretends the watch is on the charger
// between those seconds (update 53, for the battery timer).
int batteryPercent(bool* charging) {
  *charging = false;
  if (const char* window = std::getenv("STOPWATCH_CHARGING")) {
    double from = 0.0;
    double to = 0.0;
    const double t = millis() / 1000.0;
    if (std::sscanf(window, "%lf-%lf", &from, &to) == 2 && t >= from && t < to) *charging = true;
  }
  // STOPWATCH_BATTERY=<percent>: start the pretend battery there (update 58,
  // to try Fast charge, which works only below 80%).
  static const int full = [] {
    const char* start = std::getenv("STOPWATCH_BATTERY");
    const int v = start ? std::atoi(start) : 80;
    return v >= 0 && v <= 100 ? v : 80;  // update 70: 0 to 5 too, to try Off at 3%
  }();
  const int drained = static_cast<int>(millis() / 60000);  // a percent a minute
  const int floor = full < 5 ? full : 5;
  return full - drained > floor ? full - drained : floor;
}

void setPortPower(bool on) { logf("port 5V %s (pretend)", on ? "on" : "off"); }
void setFastCharge(bool on) { logf("charge current %s (pretend)", on ? "425 mA (fast)" : "185 mA"); }

}  // namespace platform
