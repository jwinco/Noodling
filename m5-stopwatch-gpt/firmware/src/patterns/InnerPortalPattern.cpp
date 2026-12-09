#include "patterns/InnerPortalPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/shapes.h"

namespace {

constexpr int kFolds = 14;
constexpr int kSparkles = 36;

}  // namespace

void InnerPortalPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  travel_ = 0.0f;
  hue_ = 0.0f;
  turn_ = 0.0f;
  drift_ = 0.0f;
}

void InnerPortalPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;
  // Folds per second, flowing inward: gentle and steady, lifting a little
  // with the music (at most half as fast again on a beat). The beat shows in
  // the light of the folds and the heart instead.
  travel_ += frame.dt * 0.5f * (enhanced ? 1.f : 1.f + .3f * beat_.energy() + .5f * pulse);
  travel_ -= std::floor(travel_);
  if (beat_.beat()) hue_ += 0.01f;
  hue_ += frame.dt * 0.01f;
  hue_ -= std::floor(hue_);
  turn_ += frame.dt * 0.06f;  // steady
  drift_ += frame.dt * 0.10f * (1.0f + 0.3f * beat_.energy());
  drift_ -= std::floor(drift_);
  // The colours drift between rose, magenta and violet and back, kept clear
  // of reds, which turn brown when dim.
  const float base = 0.83f + 0.12f * (0.5f + 0.5f * std::sin(hue_ * 6.2832f));

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = cx < cy ? cx : cy;

  canvas.fillScreen(enhanced ? TFT_BLACK : fx::hsv565(base, .9f, .08f));

  // Behind the folds, a soft glow and two rings of lotus petals turning
  // slowly against each other, so the sides are never empty.
  if (!enhanced) canvas.fillSmoothCircle(cx, cy, radius, fx::hsv565(base - 0.04f, 0.85f, 0.14f + 0.04f * pulse));
  shapes::fillLotus(canvas, cx, cy, 16, radius * (enhanced ? .83f : 1.02f), turn_, fx::hsv565(base - 0.06f, 0.7f, 0.30f + 0.10f * pulse));
  shapes::fillLotus(canvas, cx, cy, 16, radius * 0.88f, -turn_ * 0.7f + shapes::kPi / 16.0f,
                    fx::hsv565(base - 0.02f, 0.8f, 0.20f + 0.08f * pulse));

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
    const float hue = base + 0.03f * std::sin(s * 7.0f + t * 0.5f);
    shapes::fillAlmond(canvas, cx, cy, halfHeight, halfWidth,
                       fx::hsv565(hue, ridge ? 0.65f : 0.9f, light > 1.0f ? 1.0f : light), 1.1f);
  }

  // Sparkles drift in from the rim along golden-angle spokes, brightening as
  // they near the heart and on each beat.
  for (int k = 0; k < kSparkles; ++k) {
    float r = static_cast<float>(k) * 0.618034f + drift_;
    r = 1.0f - (r - std::floor(r));  // 1 at the rim, 0 at the heart
    const float a = static_cast<float>(k) * 2.399963f;
    const float d = radius * 0.95f * r;
    const float light = (0.45f + 0.55f * (1.0f - r)) * (0.7f + 0.3f * pulse);
    canvas.fillSmoothCircle(cx + d * std::cos(a), cy + d * std::sin(a), 1.2f + 1.6f * (1.0f - r),
                            fx::hsv565(0.08f, 0.35f, light));
  }

  // The glowing heart.
  const float glow = radius * (0.16f + 0.10f * pulse);
  shapes::fillAlmond(canvas, cx, cy, glow, glow * 0.35f, fx::hsv565(base + 0.05f, 0.4f, 1.0f), 1.2f);
  shapes::fillAlmond(canvas, cx, cy, glow * 0.7f, glow * 0.08f + 1.0f, TFT_WHITE, 1.3f);
}
