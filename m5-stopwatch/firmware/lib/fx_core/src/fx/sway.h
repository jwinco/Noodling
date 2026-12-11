#pragma once

// Something on a springy stem that leans with the watch and settles: a holly
// sprig on a lapel, a candle flame (update 42). No hardware or graphics.
//
// The lean it aims for is `follow` times the angle of gravity across the
// screen (0 with the watch upright; positive when gravity pulls toward the
// screen's right). A flame stands up against gravity, so give it a negative
// `follow`. A sudden jolt (the pull changing faster than its running
// average) sets it swinging. Left still it drifts a little on its own, so it
// never looks frozen.
namespace fx {

struct SwayConfig {
  float follow = 0.35f;     // how much of the watch's tilt it leans, -1 to 1
  float stiffness = 9.0f;   // spring, per second squared
  float damping = 2.4f;     // per second
  float jolt = 2.5f;        // swing per g of sudden change
  float idle = 0.03f;       // radians of drift when still
  float maxAngle = 0.7f;    // radians either way
};

class Sway {
 public:
  explicit Sway(const SwayConfig& config = SwayConfig());

  void reset();
  // Advances `dt` seconds with gravity (gx, gy) along the screen, in g.
  // Returns the angle, radians, positive leaning toward the screen's right.
  float update(float dt, float gx, float gy);

  float angle() const { return angle_; }
  float speed() const { return speed_; }

 private:
  SwayConfig config_;
  float angle_ = 0.0f, speed_ = 0.0f, time_ = 0.0f;
  float avgX_ = 0.0f, avgY_ = 1.0f;
};

}  // namespace fx
