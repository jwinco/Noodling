#include "fx/flame.h"

#include <cmath>

namespace fx {

namespace {
constexpr float kPi = 3.14159265f;
constexpr float kStiffness = 60.0f;  // per second squared (update 41, was 30: quicker)
constexpr float kDamping = 8.0f;     // per second (update 41, was 5.5)
constexpr float kJolt = 6.0f;        // swing per g of sudden sideways change
}  // namespace

float wrapAngle(float a) {
  while (a > kPi) a -= 2.0f * kPi;
  while (a < -kPi) a += 2.0f * kPi;
  return a;
}

float flameUp(float gx, float gy) { return -std::atan2(gx, gy); }

void FlameTilt::reset(float angle) {
  angle_ = target_ = wrapAngle(angle);
  speed_ = 0.0f;
  avgX_ = 0.0f, avgY_ = 1.0f;
}

float FlameTilt::update(float dt, float gx, float gy) {
  if (!(dt > 0.0f)) return angle_;
  if (dt > 0.1f) dt = 0.1f;
  // Lying flat the direction means nothing: keep the last one.
  const float pull = std::sqrt(gx * gx + gy * gy);
  if (pull > 0.3f) target_ = flameUp(gx, gy);

  // A jolt: the pull jumping away from its running average, across the
  // flame, sends it swinging the other way, as a quick move does.
  const float k = 1.0f - std::exp(-dt / 0.2f);
  const float dx = gx - avgX_, dy = gy - avgY_;
  avgX_ += dx * k;
  avgY_ += dy * k;
  const float c = std::cos(angle_), s = std::sin(angle_);
  const float across = dx * c - dy * s;  // along the flame's own "right"
  speed_ += across * kJolt * k * 4.0f;

  // A damped spring along the shorter way round.
  const float off = wrapAngle(target_ - angle_);
  speed_ += (kStiffness * off - kDamping * speed_) * dt;
  angle_ = wrapAngle(angle_ + speed_ * dt);
  return angle_;
}

}  // namespace fx
