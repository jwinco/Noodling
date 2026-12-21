#include "fx/fishtank.h"

#include <cmath>

namespace fx {

namespace {

constexpr float kCruise = 0.16f;   // tank units a second, wandering
constexpr float kDash = 0.42f;     // after food
constexpr float kSteer = 1.6f;     // how quickly they turn toward where they go
constexpr float kSpring = 14.0f;   // the surface's slosh
constexpr float kDamp = 4.0f;
constexpr float kFlat = 0.3f;      // less pull along the screen than this: lying flat
constexpr float kPi = 3.14159265f;

float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

// Bright, friendly colours that stay clear on the OLED (no dim greens or
// yellows): orange, pink, sky blue, violet, red, gold.
constexpr float kHues[kTankFish] = {0.06f, 0.92f, 0.55f, 0.77f, 0.99f, 0.12f};

}  // namespace

float FishTank::rand01() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return static_cast<float>((seed_ >> 8) & 0xFFFF) / 65535.0f;
}

float FishTank::downX() const { return std::sin(angle_); }
float FishTank::downY() const { return std::cos(angle_); }

float FishTank::depth(float x, float y) const { return x * downX() + y * downY() - kTankSurface; }

void FishTank::surfacePoint(float t, float* x, float* y) const {
  const float dx = downX(), dy = downY();
  *x = kTankSurface * dx + t * dy;
  *y = kTankSurface * dy - t * dx;
}

void FishTank::keepInside(float& x, float& y, float margin) const {
  const float dx = downX(), dy = downY();
  for (int pass = 0; pass < 3; ++pass) {
    // Under the surface: pushed straight down.
    const float under = depth(x, y) - (0.08f + margin);
    if (under < 0.0f) x -= under * dx, y -= under * dy;
    // Above the sand.
    const float bottom = kTankFloor - 0.07f - margin;
    if (y > bottom) y = bottom;
    // Inside the round wall.
    const float r = std::sqrt(x * x + y * y), wall = kTankWall - margin;
    if (r > wall) x *= wall / r, y *= wall / r;
  }
}

void FishTank::newGoal(TankFish& f) {
  f.goalX = rand01() * 1.6f - 0.8f;
  f.goalY = rand01() * 1.6f - 0.8f;
  keepInside(f.goalX, f.goalY, 0.08f);
  f.goalFor = 3.0f + rand01() * 5.0f;
}

void FishTank::reset(uint32_t seed) {
  seed_ = seed == 0 ? 1u : seed;
  angle_ = angleVel_ = target_ = 0.0f;
  eaten_ = 0;
  time_ = 0.0f;
  for (auto& food : food_) food = TankFood();
  for (int i = 0; i < kTankFish; ++i) {
    TankFish& f = fish_[i];
    f = TankFish();
    f.hue = kHues[i];
    f.size = 0.13f + 0.05f * rand01();
    f.x = -0.6f + 1.2f * (i + 0.5f) / kTankFish;
    f.y = kTankSurface + 0.2f + rand01() * 0.7f;
    keepInside(f.x, f.y, 0.08f);
    f.vx = (rand01() < 0.5f ? -1.0f : 1.0f) * kCruise * 0.5f;
    f.wag = rand01() * 6.28f;
    newGoal(f);
  }
}

int FishTank::foodCount() const {
  int n = 0;
  for (const auto& food : food_) n += food.live ? 1 : 0;
  return n;
}

int FishTank::drop(float x) {
  int added = 0;
  for (int k = 0; k < 3; ++k) {
    for (auto& food : food_) {
      if (food.live) continue;
      food.live = true;
      surfacePoint(clampf(x + (k - 1) * 0.06f + (rand01() - 0.5f) * 0.03f, -0.7f, 0.7f), &food.x, &food.y);
      food.x += 0.01f * downX(), food.y += 0.01f * downY();
      food.age = 0.0f;
      food.drift = rand01() * 6.28f;
      ++added;
      break;
    }
  }
  return added;
}

int FishTank::step(float dt, float gx, float gy) {
  if (!(dt > 0.0f)) return 0;
  if (dt > 0.1f) dt = 0.1f;
  time_ += dt;
  if (!std::isfinite(gx) || !std::isfinite(gy)) gx = gy = 0.0f;

  // The surface turns to stay level with the ground, sloshing a little. Lying
  // flat, the pull along the screen is too small to tell: it stays as it was.
  if (gx * gx + gy * gy > kFlat * kFlat) target_ = std::atan2(gx, gy);
  float off = target_ - angle_;
  while (off > kPi) off -= 2.0f * kPi;
  while (off < -kPi) off += 2.0f * kPi;
  angleVel_ += (kSpring * off - kDamp * angleVel_) * dt;
  angle_ += angleVel_ * dt;
  if (angle_ > kPi) angle_ -= 2.0f * kPi;
  if (angle_ < -kPi) angle_ += 2.0f * kPi;
  const float dx = downX(), dy = downY();

  // Food sinks straight down with a gentle sway, rests on the sand or the
  // glass, and melts away.
  for (auto& food : food_) {
    if (!food.live) continue;
    float nx = food.x, ny = food.y;
    if (food.age <= 0.0f) {
      food.drift += dt * 2.5f;
      const float sway = std::sin(food.drift) * 0.04f;
      nx += (dx * kFoodSink + dy * sway) * dt;
      ny += (dy * kFoodSink - dx * sway) * dt;
    }
    bool landed = false;
    if (ny > kTankFloor - 0.04f) ny = kTankFloor - 0.04f, landed = true;
    const float r = std::sqrt(nx * nx + ny * ny);
    if (r > 0.88f) nx *= 0.88f / r, ny *= 0.88f / r, landed = true;
    if (depth(nx, ny) < 0.0f) {  // poured out of the water: back under the surface
      const float d = depth(nx, ny);
      nx -= d * dx, ny -= d * dy;
    }
    food.x = nx, food.y = ny;
    if (landed || food.age > 0.0f) {
      food.age += dt;
      if (food.age > kFoodLasts) food.live = false;
    }
  }

  // Each fish goes for the nearest flake nobody else is after, else wanders.
  bool taken[kTankFood] = {};
  for (auto& f : fish_) {
    if (f.chasing >= 0 && food_[f.chasing].live) {
      taken[f.chasing] = true;
    } else {
      f.chasing = -1;
    }
  }
  for (auto& f : fish_) {
    if (f.chasing >= 0) continue;
    float best = 1e9f;
    for (int j = 0; j < kTankFood; ++j) {
      if (!food_[j].live || taken[j]) continue;
      const float dx = food_[j].x - f.x, dy = food_[j].y - f.y;
      const float d = dx * dx + dy * dy;
      if (d < best) {
        best = d;
        f.chasing = j;
      }
    }
    if (f.chasing >= 0) taken[f.chasing] = true;
  }

  int ate = 0;
  for (auto& f : fish_) {
    float gx = f.goalX, gy = f.goalY, speed = kCruise;
    if (f.chasing >= 0) {
      // Aim the mouth, at the front, at the flake: the body stops short.
      const float side = food_[f.chasing].x >= f.x ? 1.0f : -1.0f;
      gx = food_[f.chasing].x - side * 0.4f * f.size;
      gy = food_[f.chasing].y;
      speed = kDash;
    } else {
      f.goalFor -= dt;
      const float dx = f.goalX - f.x, dy = f.goalY - f.y;
      if (f.goalFor <= 0.0f || dx * dx + dy * dy < 0.01f) newGoal(f);
    }
    // Steer: the wanted velocity points at the goal, slowing near it.
    float dx = gx - f.x, dy = gy - f.y;
    const float d = std::sqrt(dx * dx + dy * dy);
    const float want = speed * clampf(d / 0.15f, 0.25f, 1.0f);
    if (d > 1e-4f) {
      dx /= d;
      dy /= d;
    }
    const float k = clampf(kSteer * dt * (f.chasing >= 0 ? 2.0f : 1.0f), 0.0f, 1.0f);
    f.vx += (dx * want - f.vx) * k;
    f.vy += (dy * want * 0.7f - f.vy) * k;  // fish rather swim level
    f.x += f.vx * dt;
    f.y += f.vy * dt;
    keepInside(f.x, f.y, f.chasing >= 0 ? 0.02f : f.size * 0.5f);  // hungry ones dip to the sand
    const float v = std::sqrt(f.vx * f.vx + f.vy * f.vy);
    f.wag += dt * (5.0f + v * 30.0f);
    if (f.wag > 62.83f) f.wag -= 62.83f;
    f.full = std::fmax(0.0f, f.full - dt * 0.6f);
    // A bite: the mouth is at the front of the fish.
    if (f.chasing >= 0) {
      TankFood& food = food_[f.chasing];
      const float mx = f.x + (f.vx >= 0.0f ? 0.5f : -0.5f) * f.size;
      const float ex = food.x - mx, ey = food.y - f.y;
      const float cx = food.x - f.x;
      if (ex * ex + ey * ey < kFishBite * kFishBite || cx * cx + ey * ey < kFishBite * kFishBite) {
        food.live = false;
        f.chasing = -1;
        f.full = 1.0f;
        ++ate;
        ++eaten_;
        newGoal(f);
      }
    }
  }
  return ate;
}

}  // namespace fx
