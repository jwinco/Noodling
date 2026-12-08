// The sun and the moon, worked out on the watch with no internet: sunrise,
// sunset and the moon's phase. Also the dates the Easter eggs look for. No
// hardware or graphics dependencies, so it unit-tests on the host.
#pragma once

#include <cstddef>
#include <cstdint>

namespace fx {

// Where the sky is worked out for, until the phone page sends where it is.
constexpr double kHomeLat = 43.6150;   // Boise
constexpr double kHomeLon = -116.2023;

// Sunrise and sunset on a date, in minutes after local midnight, for a place
// (degrees, east positive) and the minutes local time is ahead of UTC. False
// when the sun doesn't rise or set that day (near the poles). Accurate to a
// couple of minutes (NOAA's simplified method).
bool sunTimes(int year, int month, int day, double lat, double lon, int utcOffsetMinutes, int* sunrise,
              int* sunset);

// The moon's age as a fraction of its cycle: 0 new, 0.25 first quarter, 0.5
// full, 0.75 last quarter. `utcSeconds` since 1970.
float moonPhase(int64_t utcSeconds);
const char* moonName(float phase);  // "Full moon"

// The day of the week, 0 Sunday to 6 Saturday.
int weekdayOf(int year, int month, int day);

// Burning Man's burn night: the Saturday before Labor Day (the first Monday
// in September).
bool isBurnNight(int year, int month, int day);

// Birthdays typed on the phone page: "Molly 03-14|John 07-02". Writes the
// name of whoever's birthday it is into `name` and returns true, or false if
// it is nobody's.
bool birthdayToday(const char* list, int month, int day, char* name, size_t size);

// The secret code, as a list of presses ('A' or 'B'), newest last. True when
// the last presses spell it: B B A A B A.
bool secretCode(const char* presses);

}  // namespace fx
