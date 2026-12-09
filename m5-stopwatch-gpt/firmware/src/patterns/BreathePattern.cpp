#include "patterns/BreathePattern.h"

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "patterns/shapes.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

// Seconds breathing in, holding full, breathing out, holding empty.
struct Rhythm {
  const char* name;
  float in, full, out, empty;
};
constexpr Rhythm kRhythms[] = {
    {"Calm", 4.0f, 0.0f, 6.0f, 0.0f},
    {"Box", 4.0f, 4.0f, 4.0f, 4.0f},
    {"4-7-8", 4.0f, 7.0f, 8.0f, 0.0f},
};
constexpr int kRhythmCount = sizeof(kRhythms) / sizeof(kRhythms[0]);

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s, v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}

float smooth(float u) { return u * u * (3.0f - 2.0f * u); }

}  // namespace

void BreathePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  time_ = 0.0f;
  wasDown_ = true;
  glow_ = 0.0f;
}

void BreathePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  if (frame.touch.down && !wasDown_) {
    rhythm_ = (rhythm_ + 1) % kRhythmCount;
    time_ = 0.0f;
  }
  wasDown_ = frame.touch.down;

  const Rhythm& r = kRhythms[rhythm_];
  const float cycle = r.in + r.full + r.out + r.empty;
  time_ += frame.dt;
  const int breaths = static_cast<int>(time_ / cycle);
  const float t = std::fmod(time_, cycle);

  // Where in the breath: the words, the seconds left, and how open.
  const char* word;
  float left, open;
  if (t < r.in) {
    word = "Breathe in", left = r.in - t, open = smooth(t / r.in);
  } else if (t < r.in + r.full) {
    word = "Hold", left = r.in + r.full - t, open = 1.0f;
  } else if (t < r.in + r.full + r.out) {
    const float u = (t - r.in - r.full) / r.out;
    word = "Breathe out", left = r.in + r.full + r.out - t, open = 1.0f - smooth(u);
  } else {
    word = "Hold", left = cycle - t, open = 0.0f;
  }
  glow_ = open;

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float hue = 0.80f + 0.12f * glow_;  // violet closed, rose open
  canvas.fillScreen(TFT_BLACK);

  // A soft aura, then two rings of petals that open and turn slowly.
  const float size = R * (.28f + .32f * glow_);
  for (int k = 5; k >= 1; --k) {
    canvas.fillSmoothCircle(cx, cy, size * (1.0f + 0.12f * k), hsv(hue, 0.6f, (0.05f + 0.10f * glow_) * (6 - k) / 5.0f));
  }
  const float turn = time_ * 0.05f;
  shapes::fillLotus(canvas, cx, cy, 8, size, turn, hsv(hue, 0.55f, 0.45f + 0.25f * glow_));
  shapes::fillLotus(canvas, cx, cy, 8, size * 0.72f, turn + kPi / 8, hsv(hue + 0.04f, 0.45f, 0.65f + 0.25f * glow_));
  shapes::fillLotus(canvas, cx, cy, 8, size * .48f, -turn + kPi / 16,
                    hsv(hue + .06f, .40f, .66f + .17f * glow_));
  canvas.fillSmoothCircle(cx, cy, size * 0.22f, hsv(0.12f, 0.4f, 0.75f + 0.25f * glow_));

  char text[24];
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);
  canvas.setFont(&fonts::FreeSansBold18pt7b);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(word, static_cast<int>(cx), static_cast<int>(cy + R * 0.66f));
  canvas.setFont(&fonts::FreeSans12pt7b);
  canvas.setTextColor(hsv(hue, 0.3f, 0.85f));
  std::snprintf(text, sizeof(text), "%d", static_cast<int>(std::ceil(left)));
  canvas.drawString(text, static_cast<int>(cx), static_cast<int>(cy + R * 0.80f));
  std::snprintf(text, sizeof(text), "%s  -  breath %d", r.name, breaths + 1);
  canvas.setFont(&fonts::FreeSans9pt7b);
  canvas.drawString(text, static_cast<int>(cx), static_cast<int>(cy - R * 0.80f));
  if (time_ < 5.0f) canvas.drawString("tap to change rhythm", static_cast<int>(cx), static_cast<int>(cy - R * 0.70f));
}
