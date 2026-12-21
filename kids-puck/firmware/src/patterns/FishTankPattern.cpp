#include "patterns/FishTankPattern.h"

#include <cmath>

#include "app/Sound.h"
#include "os/AppKit.h"
#include "patterns/fastdraw.h"

namespace {

constexpr float kPi = 3.14159265f;
// Bubblers: two little stones on the sand that bubbles rise from.
constexpr float kBubblerX[2] = {-0.42f, 0.5f};

float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

}  // namespace

void FishTankPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  seed_ = seed_ * 1103515245u + 12345u;
  tank_.reset(seed_);
  beat_.reset();
  for (auto& b : bubbles_) b.live = false;
  for (int i = 0; i < fx::kTankFish; ++i) facing_[i] = tank_.fish(i).vx >= 0.0f ? 1.0f : -1.0f;
  time_ = 0.0f;
  bubbleIn_ = 0.0f;
  ripple_ = 0.0f;
  wasDown_ = true;
}

void FishTankPattern::addBubble(float x, float y, float r) {
  for (auto& b : bubbles_) {
    if (b.live) continue;
    b.live = true;
    b.x = x;
    b.y = y;
    b.r = r;
    seed_ = seed_ * 1664525u + 1013904223u;
    b.phase = static_cast<float>(seed_ >> 20) * 0.006f;
    return;
  }
}

void FishTankPattern::drawFish(M5Canvas& c, int i, float cx, float cy, float R, float glow) const {
  const fx::TankFish& f = tank_.fish(i);
  const float dir = facing_[i];
  const float wiggle = f.full * std::sin(time_ * 18.0f) * 0.06f;  // a happy wiggle after eating
  const float L = f.size * R * (1.0f + 0.06f * glow);
  const float x = cx + f.x * R, y = cy + f.y * R + wiggle * R;
  const uint16_t body = os::hsv(f.hue, 0.75f, 0.85f + 0.15f * glow);
  const uint16_t fin = os::hsv(f.hue + 0.04f, 0.85f, 0.7f + 0.3f * glow);
  const uint16_t belly = os::hsv(f.hue + 0.03f, 0.35f, 1.0f);
  // The tail, wagging behind.
  const float wag = std::sin(f.wag) * 0.22f * L;
  const float tx = x - dir * 0.42f * L;
  c.fillTriangle(static_cast<int>(tx), static_cast<int>(y), static_cast<int>(tx - dir * 0.38f * L),
                 static_cast<int>(y - 0.3f * L + wag), static_cast<int>(tx - dir * 0.38f * L),
                 static_cast<int>(y + 0.3f * L + wag), fin);
  // A fin on top.
  c.fillTriangle(static_cast<int>(x - dir * 0.15f * L), static_cast<int>(y - 0.22f * L),
                 static_cast<int>(x + dir * 0.12f * L), static_cast<int>(y - 0.22f * L),
                 static_cast<int>(x - dir * 0.25f * L), static_cast<int>(y - 0.42f * L), fin);
  // The body: a plump oval with a pale belly and a stripe.
  c.fillEllipse(static_cast<int>(x), static_cast<int>(y), static_cast<int>(0.5f * L), static_cast<int>(0.3f * L), body);
  c.fillEllipse(static_cast<int>(x + dir * 0.04f * L), static_cast<int>(y + 0.12f * L), static_cast<int>(0.34f * L),
                static_cast<int>(0.13f * L), belly);
  fastdraw::wideLine(c, x - dir * 0.12f * L, y - 0.24f * L, x - dir * 0.12f * L, y + 0.2f * L, 0.08f * L, fin);
  // A big friendly eye and a smile.
  const float ex = x + dir * 0.26f * L, ey = y - 0.07f * L;
  fastdraw::circle(c, ex, ey, 0.12f * L, TFT_WHITE);
  fastdraw::circle(c, ex + dir * 0.03f * L, ey + 0.01f * L, 0.065f * L, TFT_BLACK);
  fastdraw::circle(c, ex + dir * 0.01f * L, ey - 0.04f * L, 0.025f * L + 0.5f, TFT_WHITE);
  const float mx = x + dir * 0.4f * L, my = y + 0.08f * L;
  fastdraw::wideLine(c, mx - dir * 0.08f * L, my - 0.02f * L, mx, my + 0.02f * L, 0.035f * L + 1.0f,
                     os::hsv(0.97f, 0.6f, 0.55f));
  // Just fed: a little heart over its head.
  if (f.full > 0.2f) {
    const float hy = y - 0.6f * L - (1.0f - f.full) * 0.4f * L, hs = 0.09f * L * f.full + 1.0f;
    const uint16_t heart = os::hsv(0.97f, 0.6f, f.full);
    fastdraw::circle(c, x - hs * 0.55f, hy, hs * 0.6f, heart);
    fastdraw::circle(c, x + hs * 0.55f, hy, hs * 0.6f, heart);
    c.fillTriangle(static_cast<int>(x - hs * 1.15f), static_cast<int>(hy + hs * 0.15f),
                   static_cast<int>(x + hs * 1.15f), static_cast<int>(hy + hs * 0.15f), static_cast<int>(x),
                   static_cast<int>(hy + hs * 1.3f), heart);
  }
}

void FishTankPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float dt = frame.dt;
  time_ += dt;
  const float W = static_cast<float>(canvas.width()), H = static_cast<float>(canvas.height());
  const float cx = W * 0.5f, cy = H * 0.5f, R = cx < cy ? cx : cy;
  const float pulse = beat_.pulse();

  // A tap feeds the fish.
  if (frame.touch.down && !wasDown_) {
    if (tank_.drop(clampf((frame.touch.x - cx) / R, -0.7f, 0.7f)) > 0) sound::play(fx::Sound::Pop, 1.3f);
  }
  wasDown_ = frame.touch.down;

  if (tank_.step(dt, frame.gravity.x, frame.gravity.y) > 0) sound::play(fx::Sound::Munch, 1.4f);

  // Bubbles: a lazy one now and then, a stream on every beat.
  bubbleIn_ -= dt;
  if (bubbleIn_ <= 0.0f) {
    bubbleIn_ = 0.7f;
    addBubble(kBubblerX[static_cast<int>(time_) & 1], fx::kTankFloor - 0.03f, 0.018f);
  }
  if (beat_.beat()) {
    ripple_ = 1.0f;
    for (int k = 0; k < 4; ++k) {
      const float bx = kBubblerX[(beat_.count() + k) & 1] + (k - 1.5f) * 0.02f;
      addBubble(bx, fx::kTankFloor - 0.03f - k * 0.05f, 0.018f + 0.008f * (k & 1));
    }
  }
  ripple_ = std::fmax(0.0f, ripple_ - dt * 2.0f);

  canvas.fillScreen(TFT_BLACK);

  // The water: rows from the surface down, a little deeper blue lower down.
  // The surface gets a gentle wave, and a ripple on the beat.
  // Down for the water (it stays level with the ground) and along its surface.
  const float dx = tank_.downX(), dy = tank_.downY();
  const float wave = 0.012f + 0.02f * ripple_;
  for (int row = 0; row < static_cast<int>(H); row += 2) {
    const float yn = (row + 1.0f - cy) / R;
    if (std::fabs(yn) >= 1.0f) continue;
    const float half = std::sqrt(1.0f - yn * yn);
    // Water is where x dx + y dy > kTankSurface: a span of this row.
    float x0 = -half, x1 = half;
    const float need = fx::kTankSurface - yn * dy;
    if (std::fabs(dx) < 1e-4f) {
      if (need >= 0.0f) continue;
    } else if (dx > 0.0f) {
      x0 = std::fmax(x0, need / dx);
    } else {
      x1 = std::fmin(x1, need / dx);
    }
    if (x1 <= x0) continue;
    const float depth = clampf(tank_.depth(0.5f * (x0 + x1), yn) / 1.4f, 0.0f, 1.0f);
    const uint16_t water = os::hsv(0.58f + 0.04f * depth, 0.85f, 0.62f - 0.3f * depth);
    canvas.fillRect(static_cast<int>(cx + x0 * R), row, static_cast<int>((x1 - x0) * R) + 1, 2, water);
  }
  // The surface line, light and wavy.
  {
    const uint16_t foam = os::hsv(0.53f, 0.35f, 0.9f + 0.1f * ripple_);
    bool have = false;
    float px = 0.0f, py = 0.0f;
    for (int k = 0; k <= 24; ++k) {
      const float t = -1.0f + k / 12.0f;
      float xn, yn;
      tank_.surfacePoint(t, &xn, &yn);
      const float w = std::sin(t * 9.0f + time_ * 2.5f) * wave;
      xn += w * dx, yn += w * dy;
      if (xn * xn + yn * yn > 0.98f) {
        have = false;
        continue;
      }
      const float sx = cx + xn * R, sy = cy + yn * R;
      if (have) fastdraw::wideLine(canvas, px, py, sx, sy, 3.0f, foam);
      px = sx, py = sy, have = true;
    }
  }

  // Sand, with coloured pebbles and a starfish.
  for (int row = static_cast<int>(cy + fx::kTankFloor * R); row < static_cast<int>(H); row += 2) {
    const float yn = (row + 1.0f - cy) / R;
    if (yn >= 1.0f) break;
    const float half = std::sqrt(1.0f - yn * yn);
    const float bump = 0.015f * std::sin(yn * 40.0f);
    canvas.fillRect(static_cast<int>(cx - half * R), row, static_cast<int>(2.0f * half * R) + 1, 2,
                    os::hsv(0.07f, 0.45f, 0.78f - 0.15f * (yn - fx::kTankFloor) + bump));
  }
  static constexpr float kPebbles[7][3] = {{-0.55f, 0.7f, 0.0f}, {-0.3f, 0.76f, 0.55f}, {-0.05f, 0.68f, 0.85f},
                                           {0.18f, 0.74f, 0.6f}, {0.38f, 0.7f, 0.95f},  {0.62f, 0.66f, 0.75f},
                                           {0.08f, 0.85f, 0.15f}};
  for (const auto& p : kPebbles) {
    fastdraw::circle(canvas, cx + p[0] * R, cy + p[1] * R, R * 0.03f, os::hsv(p[2], 0.55f, 0.9f));
  }
  {
    const float sx = cx - 0.2f * R, sy = cy + 0.7f * R, sr = 0.075f * R;
    const uint16_t star = os::hsv(0.98f, 0.6f, 1.0f);
    for (int k = 0; k < 5; ++k) {
      const float a = -kPi * 0.5f + k * 2.0f * kPi / 5.0f;
      fastdraw::wedgeLine(canvas, sx, sy, sx + std::cos(a) * sr, sy + std::sin(a) * sr, sr * 0.32f, 1.5f, star);
    }
  }
  // Bubblers.
  for (float bx : kBubblerX) {
    fastdraw::circle(canvas, cx + bx * R, cy + fx::kTankFloor * R, R * 0.045f, os::hsv(0.6f, 0.15f, 0.55f));
  }

  // Seaweed: teal and pink ribbons swaying with the water.
  static constexpr float kWeeds[4][3] = {{-0.68f, 0.45f, 0.48f}, {-0.6f, 0.95f, 0.38f}, {0.3f, 0.47f, 0.5f},
                                         {0.7f, 0.9f, 0.35f}};
  for (int w = 0; w < 4; ++w) {
    const float bx = kWeeds[w][0], tall = kWeeds[w][2];
    float px = cx + bx * R, py = cy + (fx::kTankFloor + 0.02f) * R;
    for (int k = 1; k <= 8; ++k) {
      const float t = k / 8.0f;
      // Seaweed floats up, so it leans away from the water's down.
      const float sway = std::sin(time_ * 1.3f + w * 1.7f + t * 2.5f) * 0.05f * t - dx * 0.3f * t * t;
      const float nx = cx + (bx + sway) * R, ny = cy + (fx::kTankFloor - tall * t) * R;
      fastdraw::wideLine(canvas, px, py, nx, ny, R * (0.05f - 0.03f * t),
                         os::hsv(kWeeds[w][1], 0.7f, 0.6f + 0.25f * t + 0.15f * pulse));
      px = nx;
      py = ny;
    }
  }

  // Food flakes.
  for (int j = 0; j < fx::kTankFood; ++j) {
    const fx::TankFood& food = tank_.food(j);
    if (!food.live) continue;
    const float fade = food.age > fx::kFoodLasts - 3.0f ? (fx::kFoodLasts - food.age) / 3.0f : 1.0f;
    const float s = R * 0.022f;
    canvas.fillRect(static_cast<int>(cx + food.x * R - s * 0.5f), static_cast<int>(cy + food.y * R - s * 0.5f),
                    static_cast<int>(s) + 1, static_cast<int>(s) + 1, os::hsv(0.05f, 0.8f, 0.95f * fade));
  }

  // Fish, facing the way they swim.
  for (int i = 0; i < fx::kTankFish; ++i) {
    const float vx = tank_.fish(i).vx;
    if (vx > 0.02f) facing_[i] = 1.0f;
    if (vx < -0.02f) facing_[i] = -1.0f;
    drawFish(canvas, i, cx, cy, R, pulse);
  }

  // Bubbles rise with a wobble and pop at the surface.
  for (auto& b : bubbles_) {
    if (!b.live) continue;
    // Up is against the water's down.
    const float rise = dt * (0.22f + b.r * 6.0f);
    b.x -= rise * dx, b.y -= rise * dy;
    b.phase += dt * 4.0f;
    const float x = b.x + std::sin(b.phase) * 0.015f * dy;
    if (tank_.depth(x, b.y) < b.r || x * x + b.y * b.y > 0.95f) {
      b.live = false;
      continue;
    }
    const float bx = cx + x * R, by = cy + b.y * R, br = b.r * R * (1.0f + 0.25f * pulse);
    canvas.drawCircle(static_cast<int>(bx), static_cast<int>(by), static_cast<int>(br), os::hsv(0.52f, 0.25f, 1.0f));
    fastdraw::circle(canvas, bx - br * 0.35f, by - br * 0.35f, br * 0.3f + 0.5f, TFT_WHITE);
  }
}
