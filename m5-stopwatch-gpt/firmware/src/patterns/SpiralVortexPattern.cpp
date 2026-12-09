#include "patterns/SpiralVortexPattern.h"

#include <cmath>

#include "fx/color.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr int kArms = 6;
constexpr int kBeads = 24;     // along each arm
constexpr float kTwist = 4.2f; // radians an arm turns from the middle to the edge

}  // namespace

void SpiralVortexPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  spin_ = 0.0f;
  direction_ = 1.0f;
  hue_ = 0.0f;
}

void SpiralVortexPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  if (beat_.beat()) hue_ += 0.01f;  // a small nudge each beat (guide 2)
  // A steady spin that eases round to the other way every 16 beats, rather
  // than kicking with each beat: the beat sends light out along the arms.
  const float wanted = (beat_.count() / 16) % 2 == 0 ? 1.0f : -1.0f;
  direction_ += (wanted - direction_) * (1.0f - std::exp(-frame.dt / 1.5f));
  spin_ += (enhanced ? .71f : direction_) * frame.dt;
  if (spin_ > kTwoPi) spin_ -= kTwoPi;
  if (spin_ < 0.0f) spin_ += kTwoPi;
  hue_ += frame.dt * 0.04f;

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = (cx < cy ? cx : cy) * 0.94f;
  // The wave of light starts in the middle on a beat and runs to the edge.
  const float wave = 1.f - beat_.pulse();

  canvas.fillScreen(TFT_BLACK);
  for (int arm = 0; arm < kArms; ++arm) {
    float lastX = cx, lastY = cy;
    for (int b = 0; b < kBeads; ++b) {
      const float s = (b + 1.0f) / kBeads;  // 0 middle, 1 edge
      const float r = radius * (enhanced ? .91f : 1.f) * std::pow(s, 1.3f);
      const float curl = enhanced ? .75f + .22f * direction_ : direction_;
      const float a = spin_ + kTwoPi * arm / kArms + curl * s * kTwist;
      const float near = s - wave;
      const float lit = std::exp(-near * near * 60.0f) * pulse;
      const float size = (1.5f + 13.0f * s) * (1.0f + 0.6f * lit);
      const float hue = hue_ + s * 0.55f + arm * 0.02f;
      const float x = cx + r * std::cos(a), y = cy + r * std::sin(a);
      if (enhanced) {
        const float metal = .4f + .6f * std::cos(a * 2.f + spin_ - s * 6.f);
        const float shine = .33f + .37f * metal + .21f * lit;
        const float ribbonHue = .62f + .13f * std::sin(hue_ * .3f + s * 2.7f) + arm * .025f;
        canvas.drawWideLine(lastX, lastY, x, y, size * 1.1f, fx::hsv565(ribbonHue, .90f, shine * .42f));
        canvas.drawWideLine(lastX, lastY, x, y, size * .26f, fx::hsv565(ribbonHue - .055f, .48f, shine));
        lastX = x;
        lastY = y;
        continue;
      }
      canvas.fillSmoothCircle(x, y, size,
                              fx::hsv565(hue, 1.0f - 0.8f * lit, 0.45f + 0.35f * beat_.energy() + lit));
    }
  }
  canvas.fillSmoothCircle(cx, cy, 6.0f + 12.0f * pulse, fx::hsv565(hue_ + 0.5f, 0.3f, 1.0f));
}
