// Smooth changes for the beat patterns, so a change of colour or shape on a
// phrase eases in instead of cutting (see m5-stopwatch/guides/5).
#pragma once

#include <cmath>

namespace easing {

// Moves `value` toward `target`, about 63% of the way in `seconds` and 95%
// in three times that, whatever the frame rate.
inline void toward(float& value, float target, float dt, float seconds) {
  value += (target - value) * (1.0f - std::exp(-dt / seconds));
}

// The same for a hue (0 to 1 round the colour wheel), the short way round,
// so violet to peach passes through pink rather than through green.
inline void towardHue(float& hue, float target, float dt, float seconds) {
  float gap = target - hue;
  gap -= std::floor(gap + 0.5f);  // now -0.5 to 0.5
  hue += gap * (1.0f - std::exp(-dt / seconds));
  hue -= std::floor(hue);
}

// 0 to 1 over `seconds` since `since` was 0, with a gentle start and end.
inline float fade(float since, float seconds) {
  if (since >= seconds) return 1.0f;
  if (since <= 0.0f) return 0.0f;
  const float x = since / seconds;
  return x * x * (3.0f - 2.0f * x);
}

}  // namespace easing
