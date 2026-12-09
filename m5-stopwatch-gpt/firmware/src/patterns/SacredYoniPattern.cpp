#include "patterns/SacredYoniPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/shapes.h"

namespace {

using shapes::kTwoPi;

constexpr int kFolds = 6;  // nested within the vesica, outermost first
constexpr int kRays = 16;

}  // namespace

void SacredYoniPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  turn_ = 0.0f;
}

void SacredYoniPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;
  turn_ += frame.dt * 0.1f;  // the lotus turns steadily

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = cx < cy ? cx : cy;
  // Two circles of radius `r`, each through the other's centre. Where they
  // overlap is the vesica: as tall as r * sqrt(3) and r wide.
  const float r = radius * 0.52f;
  const float halfHeight = r * 0.866f;
  const float halfWidth = r * 0.5f;

  canvas.fillScreen(TFT_BLACK);

  // The lotus it rests in.
  shapes::fillLotus(canvas, cx, cy, 16, radius * (enhanced ? .83f : .97f), turn_, fx::hsv565(0.93f, 0.75f, 0.28f + 0.1f * pulse));
  shapes::fillLotus(canvas, cx, cy, 8, radius * 0.80f, -turn_ + kTwoPi / 16, fx::hsv565(0.95f, 0.7f, 0.42f));

  // Golden rays stream out on each beat.
  if (enhanced) {
    shapes::fillLotus(canvas, cx, cy, 12, radius * .69f, -turn_ * .57f,
                      fx::hsv565(.84f, .79f, .18f + .11f * pulse));
  }
  if (pulse > .05f) {
    for (int i = 0; i < kRays; ++i) {
      const float a = kTwoPi * i / kRays + turn_ * 0.5f;
      const float inner = r * 0.6f;
      const float outer = r * (0.9f + 0.9f * pulse);
      canvas.drawWideLine(cx + inner * std::cos(a), cy + inner * std::sin(a), cx + outer * std::cos(a),
                          cy + outer * std::sin(a), 1.0f + 2.0f * pulse, fx::hsv565(0.12f, 0.6f, pulse));
    }
  }

  // The two circles, in gold.
  const uint16_t gold = fx::hsv565(0.12f, 0.7f, 0.75f + 0.25f * pulse);
  for (int side = -1; side <= 1; side += 2) {
    for (int k = 0; k < 3; ++k) {
      canvas.drawCircle(static_cast<int>(cx + side * r * 0.5f), static_cast<int>(cy), static_cast<int>(r) - k, gold);
    }
  }

  // The folds within, deep crimson outside to glowing pink within. A wave
  // runs in from the edge on each beat, opening each fold as it passes.
  const float wave = 1.f - beat_.pulse();  // 0 at the edge, 1 at the heart
  for (int k = 0; k < kFolds; ++k) {
    const float depth = static_cast<float>(k) / (kFolds - 1);
    const float near = depth - wave;
    const float open = 1.0f + 0.25f * std::exp(-near * near * 12.0f) * pulse + 0.04f * std::sin(t * 1.2f + k);
    const float scale = 1.0f - 0.15f * k;
    const float hue = 0.97f - 0.05f * depth;
    shapes::fillAlmond(canvas, cx, cy, halfHeight * scale, halfWidth * scale * (1.0f - 0.2f * depth) * open,
                       fx::hsv565(hue, 0.9f - 0.55f * depth, 0.45f + 0.5f * depth), 1.0f + 0.4f * depth);
  }
  // The glowing cleft at the heart, and the bindu.
  shapes::fillAlmond(canvas, cx, cy, halfHeight * 0.3f, 1.5f + 2.5f * pulse, fx::hsv565(0.95f, 0.2f, 1.0f), 1.3f);
  canvas.fillSmoothCircle(cx, cy - halfHeight * 0.36f, 3.0f + 3.0f * pulse, fx::hsv565(0.12f, 0.4f, 1.0f));
}
