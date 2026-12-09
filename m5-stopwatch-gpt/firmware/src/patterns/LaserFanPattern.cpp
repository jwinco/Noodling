#include "patterns/LaserFanPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr float kPi = 3.14159265359f;
constexpr int kBeams = 7;

// Draws one beam from (x, y) in direction `angle`: a soft glow under a hot core.
void beam(M5Canvas& canvas, float x, float y, float angle, float length, float hue, float flash, bool enhanced) {
  const float x1 = x + length * std::cos(angle);
  const float y1 = y + length * std::sin(angle);
  if (enhanced) {
    const float width = 5.f + 6.f * flash;
    const float dx = -std::sin(angle) * width, dy = std::cos(angle) * width;
    for (int layer = 5; layer >= 1; --layer) {
      const float u = layer / 5.f;
      canvas.fillTriangle(x, y, x1 - dx * u, y1 - dy * u, x1 + dx * u, y1 + dy * u,
                          fx::hsv565(hue, .95f, (.11f + .19f * flash) * (1.2f - u)));
    }
  }
  canvas.drawWideLine(x, y, x1, y1, 3.0f + 4.0f * flash, fx::hsv565(hue, 1.0f, 0.35f + 0.3f * flash));
  canvas.drawWideLine(x, y, x1, y1, 1.0f + 1.2f * flash, fx::hsv565(hue, 0.7f - 0.7f * flash, 1.0f));
}

// A fan of beams from (x, y), centred on `aim` and `spread` wide.
void fan(M5Canvas& canvas, float x, float y, float aim, float spread, float length, float hue, float flash, bool enhanced) {
  for (int i = 0; i < kBeams; ++i) {
    const float f = static_cast<float>(i) / (kBeams - 1) - 0.5f;
    beam(canvas, x, y, aim + f * spread, length, hue + i * .05f, flash, enhanced);
  }
}

}  // namespace

void LaserFanPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  sweep_ = 0.0f;
  hue_ = 0.0f;
  shift_ = 0.0f;
  shiftTarget_ = 0.0f;
}

void LaserFanPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  // Colour: a small nudge each beat and a new palette every 16 beats, eased
  // in, rather than a jump round the colour wheel on every beat.
  if (beat_.beat()) {
    hue_ += 0.01f;
    if (beat_.count() % 16 == 0) shiftTarget_ += 0.3f;
  }
  easing::toward(shift_, shiftTarget_, frame.dt, 0.6f);
  sweep_ += frame.dt * 0.9f;  // a steady sweep: the beat flashes the beams instead
  if (sweep_ > kTwoPi) sweep_ -= kTwoPi;
  hue_ += frame.dt * 0.02f;

  const float hue = hue_ + shift_;
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = cx < cy ? cx : cy;
  const float length = radius * 2.2f;
  const float spread = 0.7f + 0.6f * beat_.mid() + 0.3f * std::sin(sweep_ * 0.5f);
  const float swing = 0.45f * std::sin(sweep_);

  // The haze behind the beams throbs with the beat.
  canvas.fillScreen(enhanced ? TFT_BLACK : fx::hsv565(hue + .5f, 1.f, .12f * pulse * pulse * pulse));

  const float edge = enhanced ? .87f : .98f;
  const float bottom = cy + radius * edge;
  const float top = cy - radius * edge;
  // A new rig every 8 beats, a two-bar phrase.
  switch ((beat_.count() / 8) % 4) {
    case 0:  // from below
      fan(canvas, cx, bottom, -kPi * 0.5f + swing, spread, length, hue, pulse, enhanced);
      break;
    case 1:  // from above
      fan(canvas, cx, top, kPi * 0.5f - swing, spread, length, hue, pulse, enhanced);
      break;
    case 2:  // from both sides at once, crossing
      fan(canvas, cx - radius * 0.7f, bottom - radius * 0.3f, -kPi * 0.35f + swing, spread * 0.8f, length, hue,
          pulse, enhanced);
      fan(canvas, cx + radius * 0.7f, bottom - radius * 0.3f, -kPi * 0.65f - swing, spread * 0.8f, length,
          hue + .5f, pulse, enhanced);
      break;
    default: {  // a star spinning from the middle
      const int rays = 12;
      for (int i = 0; i < rays; ++i) {
        beam(canvas, cx, cy, sweep_ + kTwoPi * i / rays, length, hue + (i % 2) * .5f, pulse, enhanced);
      }
      canvas.fillSmoothCircle(cx, cy, 5.0f + 10.0f * pulse, TFT_WHITE);
      break;
    }
  }
}
