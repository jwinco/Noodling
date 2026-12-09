#include "patterns/LighterPattern.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

#include <cmath>
#include <cstdio>

#include "patterns/PartyInfo.h"
#include "patterns/registry.h"

namespace {

constexpr float kPi = 3.14159265f;

float wrapAngle(float a) {
  while (a > kPi) a -= 2.0f * kPi;
  while (a < -kPi) a += 2.0f * kPi;
  return a;
}

// The flame's half width at `t` along it (0 the wick, 1 the tip), as a share
// of its greatest: a teardrop.
float flameWidth(float t) { return t < 0.3f ? 0.55f + 1.5f * t : (1.0f - t) / 0.7f; }

}  // namespace

void LighterPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  shake_.reset();
  touches_.reset();
  base_ = tip_ = tipSpeed_ = 0.0f;
  lit_ = 0.0f;  // it lights as it opens
  on_ = true;
  for (Spark& s : sparks_) s.life = 0.0f;
}

void LighterPattern::spark(float x, float y, float ux, float uy, int count) {
  for (Spark& s : sparks_) {
    if (count == 0) break;
    if (s.life > 0.0f) continue;
    seed_ = seed_ * 1664525u + 1013904223u;
    const float r1 = static_cast<float>((seed_ >> 8) & 1023) / 1023.0f - 0.5f;
    seed_ = seed_ * 1664525u + 1013904223u;
    const float r2 = static_cast<float>((seed_ >> 8) & 1023) / 1023.0f;
    const float speed = 120.0f + 180.0f * r2;
    s.x = x;
    s.y = y;
    s.vx = (ux - uy * r1 * 1.4f) * speed;
    s.vy = (uy + ux * r1 * 1.4f) * speed;
    s.life = 0.5f + 0.5f * r2;
    --count;
  }
}

void LighterPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  beat_.update(dt, frame.audio);
  touches_.update(dt, frame.touch);
  const float shake = shake_.update(dt, frame.gravity);
  time_ += dt;
  const bool gallery = frame.galleryVariant;
  const float pulse = beat_.pulse() * (gallery && frame.gentleEffects ? .34f : 1.f);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;

  // Which way is up, on the screen. Lying flat, there is no telling: straight
  // up the screen.
  float ux = -frame.gravity.x, uy = -frame.gravity.y;
  const float flat = std::sqrt(ux * ux + uy * uy);
  float want = 0.0f;
  if (flat > 0.2f) want = std::atan2(ux, -uy);
  base_ += wrapAngle(want - base_) * (1.0f - std::exp(-dt / 0.06f));
  // The tip on a spring behind the wick: it swings past and settles.
  const float k = 70.0f, damping = 7.0f;
  tipSpeed_ += (k * wrapAngle(base_ - tip_) - damping * tipSpeed_) * dt;
  tip_ = wrapAngle(tip_ + tipSpeed_ * dt);

  if (touches_.tap()) on_ = !on_;
  lit_ += ((on_ ? 1.0f : 0.0f) - lit_) * (1.0f - std::exp(-dt / (on_ ? 0.12f : 0.05f)));

  int crewUp = 0;
  if (frame.party != nullptr && frame.party->crew != nullptr) {
    crewUp = frame.party->crew->showing(static_cast<uint16_t>(kLighterApp));
  }
  const float crowd = 1.0f + 0.09f * static_cast<float>(crewUp < 5 ? crewUp : 5);
  const float gutter = 1.0f - 0.55f * std::fmin(1.0f, shake * 1.5f);
  const float flicker = 0.5f * std::sin(time_ * 13.0f) + 0.3f * std::sin(time_ * 7.3f + 1.0f) +
                        0.2f * std::sin(time_ * 23.0f + 2.0f);
  const float length = R * 0.5f * (1.0f + 0.3f * pulse + 0.05f * flicker) * crowd * gutter * lit_;
  const float width = R * 0.13f * (1.0f + 0.15f * pulse) * (0.8f + 0.2f * crowd) * (0.6f + 0.4f * lit_);

  // The warm glow round it.
  canvas.fillScreen(TFT_BLACK);
  const float wickX = cx, wickY = cy + R * 0.12f;
  for (int i = 8; i >= 1; --i) {
    const float f = static_cast<float>(i) / 8.0f;
    canvas.fillCircle(static_cast<int>(wickX + std::sin(base_) * length * 0.4f),
                      static_cast<int>(wickY - std::cos(base_) * length * 0.4f), static_cast<int>(R * (gallery ? .34f : .95f) * f),
                      os::hsv(0.06f, 0.95f, (0.05f + 0.07f * pulse) * (1.2f - f) * lit_ * 1.6f));
  }

  // The flame, from the wick up: a chain bending from the wick's angle to
  // the tip's, with a flicker that grows toward the tip.
  constexpr int kSteps = 30;
  float px[kSteps + 1], py[kSteps + 1];
  px[0] = wickX;
  py[0] = wickY;
  for (int i = 1; i <= kSteps; ++i) {
    const float t = static_cast<float>(i) / kSteps;
    const float a = base_ + wrapAngle(tip_ - base_) * t * t +
                    t * t * (0.12f + 0.25f * (1.0f - gutter)) * std::sin(time_ * 11.0f + t * 4.0f + flicker);
    px[i] = px[i - 1] + std::sin(a) * length / kSteps;
    py[i] = py[i - 1] - std::cos(a) * length / kSteps;
  }
  if (lit_ > 0.05f) {
    struct Layer {
      float scale, hue, sat, value;
    };
    const Layer layers[] = {
        {1.0f, 0.03f, 1.0f, 0.85f},  // red-orange outside
        {0.72f, 0.08f, 0.95f, 1.0f},  // orange
        {0.45f, 0.13f, 0.7f, 1.0f},   // yellow
        {0.22f, 0.14f, 0.15f, 1.0f},  // white-hot core
    };
    for (const Layer& layer : layers) {
      for (int i = 0; i <= kSteps; ++i) {
        const float t = static_cast<float>(i) / kSteps;
        const float r = width * layer.scale * flameWidth(t);
        if (r < 1.0f) continue;
        const float v = layer.value * (0.85f + 0.15f * pulse) * (0.5f + 0.5f * lit_);
        canvas.fillCircle(static_cast<int>(px[i]), static_cast<int>(py[i]), static_cast<int>(r),
                          os::hsv(layer.hue, layer.sat, v));
      }
    }
    if (gallery) {
      for (int j = 1; j < kSteps - 3; ++j) {
        const float u = j / float(kSteps);
        const float wrinkle = std::sin(time_ * 16.f + u * 10.f);
        const float x = px[j] + width * .34f * wrinkle * flameWidth(u);
        const float length = 2.f + 4.f * (1.f - u);
        canvas.drawWideLine(x, py[j], x + wrinkle * length, py[j] - length, 1.1f,
                            os::hsv(.07f + .08f * (1.f - u), .26f, .58f + .23f * pulse));
      }
    }
    // The blue at the root.
    canvas.fillCircle(static_cast<int>(px[1]), static_cast<int>(py[1]), static_cast<int>(width * 0.22f),
                      os::hsv(0.62f, 0.75f, 0.7f * lit_));
    if (beat_.beat()) {
      const float a = tip_;
      spark(px[kSteps], py[kSteps], std::sin(a), -std::cos(a), 6);
    }
  }

  // Sparks rise, slow and fade.
  for (Spark& s : sparks_) {
    if (s.life <= 0.0f) continue;
    s.life -= dt;
    s.vx *= 1.0f - 1.5f * dt;
    s.vy *= 1.0f - 1.5f * dt;
    s.x += s.vx * dt;
    s.y += s.vy * dt;
    const float v = s.life < 0.0f ? 0.0f : std::fmin(1.0f, s.life * 1.6f);
    canvas.fillCircle(static_cast<int>(s.x), static_cast<int>(s.y), 3, os::hsv(0.08f - 0.06f * (1.0f - v), 0.9f, v));
  }

#ifndef TOTEM_VISUALIZERS_ONLY
  if (gallery) {
    gpt::art::draw(canvas, gpt::art::lighter, {cx, wickY + R * .30f},
                  {R * .47f, R * .60f}, 0.f, os::hsv(.064f, .67f, .70f), .07f * lit_ + .04f * pulse);
  } else
#endif
  {
    // The lighter itself, fixed to the watch.
    const int bw = static_cast<int>(R * 0.42f);
    const int top = static_cast<int>(cy + R * 0.18f);
    canvas.fillRoundRect(static_cast<int>(cx - bw * 0.5f), static_cast<int>(cy + R * 0.34f), bw,
                         static_cast<int>(R * 0.8f), static_cast<int>(R * 0.08f), os::hsv(0.9f, 0.85f, 0.55f));
    canvas.fillRect(static_cast<int>(cx - bw * 0.5f + R * 0.05f), static_cast<int>(cy + R * 0.38f),
                    static_cast<int>(R * 0.06f), static_cast<int>(R * 0.6f), os::hsv(0.9f, 0.4f, 0.8f));  // the shine
    canvas.fillRect(static_cast<int>(cx - bw * 0.5f), top, bw, static_cast<int>(R * 0.17f),
                    os::hsv(0.6f, 0.08f, 0.7f));  // the metal top
    canvas.fillCircle(static_cast<int>(cx + bw * 0.22f), static_cast<int>(top + R * 0.02f),
                      static_cast<int>(R * 0.07f), os::hsv(0.6f, 0.1f, 0.45f));  // the wheel
  }
  if (crewUp > 0) {
    char line[24];
    std::snprintf(line, sizeof(line), "+%d", crewUp);
    os::text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, line, cx, cy + R * 0.58f);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.9f, 0.2f, 1.0f), crewUp == 1 ? "lighter" : "lighters",
             cx, cy + R * 0.7f);
  }
}
