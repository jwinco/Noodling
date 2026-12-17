#pragma once

#include <cstdint>

// The Fish Tank's water, fish and food (Kids Puck, update 11). Pure maths, so
// it is tested on the computer; FishTankPattern draws it.
//
// Positions are in tank units: the screen's circle has radius 1, x runs right
// and y down, (0, 0) is the middle. The water's surface is a straight line
// through (0, kTankSurface) that tips as the watch tilts and sloshes back; the
// sand is at kTankFloor.
namespace fx {

constexpr int kTankFish = 6;
constexpr int kTankFood = 12;
constexpr float kTankSurface = -0.55f;
constexpr float kTankFloor = 0.62f;
constexpr float kTankWall = 0.86f;      // fish keep inside this radius
constexpr float kFoodSink = 0.11f;      // tank units a second
constexpr float kFoodLasts = 25.0f;     // seconds on the sand before it melts away
constexpr float kFishBite = 0.07f;      // how close a mouth must come to eat

struct TankFish {
  float x = 0.0f, y = 0.0f;
  float vx = 0.0f, vy = 0.0f;
  float hue = 0.0f;
  float size = 0.1f;   // body length, tank units
  float wag = 0.0f;    // tail phase, radians; faster while swimming hard
  float goalX = 0.0f, goalY = 0.0f;
  float goalFor = 0.0f;  // seconds until it picks a new place to swim to
  float full = 0.0f;     // 0 hungry, 1 just ate (a happy wiggle)
  int chasing = -1;      // food it is after, or -1
};

struct TankFood {
  bool live = false;
  float x = 0.0f, y = 0.0f;
  float age = 0.0f;      // seconds since it landed on the sand (0 while sinking)
  float drift = 0.0f;    // its own sway phase
};

class FishTank {
 public:
  // A fresh tank: fish spread out, no food, still water.
  void reset(uint32_t seed);

  // Drops up to three flakes on the surface above x (a tap). Returns how many
  // went in (none when the tank already holds kTankFood).
  int drop(float x);

  // Advances by dt seconds. tiltX is the watch's sideways pull in g
  // (FrameInfo::gravity.x): the surface tips toward it and the food drifts.
  // Returns how many flakes were eaten this step.
  int step(float dt, float tiltX);

  // The surface's height at x.
  float surfaceAt(float x) const { return kTankSurface + slope_ * x; }
  float slope() const { return slope_; }

  const TankFish& fish(int i) const { return fish_[i]; }
  const TankFood& food(int i) const { return food_[i]; }
  int foodCount() const;
  uint32_t eaten() const { return eaten_; }

 private:
  float rand01();
  void newGoal(TankFish& f);
  // The middle of the swimming space at height y: inside the wall, under the
  // surface and above the sand.
  void keepInside(float& x, float& y, float margin) const;

  TankFish fish_[kTankFish];
  TankFood food_[kTankFood];
  float slope_ = 0.0f, slopeVel_ = 0.0f;
  uint32_t seed_ = 1;
  uint32_t eaten_ = 0;
  float time_ = 0.0f;
};

}  // namespace fx
