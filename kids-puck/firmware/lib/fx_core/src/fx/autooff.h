#pragma once

// Update 27 (the owner: "the whole thing should have a time-out where no
// activity or physical movement for like 10 minutes it turns off"). The
// watch counts how long nothing has happened: no touch, no button, no
// movement. After the limit it warns ("going to sleep", dimmed) for
// kAutoOffWarn seconds; anything at all in that time keeps it on. Then it
// says to turn off. Something that must stay on (a visit, a running timer,
// a song) simply holds the count at zero.
//
// Movement is a change in the pull of gravity: a watch lying still reads
// the same every frame, a watch picked up or worn doesn't.

#include <cmath>

namespace fx {

constexpr float kAutoOffWarn = 20.0f;      // seconds of warning
constexpr float kAutoOffMoved = 0.08f;     // g away from the slow average counts as moving
constexpr int kAutoOffDefaultMin = 10;     // the owner's 10 minutes
constexpr int kAutoOffRestMin = 2;         // during the screen lock

enum class AutoOffState { Awake, Warning, TurnOff };

class AutoOff {
 public:
  // limit: seconds of nothing before the warning; 0 or less never turns off.
  // active: a touch or a button this frame. keepOn: something that must not
  // be cut off. gx, gy, gz: gravity this frame, in g.
  AutoOffState update(float dt, float limit, bool active, bool keepOn, float gx, float gy, float gz) {
    // A slow average of gravity; a reading away from it is movement.
    if (!seeded_) {
      ax_ = gx, ay_ = gy, az_ = gz;
      seeded_ = true;
    }
    const float dx = gx - ax_, dy = gy - ay_, dz = gz - az_;
    const bool moved = std::sqrt(dx * dx + dy * dy + dz * dz) > kAutoOffMoved;
    const float k = dt > 0.5f ? 1.0f : dt * 2.0f;  // about half a second
    ax_ += dx * k, ay_ += dy * k, az_ += dz * k;
    if (active || moved || keepOn || limit <= 0.0f) {
      idle_ = 0.0f;
      return state_ = AutoOffState::Awake;
    }
    idle_ += dt;
    if (idle_ >= limit + kAutoOffWarn) return state_ = AutoOffState::TurnOff;
    if (idle_ >= limit) return state_ = AutoOffState::Warning;
    return state_ = AutoOffState::Awake;
  }
  // How far through the warning, 0 to 1 (0 when not warning).
  float warning(float limit) const {
    if (state_ != AutoOffState::Warning) return 0.0f;
    return std::fmin(1.0f, (idle_ - limit) / kAutoOffWarn);
  }
  float idle() const { return idle_; }
  void reset() { idle_ = 0.0f, state_ = AutoOffState::Awake; }

 private:
  float idle_ = 0.0f;
  float ax_ = 0.0f, ay_ = 0.0f, az_ = 1.0f;
  bool seeded_ = false;
  AutoOffState state_ = AutoOffState::Awake;
};

}  // namespace fx
