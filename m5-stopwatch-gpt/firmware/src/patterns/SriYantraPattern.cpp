#include "patterns/SriYantraPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/shapes.h"

namespace {

using shapes::kTwoPi;

// The nine triangles, in units of the yantra's radius with y down the
// screen: the apex's height, the base's height and half the base's width.
// An approximation of the traditional figure, close enough to read as it.
struct Triangle {
  float apex, base, halfWidth;
  bool shakti;  // points down
};
constexpr Triangle kTriangles[] = {
    {0.95f, -0.58f, 0.80f, true},  {-0.95f, 0.58f, 0.80f, false}, {0.74f, -0.42f, 0.66f, true},
    {-0.70f, 0.36f, 0.60f, false}, {0.54f, -0.26f, 0.49f, true},  {-0.48f, 0.21f, 0.42f, false},
    {0.37f, -0.12f, 0.32f, true},  {-0.30f, 0.09f, 0.25f, false}, {0.22f, -0.05f, 0.15f, true},
};
constexpr int kTriangleCount = sizeof(kTriangles) / sizeof(kTriangles[0]);

}  // namespace

void SriYantraPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  turn_ = 0.0f;
}

void SriYantraPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  turn_ += frame.dt * 0.08f;  // the lotus turns steadily

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = cx < cy ? cx : cy;
  const float yr = radius * 0.56f;  // the yantra's own radius
  const int lit = static_cast<int>(beat_.count() % kTriangleCount);

  canvas.fillScreen(TFT_BLACK);

  // The lotus rings: sixteen petals outside, eight within.
  shapes::fillLotus(canvas, cx, cy, 16, radius * 0.97f, turn_, fx::hsv565(0.97f, 0.85f, 0.45f));
  shapes::fillLotus(canvas, cx, cy, 16, radius * 0.93f, turn_, fx::hsv565(0.99f, 0.8f, 0.22f));
  shapes::fillLotus(canvas, cx, cy, 8, radius * 0.78f, -turn_, fx::hsv565(0.93f, 0.8f, 0.55f));
  shapes::fillLotus(canvas, cx, cy, 8, radius * 0.73f, -turn_, fx::hsv565(0.96f, 0.85f, 0.25f));
  canvas.fillSmoothCircle(cx, cy, yr * 1.06f, fx::hsv565(0.12f, 0.8f, 0.7f));
  canvas.fillSmoothCircle(cx, cy, yr * 1.03f, fx::hsv565(0.98f, 0.95f, 0.22f));

  // The innermost Shakti triangle glows, holding the bindu.
  const Triangle& heart = kTriangles[kTriangleCount - 1];
  canvas.fillTriangle(static_cast<int>(cx), static_cast<int>(cy + heart.apex * yr),
                      static_cast<int>(cx - heart.halfWidth * yr), static_cast<int>(cy + heart.base * yr),
                      static_cast<int>(cx + heart.halfWidth * yr), static_cast<int>(cy + heart.base * yr),
                      fx::hsv565(0.97f, 0.8f, 0.6f + 0.4f * pulse));

  for (int i = 0; i < kTriangleCount; ++i) {
    const Triangle& tri = kTriangles[i];
    const bool on = i == lit;
    const float glow = on ? 0.4f + 0.6f * pulse : 0.0f;
    const float ax = cx, ay = cy + tri.apex * yr;
    const float lx = cx - tri.halfWidth * yr, rx = cx + tri.halfWidth * yr, by = cy + tri.base * yr;
    const uint16_t colour = tri.shakti ? fx::hsv565(0.96f, 0.6f - 0.5f * glow, 0.75f + 0.25f * glow)
                                       : fx::hsv565(0.12f, 0.7f - 0.5f * glow, 0.75f + 0.25f * glow);
    const float thick = 1.6f + 2.5f * glow;
    if (enhanced) {
      const auto halo = fx::hsv565(.10f + .015f * i, .88f, .17f + .11f * glow);
      canvas.drawWideLine(ax, ay, lx, by, thick + 3.0f, halo);
      canvas.drawWideLine(lx, by, rx, by, thick + 3.0f, halo);
      canvas.drawWideLine(rx, by, ax, ay, thick + 3.0f, halo);
    }
    canvas.drawWideLine(ax, ay, lx, by, thick, colour);
    canvas.drawWideLine(lx, by, rx, by, thick, colour);
    canvas.drawWideLine(rx, by, ax, ay, thick, colour);
  }

  canvas.fillSmoothCircle(cx, cy + 0.06f * yr, 3.0f + 4.0f * pulse, fx::hsv565(0.12f, 0.3f, 1.0f));
}
