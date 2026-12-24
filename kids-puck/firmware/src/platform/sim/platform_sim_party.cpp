// Stand-ins for the radios and the clock in the simulator: a pretend crew, a
// pretend phone fed from STOPWATCH_PHONE, and a pretend flight into Boise.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

#include "fx/crew.h"
#include "fx/flight.h"
#include "fx/petlink.h"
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

// ------------------------------------------------------- the sibling ---
// STOPWATCH_SIBLING=<name> puts the other kid's watch right next to this one
// (Kids Puck update 8), on its pet screen, with a pet of its own; it takes
// this watch's pet in when it visits. STOPWATCH_SIBLING_EVENTS="visit@5,
// home@40,bump@12,sticker:2@20,care:0@25,away@50" has it, at those seconds:
// send its pet over, call it home, feel a bump (shake this watch at the same
// time with STOPWATCH_SHAKE=12-12.5 to match it), send a sticker (0 heart,
// 1 star, 2 flower, 3 rainbow), feed (0), water (1), play with (2) or pat
// (3) this watch's pet while it visits, and walk out of range. Update 9:
// "sleep@t" puts its pet to bed ("wake@t" wakes it), "dance@t" has it
// dance ("still@t" stops), "sheep:12@t" has it on Sleepy Sheep with 12
// counted, a sheep every 5 seconds. Update 17: "play:2@t" starts a game
// together during a visit (0 hug, 1 catch, 2 dance, 3 bubbles).
// STOPWATCH_SIBLING_HUE=<0-255> colours its pet; STOPWATCH_SIBLING_KIND=1
// makes it Paws.
const uint8_t kSiblingId[6] = {0x02, 0, 0, 0, 0, 0x42};
const uint8_t kSimMe[6] = {0x02, 0, 0, 0, 0, 0x99};
fx::PetLink sibling;
bool siblingReady = false;
uint32_t siblingLastMs = 0, siblingNextMs = 0;
bool siblingAway = false;
std::string siblingDone;  // the events already done, by index

const char* siblingName() { return std::getenv("STOPWATCH_SIBLING"); }

void siblingEvents(float t) {
  const char* p = std::getenv("STOPWATCH_SIBLING_EVENTS");
  int index = 0;
  while (p != nullptr && *p != '\0') {
    char kind[16] = "";
    int value = 0;
    float at = 0.0f;
    if (std::sscanf(p, "%15[a-z]:%d@%f", kind, &value, &at) != 3) {
      value = 0;
      std::sscanf(p, "%15[a-z]@%f", kind, &at);
    }
    if (static_cast<int>(siblingDone.size()) <= index) siblingDone.resize(index + 1, '0');
    if (t >= at && siblingDone[index] == '0') {
      siblingDone[index] = '1';
      if (std::strcmp(kind, "visit") == 0) sibling.visit(true);
      if (std::strcmp(kind, "home") == 0) sibling.callHome();
      if (std::strcmp(kind, "bump") == 0) sibling.bump();
      if (std::strcmp(kind, "sticker") == 0) sibling.sendSticker(value);
      if (std::strcmp(kind, "care") == 0) sibling.careForGuest(value);
      if (std::strcmp(kind, "play") == 0) sibling.playTogether(value);
      if (std::strcmp(kind, "away") == 0) siblingAway = true;
      if (std::strcmp(kind, "sleep") == 0) sibling.me.asleep = true;
      if (std::strcmp(kind, "wake") == 0) sibling.me.asleep = false;
      if (std::strcmp(kind, "dance") == 0) sibling.me.dancing = true;
      if (std::strcmp(kind, "still") == 0) sibling.me.dancing = false;
      if (std::strcmp(kind, "sheep") == 0) {
        sibling.me.onSheep = true;
        sibling.me.sheep = static_cast<uint16_t>(value);
      }
    }
    p = std::strchr(p, ',');
    if (p != nullptr) ++p;
    ++index;
  }
}

// One beacon from the sibling's watch, if one is due.
size_t siblingBeacon(uint8_t* data, size_t size, uint8_t from[6], int* rssi) {
  const char* name = siblingName();
  if (name == nullptr) return 0;
  const uint32_t now = platform::millis();
  if (!siblingReady) {
    sibling.reset(kSiblingId, fx::crewHash(fx::kDefaultCrewCode));
    const char* hue = std::getenv("STOPWATCH_SIBLING_HUE");
    sibling.me.hue = static_cast<uint8_t>(hue != nullptr ? std::atoi(hue) : 150);
    siblingReady = true;
    siblingLastMs = now;
  }
  const float dt = (now - siblingLastMs) * 0.001f;
  sibling.update(dt, true);
  siblingLastMs = now;
  if (sibling.me.dancing) sibling.me.dancePhase = std::fmod(sibling.me.dancePhase + dt / fx::PetLink::kDancePeriod, 1.0f);
  if (sibling.me.onSheep) {
    sibling.me.sheepPhase += dt / 5.0f;
    if (sibling.me.sheepPhase >= 1.0f) sibling.me.sheepPhase -= 1.0f;
    const bool past = sibling.me.sheepPhase > 0.67f;
    static bool wasPast = false;
    if (past && !wasPast) ++sibling.me.sheep;
    wasPast = past;
    sibling.me.sheepSettle = std::fmin(1.0f, sibling.me.sheepSettle + dt / 180.0f);
  }
  siblingEvents(now * 0.001f);
  if (siblingAway) return 0;
  if (now < siblingNextMs && !sibling.sendNow()) return 0;
  siblingNextMs = now + 300;
  const char* kind = std::getenv("STOPWATCH_SIBLING_KIND");
  const fx::PetBeacon b = sibling.beacon(name, sibling.me.stage, sibling.me.hue, sibling.me.asleep,
                                         static_cast<uint8_t>(kind != nullptr ? std::atoi(kind) : 0));
  std::memcpy(from, kSiblingId, 6);
  *rssi = -48;
  return fx::encodePet(b, data, size);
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

void crewStats(uint32_t* sendErrors, uint32_t* dropped, int* channel) { *sendErrors = 0, *dropped = 0, *channel = 1; }

bool crewStart() {
  crewOn = true;
  return true;
}

void crewStop() { crewOn = false; }

void crewId(uint8_t id[6]) {
  const uint8_t me[6] = {0x02, 0, 0, 0, 0, 0x99};
  std::memcpy(id, me, 6);
}

void crewSend(const uint8_t* data, size_t size) {
  fx::PetBeacon pet;
  if (fx::decodePet(data, size, &pet)) {
    if (siblingReady && !siblingAway) sibling.hear(kSimMe, -48, pet);
    return;
  }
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

size_t crewReceive(uint8_t* data, size_t size, uint8_t from[6], int* rssi) {
  if (!crewOn) return 0;
  const size_t pet = siblingBeacon(data, size, from, rssi);
  if (pet > 0) return pet;
  if (!crewWanted()) return 0;
  const uint32_t now = millis();
  if (now < nextFriendMs) return 0;
  // One message every half second, taking turns.
  nextFriendMs = now + 500;
  const Friend& f = kFriends[nextFriend];
  nextFriend = (nextFriend + 1) % 2;
  const float t = now * 0.001f;
  fx::CrewMessage m;
  m.crew = fx::crewHash(fx::kDefaultCrewCode);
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

void phoneRename(const char* deviceName) { std::printf("Bluetooth renamed: %s\n", deviceName); }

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
  // Update 38: STOPWATCH_NO_TIME=1 is a puck whose time was never set
  // (until the phone sends one).
  static const bool noTime = std::getenv("STOPWATCH_NO_TIME") != nullptr;
  if (noTime && clockOffset == 0) return false;
  *utcSeconds = static_cast<int64_t>(std::time(nullptr)) + clockOffset;
  return true;
}

void clockSet(int64_t utcSeconds) { clockOffset = utcSeconds - static_cast<int64_t>(std::time(nullptr)); }

int batteryPercent(bool* charging) {
  *charging = false;
  // STOPWATCH_BATTERY=<percent>, with a c on the end for charging ("35c").
  if (const char* b = std::getenv("STOPWATCH_BATTERY")) {
    *charging = std::strchr(b, 'c') != nullptr;
    return std::atoi(b);
  }
  const int drained = static_cast<int>(millis() / 60000);  // a percent a minute
  return drained < 75 ? 80 - drained : 5;
}

int batteryMilliVolts() {
  static uint32_t last = millis();
  static double mv = 4100.0;
  const uint32_t now = millis();
  mv -= (now - last) * 0.001 * (crewOn ? 3.0 : 2.0);
  last = now;
  return mv > 3300.0 ? static_cast<int>(mv) : 3300;
}

void setFastCharge(bool on) { logf("charge current %s (pretend)", on ? "425 mA (fast)" : "185 mA"); }

}  // namespace platform
