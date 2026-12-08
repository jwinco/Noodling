// New Year's Eve: how long until midnight on the 1st of January, and the
// first hour of the new year, when every Puck celebrates. No hardware or
// graphics dependencies, so it unit-tests on the host.
#pragma once

#include <cstddef>
#include <cstdint>

namespace fx {

struct NewYearStatus {
  enum class Phase { Counting, Celebrating };
  Phase phase = Phase::Counting;
  int64_t secondsLeft = 0;    // until midnight, while Counting
  int64_t sinceMidnight = 0;  // seconds into the new year, while Celebrating
  int year = 0;               // the year coming, or just come
};

// The celebration lasts this long into the 1st of January, in seconds.
constexpr int64_t kNewYearParty = 3600;

// Where `localSeconds` (local time, as seconds since 1970) stands.
NewYearStatus newYearStatus(int64_t localSeconds);

// True when midnight on New Year's Eve falls after `before` and by `now`.
bool newYearStruck(int64_t before, int64_t now);

// The time left as the countdown shows it: "12d 04:05:06", "4:05:06",
// "5:06" or "6".
void formatNewYear(int64_t seconds, char* out, size_t size);

}  // namespace fx
