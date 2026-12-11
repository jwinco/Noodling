#include "fx/snowglobe.h"

#include <cmath>

namespace fx {

namespace {
constexpr float kSettleSpeed = 20.0f;   // pixels a second, sinking through still water
constexpr float kSwirlSpeed = 48.0f;    // pixels a second of swirl per unit of energy
constexpr float kTumble = 300.0f;       // each flake's own random knocks, per unit of energy
constexpr float kStickBelow = 0.55f;    // energy under which flakes settle instead of bouncing
constexpr float kEnergyFades = 2.6f;    // seconds for the swirl to fade to about a third
constexpr float kMaxEnergy = 3.0f;

// The eight neighbouring cells, going round.
constexpr int kRingX[8] = {1, 1, 0, -1, -1, -1, 0, 1};
constexpr int kRingY[8] = {0, 1, 1, 1, 0, -1, -1, -1};

float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
}  // namespace

uint32_t SnowGlobe::rand() {
  seed_ ^= seed_ << 13;
  seed_ ^= seed_ >> 17;
  seed_ ^= seed_ << 5;
  return seed_;
}

void SnowGlobe::begin(int size, uint32_t seed) {
  seed_ = seed != 0 ? seed : 1;
  centre_ = size * 0.5f;
  radius_ = size * 0.48f;
  floorY_ = centre_ + radius_ * 0.62f;
  energy_ = 1.2f;
  time_ = 0.0f;
  spin_ = 1.0f;
  waterX_ = waterY_ = 0.0f;
  downX_ = 0.0f, downY_ = 1.0f, pull_ = 1.0f;
  // Outside the glass and below the floor is solid.
  for (int cy = 0; cy < kGrid; ++cy) {
    for (int cx = 0; cx < kGrid; ++cx) {
      const float x = (cx + 0.5f) * kCell - centre_, y = (cy + 0.5f) * kCell - centre_;
      const bool out = x * x + y * y > (radius_ - kCell * 0.5f) * (radius_ - kCell * 0.5f);
      cells_[cy * kGrid + cx] = out || y + centre_ > floorY_ ? kSolid : 0;
    }
  }
  // Every flake in the water, spread through the globe.
  for (SnowFlake& f : flakes_) {
    float x, y;
    do {
      x = (rand01() * 2.0f - 1.0f) * radius_ * 0.9f;
      y = (rand01() * 2.0f - 1.0f) * radius_ * 0.9f;
    } while (x * x + y * y > radius_ * radius_ * 0.8f || y + centre_ > floorY_ - 4.0f);
    f.x = centre_ + x, f.y = centre_ + y;
    f.vx = f.vy = 0.0f;
    const uint32_t r = rand();
    f.size = static_cast<uint8_t>(1 + r % 3);
    f.front = static_cast<uint8_t>((r >> 4) % 3 == 0 ? 1 : 0);
    f.flying = true;
  }
}

void SnowGlobe::solidCircle(float x, float y, float r) {
  for (int cy = 0; cy < kGrid; ++cy) {
    for (int cx = 0; cx < kGrid; ++cx) {
      const float dx = (cx + 0.5f) * kCell - x, dy = (cy + 0.5f) * kCell - y;
      if (dx * dx + dy * dy <= r * r) cells_[cy * kGrid + cx] = kSolid;
    }
  }
}

void SnowGlobe::solidRect(float x0, float y0, float x1, float y1) {
  for (int cy = 0; cy < kGrid; ++cy) {
    for (int cx = 0; cx < kGrid; ++cx) {
      const float x = (cx + 0.5f) * kCell, y = (cy + 0.5f) * kCell;
      if (x >= x0 && x <= x1 && y >= y0 && y <= y1) cells_[cy * kGrid + cx] = kSolid;
    }
  }
}

uint8_t SnowGlobe::cell(int cx, int cy) const {
  if (cx < 0 || cy < 0 || cx >= kGrid || cy >= kGrid) return kSolid;
  return cells_[cy * kGrid + cx];
}

bool SnowGlobe::blocked(int cx, int cy) const {
  const uint8_t c = cell(cx, cy);
  return c == kSolid || c >= kPerCell;
}

int SnowGlobe::flying() const {
  int n = 0;
  for (const SnowFlake& f : flakes_) n += f.flying ? 1 : 0;
  return n;
}

int SnowGlobe::settled() const {
  int n = 0;
  for (uint8_t c : cells_) n += c == kSolid ? 0 : c;
  return n;
}

// Swirls: a big turn round the middle and smaller eddies that wander.
void SnowGlobe::swirl(float x, float y, float* vx, float* vy) const {
  const float t = time_;
  const float rx = (x - centre_) / radius_, ry = (y - centre_) / radius_;
  *vx = std::sin(y * 0.017f + t * 1.3f) + 0.6f * std::sin((x + y) * 0.011f - t * 0.9f) +
        0.45f * std::sin(y * 0.047f - x * 0.021f + t * 2.3f) - ry * spin_ * 0.9f;
  *vy = std::cos(x * 0.019f - t * 1.1f) + 0.6f * std::cos((x - y) * 0.013f + t * 0.7f) +
        0.45f * std::cos(x * 0.043f + y * 0.025f - t * 2.1f) + rx * spin_ * 0.9f;
}

void SnowGlobe::flow(float x, float y, float* vx, float* vy) const {
  swirl(x, y, vx, vy);
  *vx = *vx * energy_ * kSwirlSpeed + waterX_;
  *vy = *vy * energy_ * kSwirlSpeed + waterY_;
}

// Puts a cell's snow back in the water, thrown away from "down".
void SnowGlobe::release(int cx, int cy, float lift, float upX, float upY) {
  uint8_t& c = cells_[cy * kGrid + cx];
  for (SnowFlake& f : flakes_) {
    if (c == 0 || c == kSolid) break;
    if (f.flying) continue;
    f.flying = true;
    f.x = (cx + 0.2f + 0.6f * rand01()) * kCell;
    f.y = (cy + 0.2f + 0.6f * rand01()) * kCell;
    const float spread = (rand01() - 0.5f) * 1.2f;
    f.vx = (upX - upY * spread) * lift + waterX_;
    f.vy = (upY + upX * spread) * lift + waterY_;
    --c;
  }
}

void SnowGlobe::update(float dt, float gx, float gy, float shake, float kickX, float kickY) {
  if (!(dt > 0.0f)) return;
  if (dt > 0.1f) dt = 0.1f;
  time_ += dt;

  // Which way is down. Lying flat, snow drifts gently to the screen's bottom.
  const float len = std::sqrt(gx * gx + gy * gy);
  if (len > 0.3f) {
    downX_ = gx / len, downY_ = gy / len;
    pull_ = clampf(len, 0.3f, 1.0f);
  } else {
    downX_ = 0.0f, downY_ = 1.0f, pull_ = 0.3f;
  }

  // Shaking stirs the water in proportion; a jolt sloshes it the other way.
  shake = clampf(shake, 0.0f, 3.5f);
  if (shake > 0.25f && energy_ < 0.4f) spin_ = (rand() & 1) ? 1.0f : -1.0f;
  energy_ = clampf(energy_ * std::exp(-dt / kEnergyFades) + shake * dt * 1.5f, 0.0f, kMaxEnergy);
  waterX_ += -kickX * 260.0f * dt * 6.0f;
  waterY_ += -kickY * 260.0f * dt * 6.0f;
  const float slosh = std::exp(-dt * 1.4f);
  waterX_ *= slosh, waterY_ *= slosh;

  // Shaking lifts settled snow: the harder, the more.
  const float liftChance = (shake * 0.9f + (energy_ > 1.0f ? (energy_ - 1.0f) * 0.25f : 0.0f)) * dt;
  if (liftChance > 0.0f) {
    for (int cy = 0; cy < kGrid; ++cy) {
      for (int cx = 0; cx < kGrid; ++cx) {
        const uint8_t c = cells_[cy * kGrid + cx];
        if (c == 0 || c == kSolid) continue;
        if (rand01() < liftChance) release(cx, cy, 40.0f + 50.0f * shake, -downX_, -downY_);
      }
    }
  }

  // Flakes sink, swirl and pile up. Each one is its own: a weight (big
  // flakes sink faster and are slower to follow the water), a flutter from
  // side to side as it falls, and its own random knocks while the water is
  // stirred, so neighbours don't travel together in ribbons.
  const bool sticky = energy_ < kStickBelow;
  const float perpX = -downY_, perpY = downX_;
  const float knock = (energy_ * kTumble + shake * 120.0f) * dt;
  for (int i = 0; i < kFlakes; ++i) {
    SnowFlake& f = flakes_[i];
    if (!f.flying) continue;
    float sx, sy;
    swirl(f.x, f.y, &sx, &sy);
    const float sink = kSettleSpeed * pull_ * (0.55f + 0.3f * f.size);
    const float flutter = std::sin(time_ * (1.1f + 0.23f * (i % 7)) + i * 2.399f) * (5.0f + 2.5f * f.size);
    const float tx = downX_ * sink + perpX * flutter + sx * energy_ * kSwirlSpeed + waterX_;
    const float ty = downY_ * sink + perpY * flutter + sy * energy_ * kSwirlSpeed + waterY_;
    const float rate = 4.5f - f.size;  // 3.5 a second for the finest, 1.5 for the biggest
    const float follow = dt * rate < 1.0f ? dt * rate : 1.0f;
    f.vx += (tx - f.vx) * follow;
    f.vy += (ty - f.vy) * follow;
    if (knock > 0.0f) {
      f.vx += (rand01() - 0.5f) * 2.0f * knock;
      f.vy += (rand01() - 0.5f) * 2.0f * knock;
    }
    const int ccx = static_cast<int>(f.x / kCell), ccy = static_cast<int>(f.y / kCell);
    const float nx = f.x + f.vx * dt, ny = f.y + f.vy * dt;
    const int ncx = static_cast<int>(nx / kCell), ncy = static_cast<int>(ny / kCell);
    if (!blocked(ncx, ncy)) {
      f.x = nx, f.y = ny;
      continue;
    }
    // Hit the glass, the floor, the snowman or a pile.
    const bool down = f.vx * downX_ + f.vy * downY_ > 0.0f;
    if (sticky && down && !blocked(ccx, ccy)) {
      ++cells_[ccy * kGrid + ccx];
      f.flying = false;
      continue;
    }
    // Bounce off, losing some speed.
    const float ex = nx - centre_, ey = ny - centre_;
    const float el = std::sqrt(ex * ex + ey * ey);
    if (el > radius_ * 0.8f && el > 0.0f) {
      const float ux = ex / el, uy = ey / el;
      const float dot = f.vx * ux + f.vy * uy;
      if (dot > 0.0f) f.vx -= 1.6f * dot * ux, f.vy -= 1.6f * dot * uy;
    } else {
      f.vx = -f.vx * 0.5f, f.vy = -f.vy * 0.5f;
    }
    if (blocked(ccx, ccy)) {
      // Buried (a pile grew round it) or pushed into something: if there is
      // room in the cell above, it settles there; otherwise it climbs out,
      // toward the middle when near the glass.
      const int ux = static_cast<int>((f.x - downX_ * kCell) / kCell);
      const int uy = static_cast<int>((f.y - downY_ * kCell) / kCell);
      if (sticky && !blocked(ux, uy)) {
        ++cells_[uy * kGrid + ux];
        f.flying = false;
        continue;
      }
      const float ox = f.x - centre_, oy = f.y - centre_;
      if (ox * ox + oy * oy > radius_ * radius_ * 0.85f) {
        const float ol = std::sqrt(ox * ox + oy * oy);
        f.x -= ox / ol * kCell, f.y -= oy / ol * kCell;
      } else {
        f.x -= downX_ * kCell, f.y -= downY_ * kCell;
      }
    }
  }

  // Settled snow slides downhill, a little at a time, like sand.
  const int stepX = downX_ > 0.38f ? 1 : (downX_ < -0.38f ? -1 : 0);
  const int stepY = downY_ > 0.38f ? 1 : (downY_ < -0.38f ? -1 : 0);
  int ring = 0;
  for (int k = 0; k < 8; ++k) {
    if (kRingX[k] == stepX && kRingY[k] == stepY) ring = k;
  }
  const int checks = kGrid * kGrid / 3;
  for (int i = 0; i < checks; ++i) {
    const uint32_t r = rand();
    const int cx = static_cast<int>(r % kGrid), cy = static_cast<int>((r >> 8) % kGrid);
    uint8_t& c = cells_[cy * kGrid + cx];
    if (c == 0 || c == kSolid) continue;
    int tx = cx + stepX, ty = cy + stepY;
    if (blocked(tx, ty)) {
      // Slide off down a slope: one turn either side of straight down.
      const int at = ring;
      const int first = (r >> 20) & 1 ? 1 : 7;
      tx = cx + kRingX[(at + first) & 7], ty = cy + kRingY[(at + first) & 7];
      if (blocked(tx, ty)) {
        tx = cx + kRingX[(at + 8 - first) & 7], ty = cy + kRingY[(at + 8 - first) & 7];
        if (blocked(tx, ty)) {
          // Snow is light: the top of a heap now and then slumps sideways
          // onto a lower spot, so heaps spread out flatter than sand.
          const int sideX = kRingX[(at + (first == 1 ? 2 : 6)) & 7], sideY = kRingY[(at + (first == 1 ? 2 : 6)) & 7];
          const int ux = cx - stepX, uy = cy - stepY;
          tx = cx + sideX, ty = cy + sideY;
          const uint8_t under = cell(cx + stepX, cy + stepY);
          const bool top = cell(ux, uy) == 0 && under != kSolid;  // a heap, not a dusting
          const bool supported = blocked(tx + stepX, ty + stepY);
          if (!top || !supported || blocked(tx, ty) || ((r >> 24) & 1) != 0) continue;
        }
      }
    }
    --c;
    ++cells_[ty * kGrid + tx];
  }
}

void SnowGlobe::kick(float amount) {
  amount = clampf(amount, 0.0f, 1.5f);
  for (SnowFlake& f : flakes_) {
    if (!f.flying) continue;
    const float side = (rand01() - 0.5f) * 36.0f, up = 8.0f + 26.0f * rand01();
    f.vx += (-downY_ * side - downX_ * up) * amount;
    f.vy += (downX_ * side - downY_ * up) * amount;
  }
  // A few flakes hop off the tops of the piles.
  int hops = static_cast<int>(amount * 10.0f);
  for (int tries = 0; tries < 600 && hops > 0; ++tries) {
    const uint32_t r = rand();
    const int cx = static_cast<int>(r % kGrid), cy = static_cast<int>((r >> 8) % kGrid);
    const uint8_t c = cells_[cy * kGrid + cx];
    if (c == 0 || c == kSolid) continue;
    const int ux = static_cast<int>(cx - downX_ * 1.5f), uy = static_cast<int>(cy - downY_ * 1.5f);
    if (blocked(ux, uy)) continue;  // only from the top of a pile
    release(cx, cy, 20.0f + 25.0f * amount, -downX_, -downY_);
    --hops;
  }
}

void SnowGlobe::stir(float x, float y, float amount) {
  energy_ = clampf(energy_ + amount * 0.6f, 0.0f, kMaxEnergy);
  const float reach = 70.0f;
  for (int cy = 0; cy < kGrid; ++cy) {
    for (int cx = 0; cx < kGrid; ++cx) {
      const uint8_t c = cells_[cy * kGrid + cx];
      if (c == 0 || c == kSolid) continue;
      const float dx = (cx + 0.5f) * kCell - x, dy = (cy + 0.5f) * kCell - y;
      if (dx * dx + dy * dy < reach * reach) release(cx, cy, 30.0f + 40.0f * amount, -downX_, -downY_);
    }
  }
}

}  // namespace fx
