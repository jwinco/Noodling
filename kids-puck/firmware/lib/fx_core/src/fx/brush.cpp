#include "fx/brush.h"

#include <cmath>

namespace fx {

void BrushTimer::reset() { *this = BrushTimer(); }

void BrushTimer::start() {
  reset();
  started_ = true;
}

float BrushTimer::zoneProgress() const {
  if (done_) return 1.0f;
  return zoneT_ / kBrushZoneSeconds;
}

float BrushTimer::progress() const {
  if (done_) return 1.0f;
  return (zone_ + zoneProgress()) / kBrushZones;
}

float BrushTimer::clean(int z) const {
  if (!started_ || z < 0 || z >= kBrushZones) return 0.0f;
  if (done_ || z < zone_) return 1.0f;
  return z == zone_ ? zoneProgress() : 0.0f;
}

BrushEvent BrushTimer::update(float dt, float shake) {
  if (!started_ || done_ || !(dt > 0.0f)) return BrushEvent::None;
  if (dt > 0.25f) dt = 0.25f;  // a long hitch doesn't skip a corner
  const bool moving = std::isfinite(shake) && shake > kBrushMoving;
  still_ = moving ? 0.0f : still_ + dt;
  const float rate = moving ? 6.0f : 1.5f;
  scrub_ += ((moving ? 1.0f : 0.0f) - scrub_) * std::fmin(1.0f, rate * dt);
  zoneT_ += dt;
  if (zoneT_ < kBrushZoneSeconds) return BrushEvent::None;
  zoneT_ -= kBrushZoneSeconds;
  ++zone_;
  if (zone_ >= kBrushZones) {
    zone_ = kBrushZones - 1;
    zoneT_ = kBrushZoneSeconds;
    done_ = true;
    return BrushEvent::Done;
  }
  return BrushEvent::NextZone;
}

}  // namespace fx
