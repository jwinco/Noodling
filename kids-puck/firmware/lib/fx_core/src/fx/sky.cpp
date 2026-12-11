#include "fx/sky.h"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace fx {

namespace {

constexpr double kPi = 3.14159265358979;
constexpr double kRad = kPi / 180.0;

int dayOfYear(int year, int month, int day) {
  static const int kStart[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
  const bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
  return kStart[month - 1] + day + (leap && month > 2 ? 1 : 0);
}

}  // namespace

bool sunTimes(int year, int month, int day, double lat, double lon, int utcOffsetMinutes, int* sunrise,
              int* sunset) {
  const bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
  const double g = 2.0 * kPi / (leap ? 366.0 : 365.0) * (dayOfYear(year, month, day) - 1);
  // The equation of time (minutes) and the sun's declination (radians).
  const double eqTime = 229.18 * (0.000075 + 0.001868 * std::cos(g) - 0.032077 * std::sin(g) -
                                  0.014615 * std::cos(2 * g) - 0.040849 * std::sin(2 * g));
  const double decl = 0.006918 - 0.399912 * std::cos(g) + 0.070257 * std::sin(g) - 0.006758 * std::cos(2 * g) +
                      0.000907 * std::sin(2 * g) - 0.002697 * std::cos(3 * g) + 0.00148 * std::sin(3 * g);
  // The hour angle with the sun's centre 0.833 degrees below the horizon.
  const double cosH = std::cos(90.833 * kRad) / (std::cos(lat * kRad) * std::cos(decl)) -
                      std::tan(lat * kRad) * std::tan(decl);
  if (cosH < -1.0 || cosH > 1.0) return false;
  const double h = std::acos(cosH) / kRad;
  const double noon = 720.0 - 4.0 * lon - eqTime + utcOffsetMinutes;
  *sunrise = static_cast<int>(std::lround(noon - 4.0 * h));
  *sunset = static_cast<int>(std::lround(noon + 4.0 * h));
  return true;
}

float moonPhase(int64_t utcSeconds) {
  // A new moon on 6 January 2000 at 18:14 UTC, and the average cycle.
  constexpr double kNewMoon = 947182440.0;
  constexpr double kCycle = 29.530588853 * 86400.0;
  double age = std::fmod((static_cast<double>(utcSeconds) - kNewMoon) / kCycle, 1.0);
  if (age < 0.0) age += 1.0;
  return static_cast<float>(age);
}

const char* moonName(float p) {
  if (p < 0.03f || p >= 0.97f) return "New moon";
  if (p < 0.22f) return "Waxing crescent";
  if (p < 0.28f) return "First quarter";
  if (p < 0.47f) return "Waxing gibbous";
  if (p < 0.53f) return "Full moon";
  if (p < 0.72f) return "Waning gibbous";
  if (p < 0.78f) return "Last quarter";
  return "Waning crescent";
}

int weekdayOf(int year, int month, int day) {
  // Sakamoto's method.
  static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
  if (month < 3) year -= 1;
  return (year + year / 4 - year / 100 + year / 400 + t[month - 1] + day) % 7;
}

bool isBurnNight(int year, int month, int day) {
  const int firstMonday = 1 + (8 - weekdayOf(year, 9, 1)) % 7;  // in September
  const int burn = firstMonday - 2;
  if (burn >= 1) return month == 9 && day == burn;
  return month == 8 && day == 31 + burn;
}

bool birthdayToday(const char* list, int month, int day, char* name, size_t size) {
  const char* p = list;
  while (p != nullptr && *p != '\0') {
    while (*p == ' ' || *p == '|') ++p;
    const char* end = std::strchr(p, '|');
    const size_t length = end != nullptr ? static_cast<size_t>(end - p) : std::strlen(p);
    char entry[48];
    std::snprintf(entry, sizeof(entry), "%.*s", static_cast<int>(length), p);
    // The date is the last word: MM-DD.
    char* space = std::strrchr(entry, ' ');
    int m = 0, d = 0;
    if (space != nullptr && std::sscanf(space + 1, "%d-%d", &m, &d) == 2 && m == month && d == day) {
      *space = '\0';
      std::snprintf(name, size, "%s", entry);
      return true;
    }
    p = end;
  }
  return false;
}

bool secretCode(const char* presses) {
  const size_t n = std::strlen(presses);
  return n >= 6 && std::strcmp(presses + n - 6, "BBAABA") == 0;
}

}  // namespace fx
