#include "fx/fall.h"

#include <cmath>

namespace fx {

void FallDetector::reset() {
  stage_ = Stage::Waiting;
  time_ = 0.0f;
  stillFor_ = 0.0f;
}

bool FallDetector::update(float dt, const Vec3& pull) {
  if (!(dt > 0.0f)) return false;
  const float g = length(pull);
  time_ += dt;
  switch (stage_) {
    case Stage::Waiting:
      if (g < config_.weightless) {
        stage_ = Stage::Dropping;
        time_ = dt;
      }
      break;
    case Stage::Dropping:
      if (g >= config_.weightless) {
        // Long enough to be a drop: now wait for the landing (which may be
        // this very reading).
        stage_ = time_ >= config_.dropTime ? Stage::Dropped : Stage::Waiting;
        time_ = 0.0f;
        if (stage_ == Stage::Dropped && g >= config_.knock) {
          stage_ = Stage::Landed;
          stillFor_ = 0.0f;
        }
      }
      break;
    case Stage::Dropped:
      if (g >= config_.knock) {
        stage_ = Stage::Landed;
        time_ = 0.0f;
        stillFor_ = 0.0f;
      } else if (time_ > config_.knockWithin) {
        reset();
      }
      break;
    case Stage::Landed: {
      if (time_ < config_.settle) break;  // bouncing about after the knock
      const Vec3 d = pull - last_;
      const bool still = length(d) < config_.still * dt * 30.0f + 0.02f && std::fabs(g - 1.0f) < config_.still;
      stillFor_ = still ? stillFor_ + dt : 0.0f;
      if (stillFor_ >= config_.stillFor) {
        reset();
        last_ = pull;
        return true;
      }
      if (time_ > config_.settle + config_.stillWithin) reset();
      break;
    }
  }
  last_ = pull;
  return false;
}

float StillMeter::update(float dt, const Vec3& pull) {
  if (!started_) {
    steady_ = pull;
    started_ = true;
  }
  steady_ += (pull - steady_) * (1.0f - std::exp(-dt / 0.5f));
  const bool still = length(pull - steady_) < 0.06f;
  still_ = still ? still_ + dt : 0.0f;
  return still_;
}

}  // namespace fx
