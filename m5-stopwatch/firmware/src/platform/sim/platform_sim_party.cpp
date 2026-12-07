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
// show that pattern from then on.
const char* crewEvents() { return std::getenv("STOPWATCH_CREW_EVENTS"); }
bool crewEventsAsked() { return crewEvents() != nullptr; }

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

void crewSend(const uint8_t*, size_t) {}

size_t crewReceive(uint8_t* data, size_t size, uint8_t from[6], int* rssi) {
  if (!crewOn || !crewWanted()) return 0;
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
  if (&f == &kFriends[0]) {
    mollyEvents(t, &m);
  } else {
    // Justin shows what Molly shows.
    fx::CrewMessage molly;
    mollyEvents(t, &molly);
    m.pattern = molly.pattern;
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

int batteryPercent(bool* charging) {
  *charging = false;
  const int drained = static_cast<int>(millis() / 60000);  // a percent a minute
  return drained < 75 ? 80 - drained : 5;
}

}  // namespace platform
