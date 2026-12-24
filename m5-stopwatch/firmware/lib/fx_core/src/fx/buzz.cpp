#include "fx/buzz.h"

namespace fx {

namespace {
struct Shape { int count; float steps[3][2]; };
constexpr Shape kShapes[] = {
    {1, {{0.0f, 0.06f}}},                                          // Tap
    {2, {{0.0f, 0.09f}, {0.20f, 0.29f}}},                          // Twice
    {1, {{0.0f, 0.40f}}},                                          // Long
    {3, {{0.0f, 0.18f}, {0.36f, 0.54f}, {0.72f, 0.90f}}},          // Alarm
};
}  // namespace

void BuzzPlayer::start(Buzz b, float now) {
  const Shape& s = kShapes[static_cast<int>(b)];
  count_ = s.count;
  for (int i = 0; i < s.count; ++i) {
    steps_[i][0] = s.steps[i][0];
    steps_[i][1] = s.steps[i][1];
  }
  start_ = now;
}

bool BuzzPlayer::on(float now) const {
  const float t = now - start_;
  for (int i = 0; i < count_; ++i) {
    if (t >= steps_[i][0] && t < steps_[i][1]) return true;
  }
  return false;
}

bool BuzzPlayer::playing(float now) const {
  return count_ > 0 && now - start_ < steps_[count_ - 1][1];
}

}  // namespace fx
