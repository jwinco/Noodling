#pragma once

#include <cstdint>

// The snow in a snow globe, with no drawing (update 33). Flakes drift down
// slowly through the water and pile up wherever "down" is: on the floor, on
// anything solid in the globe (a snowman's hat and shoulders), and against
// the glass when the watch is tilted. Shaking lifts settled snow back up and
// stirs the water into swirls, both in proportion to how hard it is shaken;
// the swirl dies away over a few seconds and the snow settles again.
//
// Settled snow lives on a coarse grid of cells, a few flakes to a cell, and
// slides downhill like sand, so a pile slumps when the globe is tilted.
// Flakes in the water are kept one by one. The number of flakes never
// changes: flying() + settled() == kFlakes.
namespace fx {

struct SnowFlake {
  float x = 0.0f, y = 0.0f;    // pixels
  float vx = 0.0f, vy = 0.0f;  // pixels a second
  uint8_t size = 1;            // 1 to 3, for drawing
  uint8_t front = 0;           // 1: in front of the snowman, 0: behind
  bool flying = false;
};

class SnowGlobe {
 public:
  static constexpr int kFlakes = 520;
  static constexpr int kCell = 4;       // pixels a side (6 until update 42: blockier piles)
  static constexpr int kGrid = 120;     // cells a side, enough for 466 px
  static constexpr int kPerCell = 3;    // flakes a cell holds
  static constexpr uint8_t kSolid = 255;

  // A globe filling a `size` x `size` screen, with a flat floor across its
  // bottom. All the snow starts in the water, as if just shaken.
  void begin(int size, uint32_t seed);
  // Marks something solid that snow piles on (call after begin()).
  void solidCircle(float x, float y, float r);
  void solidRect(float x0, float y0, float x1, float y1);

  // Advances `dt` seconds. (gx, gy) is the pull of gravity along the screen
  // (y down), in g; `shake` is how hard it is being shaken (fx::ShakeMeter,
  // 0 still to about 3 hard); (kickX, kickY) is the jolt, the pull minus its
  // running average, which the water lags behind.
  void update(float dt, float gx, float gy, float shake, float kickX = 0.0f, float kickY = 0.0f);
  // A tap on the glass: stirs the water and lifts the snow near (x, y).
  void stir(float x, float y, float amount);
  // A beat: every flake in the water gets its own small knock, and a few
  // flakes hop off the tops of the piles. `amount` 0 to about 1.5.
  void kick(float amount);

  const SnowFlake* flakes() const { return flakes_; }
  int flying() const;
  int settled() const;
  // How stirred up the water is, 0 (still) and up.
  float energy() const { return energy_; }
  // The water's flow at a point, pixels a second (for a scarf in the current).
  void flow(float x, float y, float* vx, float* vy) const;
  // Settled flakes in a cell, or kSolid.
  uint8_t cell(int cx, int cy) const;
  float centre() const { return centre_; }
  float radius() const { return radius_; }
  float floorY() const { return floorY_; }

 private:
  uint32_t rand();
  float rand01() { return (rand() & 0xffffff) / 16777216.0f; }
  void swirl(float x, float y, float* vx, float* vy) const;
  bool blocked(int cx, int cy) const;
  void release(int cx, int cy, float lift, float upX, float upY);

  SnowFlake flakes_[kFlakes];
  uint8_t cells_[kGrid * kGrid] = {};
  uint32_t seed_ = 1;
  float centre_ = 233.0f, radius_ = 224.0f, floorY_ = 370.0f;
  float energy_ = 0.0f;
  float time_ = 0.0f;
  float spin_ = 1.0f;          // which way the big swirl turns
  float waterX_ = 0.0f, waterY_ = 0.0f;  // the water sloshing from a jolt
  float downX_ = 0.0f, downY_ = 1.0f, pull_ = 1.0f;
};

}  // namespace fx
