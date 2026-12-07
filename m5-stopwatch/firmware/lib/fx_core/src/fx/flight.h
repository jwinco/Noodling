// Following a flight into Boise from live aircraft positions.
//
// The positions come from adsb.lol, a free, community-run feed of the radio
// beacons planes send out (ADS-B), which needs no account or key:
//   https://api.adsb.lol/v2/callsign/SWA1234       one flight by its call sign
//   https://api.adsb.lol/v2/point/LAT/LON/MILES    everything near a place
// Both answer with JSON in the ADSBExchange v2 layout: {"ac":[{...}, ...]}.
#pragma once

#include <cstddef>
#include <cstdint>

namespace fx {

// Boise Airport (BOI).
constexpr double kBoiseLat = 43.5644;
constexpr double kBoiseLon = -116.2228;
constexpr float kBoiseElevationFt = 2871.0f;

constexpr size_t kCallSignLength = 8;

struct Aircraft {
  char callSign[kCallSignLength + 1] = "";  // "SWA1234"
  double lat = 0.0, lon = 0.0;
  bool hasPosition = false;
  bool onGround = false;
  float altitudeFt = 0.0f;   // above sea level
  float speedKt = 0.0f;      // over the ground
  float climbFpm = 0.0f;     // negative when descending
  float trackDeg = 0.0f;     // which way it is heading, 0 north, 90 east
};

// Reads up to `max` aircraft from an adsb.lol answer. Aircraft cut off at the
// end of a truncated answer are skipped. Returns how many were read.
int parseAircraft(const char* json, size_t length, Aircraft* out, int max);

// Reads a position the phone sent: "SWA1234 43.7 -116.4 9000 250 -1500 225 0"
// (call sign, latitude, longitude, feet, knots, feet a minute, heading, and 1
// if on the ground). Returns false if any part is missing.
bool parsePlane(const char* text, Aircraft* out);

// Turns a flight number as people write it ("WN 1234", "Alaska 512") into the
// call sign the plane sends ("SWA1234"), for the airlines that fly into
// Boise. Anything else is kept as typed, without spaces, in capitals: type
// the call sign itself for those (FlightAware shows it). Returns false if
// nothing usable was typed.
bool toCallSign(const char* typed, char* out, size_t size);

// Statute miles between two places.
float milesBetween(double lat1, double lon1, double lat2, double lon2);

// Where a flight is on its way into Boise.
enum class Leg { Unknown, Cruising, Descending, Approach, Final, Landed, Elsewhere };
const char* legName(Leg leg);

struct Arrival {
  Leg leg = Leg::Unknown;
  float miles = 0.0f;       // from the airport
  float minutes = -1.0f;    // to touchdown, roughly; -1 when it can't say
  float heightFt = 0.0f;    // above the airport
};

// Sizes up `plane` as a flight coming into Boise.
Arrival arrivalOf(const Aircraft& plane);

// Of `count` aircraft near Boise, the one landing next: descending toward the
// airport, the closest first. Returns -1 if none is.
int nextToLand(const Aircraft* planes, int count);

// Follows one flight from answer to answer and says when it has landed: on
// the ground near the airport, after having been seen in the air.
class FlightWatch {
 public:
  void reset();
  // A fresh position. Returns true the moment it lands.
  bool update(const Aircraft& plane);
  bool landed() const { return landed_; }
  const Arrival& arrival() const { return arrival_; }

 private:
  bool seenFlying_ = false;
  bool landed_ = false;
  Arrival arrival_;
};

}  // namespace fx
