#include "fx/sway.h"

#include <cmath>

namespace fx {

Sway::Sway(const SwayConfig& config) : config_(config) {}

void Sway::reset() {
  angle_ = speed_ = time_ = 0.0f;
  avgX_ = 0.0f, avgY_ = 1.0f;
}

float Sway::update(float dt, float gx, float gy) {
  if (!(dt > 0.0f)) return angle_;
  if (dt > 0.1f) dt = 0.1f;
  time_ += dt;

  // The lean to aim for. Lying flat (little pull along the screen) the
  // direction means nothing, so it eases back toward upright.
  const float pull = std::sqrt(gx * gx + gy * gy);
  const float weight = pull > 0.6f ? 1.0f : (pull < 0.2f ? 0.0f : (pull - 0.2f) / 0.4f);
  float target = config_.follow * std::atan2(gx, gy) * weight;
  target += config_.idle * (std::sin(time_ * 0.43f) + 0.6f * std::sin(time_ * 0.71f + 1.0f));

  // A jolt: the pull jumping away from its running average.
  const float k = 1.0f - std::exp(-dt / 0.25f);
  const float joltX = gx - avgX_;
  avgX_ += (gx - avgX_) * k;
  avgY_ += (gy - avgY_) * k;
  speed_ += -joltX * config_.jolt * (config_.follow < 0.0f ? -1.0f : 1.0f) * k * 4.0f;

  // A damped spring toward the target.
  speed_ += (config_.stiffness * (target - angle_) - config_.damping * speed_) * dt;
  angle_ += speed_ * dt;
  if (angle_ > config_.maxAngle) angle_ = config_.maxAngle, speed_ = 0.0f;
  if (angle_ < -config_.maxAngle) angle_ = -config_.maxAngle, speed_ = 0.0f;
  return angle_;
}

}  // namespace fx
