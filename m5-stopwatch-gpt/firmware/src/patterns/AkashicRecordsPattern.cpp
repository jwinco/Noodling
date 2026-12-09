#include "patterns/AkashicRecordsPattern.h"

#include <cmath>

#include "fx/color.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
// Each ring, outermost first: where it sits as a share of the radius, how
// many glyphs it holds, and which way and how fast it turns.
constexpr float kRingAt[] = {0.86f, 0.67f, 0.49f, 0.32f};
constexpr int kGlyphs[] = {15, 11, 8, 6};
constexpr float kRingTurn[] = {0.05f, -0.07f, 0.09f, -0.12f};
constexpr int kStrokes = 3;  // lines in each glyph

uint32_t hash(uint32_t v) {
  v ^= v >> 16;
  v *= 0x7feb352du;
  v ^= v >> 15;
  v *= 0x846ca68bu;
  v ^= v >> 16;
  return v;
}

// One glyph: a few strokes between the points of a 3 by 3 grid, the same
// for the same seed every time. (x, y) is its middle and `up` the direction
// its top faces.
void drawGlyph(M5Canvas& canvas, float x, float y, float size, float up, uint32_t seed, float thick,
               uint16_t colour) {
  const float ux = std::cos(up), uy = std::sin(up);    // toward the glyph's top
  const float rx = -uy, ry = ux;                       // toward its right
  canvas.drawWideLine(x + ux * size * 0.5f, y + uy * size * 0.5f, x - ux * size * 0.5f, y - uy * size * 0.5f, thick,
                      colour);
  for (int s = 0; s < kStrokes - 1; ++s) {
    const uint32_t h = hash(seed * 7u + static_cast<uint32_t>(s));
    int a = static_cast<int>(h % 9u);
    int b = static_cast<int>((h >> 8) % 9u);
    if (a == b) b = (b + 4) % 9;
    const float ax = (a % 3 - 1) * size * 0.5f, ay = (a / 3 - 1) * size * 0.5f;
    const float bx = (b % 3 - 1) * size * 0.5f, by = (b / 3 - 1) * size * 0.5f;
    canvas.drawWideLine(x + rx * ax - ux * ay, y + ry * ax - uy * ay, x + rx * bx - ux * by, y + ry * bx - uy * by,
                        thick, colour);
  }
}

}  // namespace

float AkashicRecordsPattern::random01() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return static_cast<float>(seed_ >> 8) * (1.0f / 16777216.0f);
}

void AkashicRecordsPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  for (int r = 0; r < kRings; ++r) {
    turn_[r] = 0.0f;
    lit_[r] = 0;
    glow_[r] = 0.0f;
  }
}

void AkashicRecordsPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float pace = 1.4f;  // the rings turn steadily; the beat lights the runes
  for (int r = 0; r < kRings; ++r) {
    turn_[r] += frame.dt * kRingTurn[r] * pace;
    glow_[r] *= std::exp(-frame.dt / 0.5f);
    if (beat_.beat()) {
      lit_[r] = static_cast<int>(random01() * kGlyphs[r]) % kGlyphs[r];
      glow_[r] = 1.0f;
    }
  }

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = cx < cy ? cx : cy;

  canvas.fillScreen(TFT_BLACK);

  // Faint rule lines between the rings.
  for (int r = 0; r < kRings; ++r) {
    canvas.drawCircle(static_cast<int>(cx), static_cast<int>(cy),
                      static_cast<int>(radius * (kRingAt[r] + .09f) * (enhanced ? .92f : 1.f)), fx::hsv565(0.12f, 0.6f, 0.25f));
  }

  for (int r = 0; r < kRings; ++r) {
    const float ring = radius * kRingAt[r] * (enhanced ? .92f : 1.f);
    const float size = ring * kTwoPi / kGlyphs[r] * 0.42f;
    for (int g = 0; g < kGlyphs[r]; ++g) {
      const float a = turn_[r] + kTwoPi * g / kGlyphs[r];
      const float x = cx + ring * std::cos(a);
      const float y = cy + ring * std::sin(a);
      const bool lit = g == lit_[r] && glow_[r] > 0.02f;
      const float glow = lit ? glow_[r] * (enhanced && frame.gentleEffects ? .34f : 1.f) : 0.f;
      if (lit) {
        // The record being read sends its light to the centre.
        canvas.drawWideLine(x, y, cx, cy, 1.0f + 2.0f * glow, fx::hsv565(0.12f, 0.5f, 0.6f * glow));
        canvas.fillSmoothCircle(x, y, size * 0.8f, fx::hsv565(0.12f, 0.7f, 0.35f * glow));
      }
      if (enhanced) {
        const float gleam = .23f + .15f * std::sin(a * 4.f + turn_[r]) + .33f * glow;
        drawGlyph(canvas, x, y, size, a, static_cast<uint32_t>(r * 101 + g), 4.2f,
                  fx::hsv565(.089f + .026f * r, .87f, gleam * .44f));
      }
      drawGlyph(canvas, x, y, size, a, static_cast<uint32_t>(r * 101 + g), 1.6f + 1.5f * glow,
                fx::hsv565(0.12f, 0.65f - 0.5f * glow, 0.55f + 0.2f * beat_.mid() + 0.45f * glow));
    }
  }

  // The star at the centre: two squares, one turned an eighth, round a light.
  const float star = radius * (0.13f + 0.03f * pulse);
  const float spin = -turn_[0] * 2.0f;
  for (int sq = 0; sq < 2; ++sq) {
    const float base = spin + sq * kTwoPi / 8.0f;
    for (int k = 0; k < 4; ++k) {
      const float a0 = base + kTwoPi * k / 4.0f;
      const float a1 = base + kTwoPi * (k + 1) / 4.0f;
      canvas.drawWideLine(cx + star * std::cos(a0), cy + star * std::sin(a0), cx + star * std::cos(a1),
                          cy + star * std::sin(a1), 1.8f, fx::hsv565(0.12f, 0.6f, 0.85f));
    }
  }
  canvas.fillSmoothCircle(cx, cy, star * (0.35f + 0.25f * pulse), fx::hsv565(0.14f, 0.3f, 1.0f));
}
