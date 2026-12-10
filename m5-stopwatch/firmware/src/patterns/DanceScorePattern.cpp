#include "patterns/DanceScorePattern.h"

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr int kSegments = 48;

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s, v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}

}  // namespace

void DanceScorePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  turn_ = 0.0f;
  for (Spark& s : sparks_) s.life = 0.0f;
}

void DanceScorePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  const fx::DanceMeter& dance = *frame.party->dance;
  const float now = dance.intensity();
  turn_ += frame.dt * 0.3f;  // steady

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  canvas.fillScreen(hsv(0.75f, 0.8f, 0.04f * pulse));

  // The ring: lit as far round as you are dancing hard, in a rainbow.
  const int lit = static_cast<int>(std::lround(now * kSegments));
  for (int i = 0; i < kSegments; ++i) {
    const float a = -kPi * 0.5f + kTwoPi * i / kSegments;
    const float b = a + kTwoPi / kSegments * 0.7f;
    const bool on = i < lit;
    const float hue = turn_ * 0.05f + static_cast<float>(i) / kSegments;
    const uint16_t c = on ? hsv(hue, 0.8f, 0.7f + 0.3f * pulse) : hsv(hue, 0.5f, 0.12f);
    for (float r = R * 0.80f; r < R * 0.94f; r += 2.0f) {
      fastdraw::wideLine(canvas, cx + r * std::cos(a), cy + r * std::sin(a), cx + r * std::cos(b), cy + r * std::sin(b), 2.5f, c);
    }
  }

  // Sparks thrown off the ring on the beat, more the harder you dance.
  if (beat_.beat() && now > 0.15f) {
    const int count = static_cast<int>(now * 10.0f);
    for (int k = 0; k < count; ++k) {
      seed_ = seed_ * 1664525u + 1013904223u;
      const float a = kTwoPi * static_cast<float>(seed_ >> 8) / 16777216.0f;
      Spark& s = sparks_[nextSpark_];
      nextSpark_ = (nextSpark_ + 1) % kSparks;
      s.x = cx + R * 0.87f * std::cos(a);
      s.y = cy + R * 0.87f * std::sin(a);
      s.vx = -std::cos(a) * R * 0.5f;
      s.vy = -std::sin(a) * R * 0.5f;
      s.life = 1.0f;
      s.hue = a / kTwoPi;
    }
  }
  for (Spark& s : sparks_) {
    if (s.life <= 0.0f) continue;
    s.x += s.vx * frame.dt;
    s.y += s.vy * frame.dt;
    s.life -= frame.dt * 1.4f;
    fastdraw::circle(canvas, s.x, s.y, 2.0f + 3.0f * s.life, hsv(s.hue, 0.6f, s.life));
  }

  // The score, and how you are doing.
  char text[24];
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(1.7f + 0.15f * pulse);
  canvas.setTextColor(TFT_WHITE);
  std::snprintf(text, sizeof(text), "%d", static_cast<int>(dance.points()));
  canvas.drawString(text, static_cast<int>(cx), static_cast<int>(cy - R * 0.12f));
  canvas.setTextSize(1);
  canvas.setFont(&fonts::FreeSans12pt7b);
  canvas.setTextColor(hsv(0.0f, 0.0f, 0.7f));
  canvas.drawString("dance points", static_cast<int>(cx), static_cast<int>(cy + R * 0.10f));
  canvas.setFont(&fonts::FreeSansBold18pt7b);
  canvas.setTextColor(hsv(turn_ * 0.05f + now * 0.5f, 0.7f, 1.0f));
  canvas.drawString(dance.mood(), static_cast<int>(cx), static_cast<int>(cy + R * 0.33f));

  // Eleven quick taps: a banana, for scale.
  sinceTap_ += frame.dt;
  if (frame.touch.down && !wasDown_) {
    taps_ = sinceTap_ < 0.6f ? taps_ + 1 : 1;
    sinceTap_ = 0.0f;
    if (taps_ >= 11 && (frame.party == nullptr || frame.party->easterEggs)) {
      banana_ = 6.0f;
      taps_ = 0;
    }
  }
  wasDown_ = frame.touch.down;
  if (banana_ > 0.0f) {
    banana_ -= frame.dt;
    // A big curved banana across the bottom, with a ruler under it.
    const float bx = cx, by = cy + R * 0.25f, br = R * 0.55f;
    const float bob = R * 0.03f * pulse;
    for (int i = 0; i <= 16; ++i) {
      const float a = 0.55f * kPi - 0.30f * kPi + 0.60f * kPi * i / 16.0f;
      const float w = R * (0.03f + 0.07f * std::sin(kPi * i / 16.0f));
      fastdraw::circle(canvas, bx + br * std::cos(a), by - bob + br * 0.55f * std::sin(a), w,
                              hsv(0.14f, 0.95f, 1.0f));
    }
    fastdraw::circle(canvas, bx + br * std::cos(0.25f * kPi), by - bob + br * 0.55f * std::sin(0.25f * kPi), R * 0.03f,
                            hsv(0.07f, 0.8f, 0.4f));
    const float ry = cy + R * 0.66f;
    canvas.fillRect(static_cast<int>(cx - R * 0.5f), static_cast<int>(ry), static_cast<int>(R), 4, TFT_WHITE);
    for (int i = 0; i <= 10; ++i) {
      const int x = static_cast<int>(cx - R * 0.5f + R * i / 10.0f);
      canvas.fillRect(x - 1, static_cast<int>(ry) - (i % 5 == 0 ? 10 : 5), 2, i % 5 == 0 ? 10 : 5, TFT_WHITE);
    }
    canvas.setFont(&fonts::FreeSansBold9pt7b);
    canvas.setTextColor(hsv(0.14f, 0.9f, 1.0f));
    canvas.drawString("banana for scale", static_cast<int>(cx), static_cast<int>(ry + R * 0.12f));
  }
}
