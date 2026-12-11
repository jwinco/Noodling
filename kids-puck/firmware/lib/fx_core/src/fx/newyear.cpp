#include "fx/newyear.h"

#include <cstdio>

#include "fx/party.h"
#include "fx/rampage.h"

namespace fx {

namespace {
int64_t midnightStarting(int year) { return daysFromCivil(year, 1, 1) * 86400; }
}  // namespace

NewYearStatus newYearStatus(int64_t localSeconds) {
  const LocalTime t = localTimeOf(localSeconds);
  NewYearStatus s;
  const int64_t thisYear = midnightStarting(t.year);
  if (localSeconds - thisYear < kNewYearParty) {
    s.phase = NewYearStatus::Phase::Celebrating;
    s.sinceMidnight = localSeconds - thisYear;
    s.year = t.year;
    return s;
  }
  s.phase = NewYearStatus::Phase::Counting;
  s.year = t.year + 1;
  s.secondsLeft = midnightStarting(t.year + 1) - localSeconds;
  return s;
}

bool newYearStruck(int64_t before, int64_t now) {
  if (now <= before) return false;
  const int64_t midnight = midnightStarting(localTimeOf(now).year);
  return before < midnight && now >= midnight;
}

void formatNewYear(int64_t seconds, char* out, size_t size) {
  if (seconds < 0) seconds = 0;
  const long long d = seconds / 86400, h = seconds / 3600 % 24, m = seconds / 60 % 60, s = seconds % 60;
  if (d > 0) {
    std::snprintf(out, size, "%lldd %02lld:%02lld:%02lld", d, h, m, s);
  } else if (h > 0) {
    std::snprintf(out, size, "%lld:%02lld:%02lld", h, m, s);
  } else if (m > 0) {
    std::snprintf(out, size, "%lld:%02lld", m, s);
  } else {
    std::snprintf(out, size, "%lld", s);
  }
}

}  // namespace fx
