#include "patterns/BeesPattern.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

#include <cmath>
#include <cstdio>

#include "os/AppKit.h"
#include "patterns/PartyInfo.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr int kOwnBees = 12;
constexpr int kBeesPerFriend = 5;
constexpr int kMaxQueens = 8;

float hash(int i, int salt) {
  uint32_t h = static_cast<uint32_t>(i) * 2654435761u + static_cast<uint32_t>(salt) * 40503u;
  h ^= h >> 13;
  h *= 1274126177u;
  h ^= h >> 16;
  return static_cast<float>(h & 0xFFFF) / 65535.0f;
}

}  // namespace

void BeesPattern::begin(int width, int height) {
  beat_.reset();
  shake_.reset();
  sx_ = width * 0.5f;
  sy_ = height * 0.5f;
  burst_ = 0.0f;
  const float R = (width < height ? width : height) * 0.5f;
  for (int i = 0; i < kMaxBees; ++i) {
    Bee& b = bees_[i];
    b.radius = R * (0.12f + 0.4f * hash(i, 1));
    b.w1 = (0.8f + 1.6f * hash(i, 2)) * (hash(i, 3) < 0.5f ? -1.0f : 1.0f);
    b.w2 = 0.7f + 1.5f * hash(i, 4);
    b.p1 = 2.0f * kPi * hash(i, 5);
    b.p2 = 2.0f * kPi * hash(i, 6);
    b.x = sx_;
    b.y = sy_;
    b.hx = 1.0f;
    b.hy = 0.0f;
  }
}

void BeesPattern::drawBee(M5Canvas& canvas, float x, float y, float hx, float hy, float size, float flap,
                          float glow, bool gallery) {
  const float px = -hy, py = hx;  // across the body
  // Wings first, so the body sits on them.
  const float wing = size * (.18f + .14f * flap);
  const uint16_t wingColour = os::hsv(0.55f, 0.12f, 0.6f + 0.4f * glow);
  canvas.fillCircle(static_cast<int>(x + px * size * 0.32f), static_cast<int>(y + py * size * 0.32f),
                    static_cast<int>(wing), wingColour);
  canvas.fillCircle(static_cast<int>(x - px * size * 0.32f), static_cast<int>(y - py * size * 0.32f),
                    static_cast<int>(wing), wingColour);
#ifndef TOTEM_VISUALIZERS_ONLY
  if (gallery) {
    gpt::art::draw(canvas, gpt::art::honeybee, {x, y},
                   {.89f * size, 1.42f * size}, std::atan2(hx, -hy),
                   os::hsv(.12f, .44f, .87f), .08f * glow);
    return;
  }
#else
  (void)gallery;
#endif
  // The body, tail to head.
  canvas.drawWideLine(x - hx * size * 0.55f, y - hy * size * 0.55f, x + hx * size * 0.4f, y + hy * size * 0.4f,
                      size * 0.38f, os::hsv(0.12f, 0.95f, 0.9f + 0.1f * glow));
  for (int s = 0; s < 2; ++s) {  // the stripes
    const float at = -0.3f + 0.3f * s;
    const float bx = x + hx * size * at, by = y + hy * size * at;
    canvas.drawWideLine(bx - px * size * 0.3f, by - py * size * 0.3f, bx + px * size * 0.3f, by + py * size * 0.3f,
                        size * 0.08f, TFT_BLACK);
  }
  canvas.fillCircle(static_cast<int>(x + hx * size * 0.55f), static_cast<int>(y + hy * size * 0.55f),
                    static_cast<int>(size * 0.2f), os::hsv(0.0f, 0.0f, 0.12f));  // the head
}

void BeesPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  beat_.update(dt, frame.audio);
  const float shake = shake_.update(dt, frame.gravity);
  time_ += dt;
  const bool gallery = frame.galleryVariant;
  const float pulse = beat_.pulse() * (gallery && frame.gentleEffects ? .34f : 1.f);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;

  // The comb, glowing out from the middle on the beat.
  canvas.fillScreen(TFT_BLACK);
  const float cell = R * 0.16f;
  const float rowH = cell * 1.5f, colW = cell * 1.732f;
  for (int row = -8; row <= 8; ++row) {
    for (int col = -7; col <= 7; ++col) {
      const float hxc = cx + col * colW + (row & 1) * colW * 0.5f, hyc = cy + row * rowH;
      const float d = std::sqrt((hxc - cx) * (hxc - cx) + (hyc - cy) * (hyc - cy)) / R;
      if (d > (gallery ? .57f : 1.08f)) continue;
      const float glow = pulse * std::fmax(0.0f, 1.0f - d * 0.8f);
      const uint16_t edge = os::hsv(.10f, .90f, (gallery ? .11f : .22f) + .45f * glow);
      if (glow > 0.25f) {
        canvas.fillCircle(static_cast<int>(hxc), static_cast<int>(hyc), static_cast<int>(cell * 0.7f),
                          os::hsv(0.1f, 0.95f, 0.1f + 0.3f * glow));
      }
      for (int k = 0; k < 6; ++k) {
        const float a0 = kPi / 6.0f + k * kPi / 3.0f, a1 = a0 + kPi / 3.0f;
        canvas.drawLine(static_cast<int>(hxc + std::cos(a0) * cell), static_cast<int>(hyc + std::sin(a0) * cell),
                        static_cast<int>(hxc + std::cos(a1) * cell), static_cast<int>(hyc + std::sin(a1) * cell),
                        edge);
      }
    }
  }

  // Where the swarm heads: a finger, or a slow wander, drifting with a
  // sideways tilt.
  float tx = cx + R * 0.25f * std::sin(time_ * 0.31f) + R * 0.45f * frame.gravity.x;
  float ty = cy + R * 0.2f * std::sin(time_ * 0.23f + 1.0f);
  if (frame.touch.down) {
    tx = static_cast<float>(frame.touch.x);
    ty = static_cast<float>(frame.touch.y);
  }
  const float follow = 1.0f - std::exp(-dt / (frame.touch.down ? 0.35f : 1.2f));
  sx_ += (tx - sx_) * follow;
  sy_ += (ty - sy_) * follow;
  if (beat_.beat()) burst_ = 1.0f;
  burst_ *= std::exp(-dt / 0.25f);
  const float spread = 1.0f + (gallery ? 0.f : .45f) * burst_ + 1.3f * std::fmin(1.0f, shake);

  const fx::Crew* crew = frame.party != nullptr ? frame.party->crew : nullptr;
  const int friends = crew != nullptr ? crew->count() : 0;
  const int queens = friends < kMaxQueens ? friends : kMaxQueens;
  int count = kOwnBees + kBeesPerFriend * friends;
  if (count + queens > kMaxBees) count = kMaxBees - queens;

  const float flap = .5f + .5f * std::sin(time_ * (gallery ? 46.f : 70.f));
  for (int i = 0; i < count + queens; ++i) {
    Bee& b = bees_[i];
    const bool queen = i >= count;
    const float t = time_;
    const float r = b.radius * spread * (queen ? 0.7f : 1.0f);
    float x = sx_ + r * std::cos(b.w1 * t + b.p1) + R * 0.02f * std::sin(t * 9.0f + b.p2);
    float y = sy_ + r * 0.75f * std::sin(b.w2 * t + b.p2) + R * 0.02f * std::sin(t * 11.0f + b.p1);
    // Keep them on the round screen.
    const float dx = x - cx, dy = y - cy, d = std::sqrt(dx * dx + dy * dy);
    if (d > R * 0.9f) {
      x = cx + dx * R * 0.9f / d;
      y = cy + dy * R * 0.9f / d;
    }
    const float mx = x - b.x, my = y - b.y, m = std::sqrt(mx * mx + my * my);
    if (m > 0.5f) {
      b.hx += (mx / m - b.hx) * 0.3f;
      b.hy += (my / m - b.hy) * 0.3f;
      const float hl = std::sqrt(b.hx * b.hx + b.hy * b.hy);
      if (hl > 0.01f) {
        b.hx /= hl;
        b.hy /= hl;
      }
    }
    b.x = x;
    b.y = y;
    const float size = R * (queen ? 0.13f : 0.075f) * (1.0f + 0.15f * pulse);
    drawBee(canvas, x, y, b.hx, b.hy, size, (i & 1) ? flap : 1.0f - flap, pulse, gallery);
    if (queen) {
      os::text(canvas, &fonts::FreeSansBold9pt7b, TFT_WHITE, crew->member(i - count).name, x, y - size * 0.95f);
    }
  }
}
