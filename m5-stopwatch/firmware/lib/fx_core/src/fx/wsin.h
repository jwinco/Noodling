#pragma once

#include <cmath>

namespace fx {

// Update 67 (from the Kids Puck's update 31): sin of an angle brought back
// to 0..2 pi first. The watch's sinf takes a slow path for large angles,
// which long notes and bells reach (a 4 s bell at 800 Hz is 20,000); the
// Kids Puck's songs took long enough to set off its watchdog. Same sound,
// quicker.
inline float wsin(float x) {
  constexpr float kTau = 6.2831853f;
  if (x >= 0.0f && x < kTau) return std::sin(x);
  return std::sin(x - kTau * std::floor(x / kTau));
}

}  // namespace fx
