#pragma once

namespace fx {

// Fast charge (update 58, Settings, Features, off unless switched on): the
// StopWatch charges at 185 mA, or at 425 mA when its power chip says so
// (M5Stack's StopWatch page). 425 mA is about the battery's own size per
// hour, the top of the usual range for a cell this small, so the watch only
// asks for it while it is plugged in and below kFastChargeUpTo percent: a
// quick top-up, then the gentle rate for the last stretch, where heat does
// the most wear. The charging signal flickers on some watches, so a change
// only counts once it has held for kFastChargeSettle seconds.
constexpr int kFastChargeUpTo = 80;
constexpr float kFastChargeSettle = 10.0f;

struct FastCharge {
  bool fast = false;       // asking for 425 mA now
  bool charging = false;   // the settled charging state
  float pending = 0.0f;    // how long the raw signal has disagreed with `charging`
};

// Feeds one reading: the Features switch, the raw charging signal and the
// battery percent (-1 if unknown). Returns true when `fast` changed, the
// moment to tell the power chip.
bool fastChargeUpdate(FastCharge& f, bool enabled, bool charging, int percent, float dt);

}  // namespace fx
