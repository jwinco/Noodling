#include "fx/flight.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace fx {

namespace {

// The value after "key": inside one object [from, to). Returns nullptr if the
// key is not there.
const char* findValue(const char* from, const char* to, const char* key) {
  const size_t n = std::strlen(key);
  for (const char* p = from; p + n + 2 < to; ++p) {
    if (*p == '"' && std::strncmp(p + 1, key, n) == 0 && p[n + 1] == '"') {
      const char* v = p + n + 2;
      while (v < to && (*v == ' ' || *v == ':')) ++v;
      return v < to ? v : nullptr;
    }
  }
  return nullptr;
}

bool readNumber(const char* from, const char* to, const char* key, double* out) {
  const char* v = findValue(from, to, key);
  if (v == nullptr || !(std::isdigit(static_cast<unsigned char>(*v)) || *v == '-' || *v == '.')) return false;
  *out = std::strtod(v, nullptr);
  return true;
}

struct Airline {
  const char* iata;
  const char* icao;
  const char* name;
};

// The airlines that fly into Boise, and a few more.
constexpr Airline kAirlines[] = {
    {"WN", "SWA", "SOUTHWEST"}, {"AS", "ASA", "ALASKA"},    {"DL", "DAL", "DELTA"},
    {"UA", "UAL", "UNITED"},    {"AA", "AAL", "AMERICAN"},  {"F9", "FFT", "FRONTIER"},
    {"G4", "AAY", "ALLEGIANT"}, {"NK", "NKS", "SPIRIT"},    {"B6", "JBU", "JETBLUE"},
    {"MX", "MXY", "BREEZE"},    {"SY", "SCX", "SUN COUNTRY"}, {"HA", "HAL", "HAWAIIAN"},
    {"QX", "QXE", "HORIZON"},   {"OO", "SKW", "SKYWEST"},   {"AC", "ACA", "AIR CANADA"},
    {"WS", "WJA", "WESTJET"},
};

}  // namespace

int parseAircraft(const char* json, size_t length, Aircraft* out, int max) {
  const char* end = json + length;
  const char* p = json;
  // The "ac" list.
  const char* list = findValue(json, end, "ac");
  if (list == nullptr || *list != '[') return 0;
  p = list + 1;
  int count = 0;
  while (p < end && count < max) {
    while (p < end && *p != '{' && *p != ']') ++p;
    if (p >= end || *p == ']') break;
    // The extent of this object, minding nested braces and strings.
    const char* start = p;
    int depth = 0;
    bool inString = false;
    for (; p < end; ++p) {
      if (inString) {
        if (*p == '\\') ++p;
        else if (*p == '"') inString = false;
      } else if (*p == '"') {
        inString = true;
      } else if (*p == '{') {
        ++depth;
      } else if (*p == '}' && --depth == 0) {
        break;
      }
    }
    if (p >= end) break;  // cut off
    const char* stop = ++p;

    Aircraft a;
    const char* flight = findValue(start, stop, "flight");
    if (flight != nullptr && *flight == '"') {
      size_t n = 0;
      for (const char* c = flight + 1; c < stop && *c != '"' && n < kCallSignLength; ++c) {
        if (*c != ' ') a.callSign[n++] = *c;
      }
      a.callSign[n] = '\0';
    }
    double v;
    if (readNumber(start, stop, "lat", &a.lat) && readNumber(start, stop, "lon", &a.lon)) a.hasPosition = true;
    const char* alt = findValue(start, stop, "alt_baro");
    if (alt != nullptr && *alt == '"') {
      a.onGround = std::strncmp(alt, "\"ground\"", 8) == 0;
    } else if (readNumber(start, stop, "alt_baro", &v)) {
      a.altitudeFt = static_cast<float>(v);
    } else if (readNumber(start, stop, "alt_geom", &v)) {
      a.altitudeFt = static_cast<float>(v);
    }
    if (a.onGround) a.altitudeFt = kBoiseElevationFt;
    if (readNumber(start, stop, "gs", &v)) a.speedKt = static_cast<float>(v);
    if (readNumber(start, stop, "baro_rate", &v) || readNumber(start, stop, "geom_rate", &v)) {
      a.climbFpm = static_cast<float>(v);
    }
    if (readNumber(start, stop, "track", &v)) a.trackDeg = static_cast<float>(v);
    out[count++] = a;
  }
  return count;
}

bool parsePlane(const char* text, Aircraft* out) {
  Aircraft a;
  char callSign[16];
  double alt = 0, gs = 0, rate = 0, track = 0;
  int ground = 0;
  if (std::sscanf(text, "%15s %lf %lf %lf %lf %lf %lf %d", callSign, &a.lat, &a.lon, &alt, &gs, &rate, &track,
                  &ground) != 8) {
    return false;
  }
  std::snprintf(a.callSign, sizeof(a.callSign), "%s", callSign);
  a.hasPosition = true;
  a.onGround = ground != 0;
  a.altitudeFt = a.onGround ? kBoiseElevationFt : static_cast<float>(alt);
  a.speedKt = static_cast<float>(gs);
  a.climbFpm = static_cast<float>(rate);
  a.trackDeg = static_cast<float>(track);
  *out = a;
  return true;
}

bool toCallSign(const char* typed, char* out, size_t size) {
  // Capitals, no spaces or dashes.
  char clean[32];
  size_t n = 0;
  for (const char* c = typed; *c != '\0' && n < sizeof(clean) - 1; ++c) {
    if (std::isalnum(static_cast<unsigned char>(*c))) clean[n++] = static_cast<char>(std::toupper(*c));
  }
  clean[n] = '\0';
  if (n == 0 || size < 2) return false;

  // The digits at the end are the flight number; what comes before names the airline.
  size_t digits = n;
  while (digits > 0 && std::isdigit(static_cast<unsigned char>(clean[digits - 1]))) --digits;
  const char* number = clean + digits;
  char airline[24];
  std::memcpy(airline, clean, digits);
  airline[digits] = '\0';

  const char* icao = nullptr;
  for (const Airline& a : kAirlines) {
    char name[16];
    size_t k = 0;
    for (const char* c = a.name; *c != '\0'; ++c) {
      if (*c != ' ') name[k++] = *c;
    }
    name[k] = '\0';
    if (std::strcmp(airline, a.iata) == 0 || std::strcmp(airline, name) == 0) icao = a.icao;
  }
  // Flight numbers lose their leading zeros in call signs: WN 0512 is SWA512.
  while (*number == '0' && number[1] != '\0') ++number;
  if (icao != nullptr && *number != '\0') {
    std::snprintf(out, size, "%s%s", icao, number);
  } else {
    std::snprintf(out, size, "%s", clean);
  }
  return true;
}

float milesBetween(double lat1, double lon1, double lat2, double lon2) {
  constexpr double kRad = 3.14159265358979 / 180.0;
  const double dLat = (lat2 - lat1) * kRad, dLon = (lon2 - lon1) * kRad;
  const double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
                   std::cos(lat1 * kRad) * std::cos(lat2 * kRad) * std::sin(dLon / 2) * std::sin(dLon / 2);
  return static_cast<float>(3958.8 * 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a)));
}

const char* legName(Leg leg) {
  switch (leg) {
    case Leg::Unknown: return "LOOKING...";
    case Leg::Cruising: return "IN THE AIR";
    case Leg::Descending: return "DESCENDING";
    case Leg::Approach: return "APPROACHING";
    case Leg::Final: return "ON FINAL";
    case Leg::Landed: return "LANDED";
    case Leg::Elsewhere: return "NOT HEADED HERE";
  }
  return "";
}

Arrival arrivalOf(const Aircraft& plane) {
  Arrival a;
  if (!plane.hasPosition) return a;
  a.miles = milesBetween(plane.lat, plane.lon, kBoiseLat, kBoiseLon);
  a.heightFt = plane.altitudeFt - kBoiseElevationFt;
  if (a.heightFt < 0.0f) a.heightFt = 0.0f;
  if (plane.onGround) {
    a.leg = a.miles < 3.0f ? Leg::Landed : Leg::Elsewhere;
    a.minutes = a.leg == Leg::Landed ? 0.0f : -1.0f;
    return a;
  }
  if (plane.speedKt > 60.0f) {
    // Straight-line time plus a few minutes for the approach.
    a.minutes = a.miles / (plane.speedKt * 1.15f) * 60.0f + (a.miles > 15.0f ? 4.0f : 1.0f);
  }
  if (a.miles < 12.0f && a.heightFt < 4000.0f) {
    a.leg = Leg::Final;
  } else if (a.miles < 40.0f && a.heightFt < 12000.0f) {
    a.leg = Leg::Approach;
  } else if (plane.climbFpm < -500.0f) {
    a.leg = Leg::Descending;
  } else {
    a.leg = Leg::Cruising;
  }
  return a;
}

int nextToLand(const Aircraft* planes, int count) {
  int best = -1;
  float bestMiles = 1e9f;
  for (int i = 0; i < count; ++i) {
    const Arrival a = arrivalOf(planes[i]);
    const bool coming = !planes[i].onGround && planes[i].climbFpm < -200.0f && a.heightFt < 15000.0f;
    if (coming && a.miles < bestMiles) best = i, bestMiles = a.miles;
  }
  return best;
}

void FlightWatch::reset() {
  seenFlying_ = false;
  landed_ = false;
  arrival_ = Arrival();
}

bool FlightWatch::update(const Aircraft& plane) {
  arrival_ = arrivalOf(plane);
  if (arrival_.leg == Leg::Unknown) return false;
  if (!plane.onGround) {
    seenFlying_ = true;
    landed_ = false;
    return false;
  }
  if (arrival_.leg == Leg::Landed && seenFlying_ && !landed_) {
    landed_ = true;
    return true;
  }
  if (arrival_.leg == Leg::Landed) landed_ = true;  // already down when we started looking
  return false;
}

}  // namespace fx
