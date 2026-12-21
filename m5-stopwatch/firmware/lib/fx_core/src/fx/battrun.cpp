#include "fx/battrun.h"

#include <cstdio>

namespace fx {

bool batteryRunUpdate(BatteryRun& run, bool charging, int percent, int64_t now, float dt) {
  if (!run.begun) {
    // The first reading: if it is off the charger and no saved run was
    // carried over, time from now and say so.
    run.begun = true;
    run.charging = charging;
    run.pending = 0.0f;
    if (!charging && !run.running) {
      run.running = true;
      run.fromStart = true;
      run.start = now;
      run.startPercent = percent;
    }
    if (charging) run.running = false;
    return false;
  }
  if (charging == run.charging) {
    run.pending = 0.0f;
    return false;
  }
  run.pending += dt > 0.0f ? dt : 0.0f;
  if (run.pending < kBatteryRunSettle) return false;
  run.pending = 0.0f;
  run.charging = charging;
  if (!charging) {
    // Off the charger: a new run. The change was first seen kBatteryRunSettle ago.
    run.running = true;
    run.fromStart = false;
    run.start = now - static_cast<int64_t>(kBatteryRunSettle);
    run.startPercent = percent;
    return true;
  }
  // Back on the charger: the run ends. Only a run whose unplug was seen
  // counts as a full run.
  if (run.running && !run.fromStart) {
    run.lastRun = now - static_cast<int64_t>(kBatteryRunSettle) - run.start;
    if (run.lastRun < 0) run.lastRun = 0;
    run.lastUsed = (run.startPercent >= 0 && percent >= 0 && run.startPercent > percent) ? run.startPercent - percent : 0;
  }
  run.running = false;
  return true;
}

int64_t batteryRunElapsed(const BatteryRun& run, int64_t now) {
  if (!run.running || now < run.start) return 0;
  return now - run.start;
}

void formatRunTime(int64_t seconds, char* out, size_t size) {
  if (size == 0) return;
  if (seconds < 60) {
    std::snprintf(out, size, "under 1m");
    return;
  }
  const long long minutes = seconds / 60;
  if (minutes < 60) {
    std::snprintf(out, size, "%lldm", minutes);
  } else {
    std::snprintf(out, size, "%lldh %02lldm", minutes / 60, minutes % 60);
  }
}

void batteryRunSave(const BatteryRun& run, int64_t startUtc, char* out, size_t size) {
  const bool keep = run.running && !run.fromStart && startUtc > 0;
  std::snprintf(out, size, "R1 %d %lld %d %lld %d", keep ? 1 : 0, keep ? static_cast<long long>(startUtc) : 0LL,
                keep ? run.startPercent : -1, static_cast<long long>(run.lastRun), run.lastUsed);
}

bool batteryRunLoad(BatteryRun& run, const char* line, int64_t* startUtc, int* startPercent) {
  int running = 0;
  long long start = 0;
  int percent = -1;
  long long last = 0;
  int used = 0;
  if (line == nullptr || std::sscanf(line, "R1 %d %lld %d %lld %d", &running, &start, &percent, &last, &used) != 5) {
    return false;
  }
  if (last < 0 || used < 0 || used > 100) return false;
  run.lastRun = last;
  run.lastUsed = used;
  *startUtc = running && start > 0 ? start : 0;
  *startPercent = running && start > 0 ? percent : -1;
  return true;
}

}  // namespace fx
