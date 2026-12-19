#include "fx/fastcharge.h"

namespace fx {

bool fastChargeUpdate(FastCharge& f, bool enabled, bool charging, int percent, float dt) {
  if (charging != f.charging) {
    f.pending += dt;
    if (f.pending >= kFastChargeSettle) {
      f.charging = charging;
      f.pending = 0.0f;
    }
  } else {
    f.pending = 0.0f;
  }
  // Switched off, unplugged or full enough: straight back to the gentle rate.
  // An unknown percent counts as full enough, to be safe.
  const bool want = enabled && f.charging && percent >= 0 && percent < kFastChargeUpTo;
  if (want == f.fast) return false;
  f.fast = want;
  return true;
}

}  // namespace fx
