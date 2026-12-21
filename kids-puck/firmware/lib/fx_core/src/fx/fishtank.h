#pragma once

#include <cstdint>

// The Fish Tank's water, fish and food (Kids Puck, update 11). Pure maths, so
// it is tested on the computer; FishTankPattern draws it.
//
// Positions are in tank units: the screen's circle has radius 1, x runs right
// and y down, (0, 0) is the middle. The water stays level with the ground
// however the watch is turned (since update 16): its surface is a straight
// line kTankSurface from the middle, square to the pull of gravity, that
// sloshes a little as it settles. The sand is at kTankFloor (fixed to the
// tank, like a real one).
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

  // Advances by dt seconds. gx, gy: the pull of gravity along the screen
  // (FrameInfo::gravity.x and .y, in g). The water turns to stay level with
  // the ground; lying flat (little pull along the screen) it stays as it was.
  // Returns how many flakes were eaten this step.
  int step(float dt, float gx, float gy);

  // Which way is down for the water, as an angle: 0 is the screen's bottom,
  // positive toward its right. down() is that as a direction (x, y).
  float angle() const { return angle_; }
  float downX() const;
  float downY() const;
  // How far below the surface (x, y) is: positive in the water.
  float depth(float x, float y) const;
  // The point on the surface t along it (t from -1 to 1, left to right when
  // upright).
  void surfacePoint(float t, float* x, float* y) const;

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
  float angle_ = 0.0f, angleVel_ = 0.0f, target_ = 0.0f;
  uint32_t seed_ = 1;
  uint32_t eaten_ = 0;
  float time_ = 0.0f;
};

}  // namespace fx
