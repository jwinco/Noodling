#pragma once

#include <cstddef>
#include <cstdint>

namespace fx {

// The battery timer (update 53): how long the watch has run since it came
// off the charger, and how long the last full run lasted, so the owner can
// learn the real battery life at a show.
//
// Times are in seconds on a clock that only goes forward (seconds since the
// watch started). App turns saved clock times into that when it starts.
// The charging signal flickers on some watches, so a change only counts
// once it has held for kBatteryRunSettle seconds.
constexpr float kBatteryRunSettle = 10.0f;

struct BatteryRun {
  bool running = false;     // off the charger, timing
  bool fromStart = false;   // timing since the watch started: the unplug wasn't seen
  int64_t start = 0;        // when this run began (may be before the watch started)
  int startPercent = -1;    // the charge then, -1 if unknown
  int64_t lastRun = 0;      // the last full run, off the charger to back on it; 0 = none yet
  int lastUsed = 0;         // percent used in it
  bool charging = false;    // the settled charging state
  float pending = 0.0f;     // how long the raw signal has disagreed with `charging`
  bool begun = false;       // the first reading has been taken
};

// Feeds one reading. `charging` and `percent` are raw (percent -1 if
// unknown). Returns true when a run started or ended, the moments worth
// saving.
bool batteryRunUpdate(BatteryRun& run, bool charging, int percent, int64_t now, float dt);

// How long the current run has lasted, 0 if not running.
int64_t batteryRunElapsed(const BatteryRun& run, int64_t now);

// "3h 12m", "45m" or "under 1m".
void formatRunTime(int64_t seconds, char* out, size_t size);

// The save line: "R1 <running> <fromStart> <startUtc> <startPercent> <lastRun> <lastUsed>".
// `startUtc` is the run's start on the real clock, 0 if the clock wasn't set.
void batteryRunSave(const BatteryRun& run, int64_t startUtc, char* out, size_t size);

// Reads a save line. On success sets `lastRun`/`lastUsed`, and `*startUtc`
// and `*startPercent` to the saved run's start (0 and -1 if there wasn't one,
// or it isn't known on the real clock). Returns false for an unreadable line.
bool batteryRunLoad(BatteryRun& run, const char* line, int64_t* startUtc, int* startPercent);

}  // namespace fx
