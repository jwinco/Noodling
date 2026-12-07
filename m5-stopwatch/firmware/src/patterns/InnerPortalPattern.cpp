#include "patterns/InnerPortalPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/shapes.h"

namespace {

constexpr int kFolds = 14;

}  // namespace

void InnerPortalPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  travel_ = 0.0f;
  hue_ = 0.0f;
}

void InnerPortalPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  const float t = frame.timeMs * 0.001f;
  // Folds per second, flowing inward: gentle and steady, lifting a little
  // with the music (at most half as fast again on a beat). The beat shows in
  // the light of the folds and the heart instead.
  travel_ += frame.dt * 0.5f * (1.0f + 0.3f * beat_.energy() + 0.5f * pulse);
  travel_ -= std::floor(travel_);
  if (beat_.beat()) hue_ += 0.01f;
  hue_ += frame.dt * 0.01f;
  hue_ -= std::floor(hue_);
  // The colours drift between crimson, rose and violet and back.
  const float base = 0.86f + 0.14f * (0.5f + 0.5f * std::sin(hue_ * 6.2832f));

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = cx < cy ? cx : cy;

  canvas.fillScreen(fx::hsv565(base, 0.9f, 0.12f));

  // The nearest, largest folds first, so the further ones lie within them.
  // Each fold shrinks toward the middle as the flow carries it in.
  for (int i = kFolds - 1; i >= 0; --i) {
    const float s = (static_cast<float>(i) + 1.0f - travel_) / kFolds;  // 1 near, 0 far
    const float size = s * s;
    const float halfHeight = radius * 1.5f * size;
    if (halfHeight < 2.0f) continue;
    const float sway = 0.05f * std::sin(t * 0.8f + s * 5.0f);
    const float halfWidth = radius * 0.62f * size * (1.0f + sway + 0.12f * pulse);
    const bool ridge = (i % 2) == 0;
    const float light = (ridge ? 0.85f : 0.45f) * (0.5f + 0.5f * (1.0f - s)) + 0.25f * pulse;
    const float hue = base + 0.05f * std::sin(s * 7.0f + t * 0.5f);
    shapes::fillAlmond(canvas, cx, cy, halfHeight, halfWidth,
                       fx::hsv565(hue, ridge ? 0.65f : 0.9f, light > 1.0f ? 1.0f : light), 1.1f);
  }

  // The glowing heart.
  const float glow = radius * (0.16f + 0.10f * pulse);
  shapes::fillAlmond(canvas, cx, cy, glow, glow * 0.35f, fx::hsv565(base + 0.05f, 0.4f, 1.0f), 1.2f);
  shapes::fillAlmond(canvas, cx, cy, glow * 0.7f, glow * 0.08f + 1.0f, TFT_WHITE, 1.3f);
}
