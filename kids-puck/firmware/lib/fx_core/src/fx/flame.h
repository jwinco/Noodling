#pragma once

// Which way a flame on the puck points (update 40, the Kids Puck's Candle
// and Lighter: "make sure the flame tilts like the water"). A flame always
// stands up against gravity, whichever way the puck is turned, even upside
// down, as the Fish Tank's water stays level. It swings there on a soft
// spring, overshoots a little, trails behind a quick move and flutters. Lying
// flat (little pull along the screen) it keeps the way it last pointed, as
// the water does. No hardware or graphics.
namespace fx {

class FlameTilt {
 public:
  void reset(float angle = 0.0f);

  // Advances `dt` seconds with gravity (gx, gy) along the screen, in g (x
  // right, y down). Returns the flame's angle in radians from straight up the
  // screen, positive leaning toward the screen's right, -pi to pi.
  float update(float dt, float gx, float gy);

  float angle() const { return angle_; }
  // How hard it is swinging, radians a second (draw a quick swing as a
  // longer, thinner flame).
  float speed() const { return speed_; }

 private:
  float angle_ = 0.0f, speed_ = 0.0f, target_ = 0.0f;
  float avgX_ = 0.0f, avgY_ = 1.0f;
};

// The angle a flame points with gravity (gx, gy): up against it.
float flameUp(float gx, float gy);

// `a` wrapped into -pi to pi.
float wrapAngle(float a);

}  // namespace fx
