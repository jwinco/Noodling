#include "patterns/RoseBloomPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kTwoPi;

constexpr int kLayers = 5;          // rings of petals, outermost first
constexpr int kPetals = 5;          // in each ring
constexpr float kGoldenTurn = 2.39996f;  // each ring is turned this far from the last
constexpr float kGrowSeconds = 24.0f;    // bud to full bloom with no music
constexpr float kFullSeconds = 7.0f;     // resting in full bloom
constexpr float kReleaseSeconds = 3.5f;  // the petals drifting away
constexpr float kBeatNudge = 0.012f;     // how much further each beat opens it

// The colour of a rose: its outer petals and its heart, as hues, and how
// strong the colour is.
struct Palette {
  float outer, inner, saturation;
};
constexpr Palette kPalettes[] = {
    {0.97f, 0.93f, 0.95f},  // crimson
    {0.92f, 0.95f, 0.75f},  // blush pink
    {0.02f, 0.07f, 0.85f},  // coral
    {0.82f, 0.88f, 0.70f},  // violet
    {0.11f, 0.13f, 0.35f},  // ivory and gold
};
constexpr int kPaletteCount = sizeof(kPalettes) / sizeof(kPalettes[0]);

float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }
float smooth(float v) { return v * v * (3.0f - 2.0f * v); }

}  // namespace

float RoseBloomPattern::random01() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return static_cast<float>(seed_ >> 8) * (1.0f / 16777216.0f);
}

void RoseBloomPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  stage_ = Stage::Growing;
  open_ = 0.0f;
  stageTime_ = 0.0f;
  fade_ = 1.0f;
  spin_ = 0.0f;
}

void RoseBloomPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  stageTime_ += dt;
  spin_ += dt * 0.04f;  // a steady turn

  switch (stage_) {
    case Stage::Growing:
      open_ += dt * (0.6f + 0.8f * beat_.energy()) / kGrowSeconds;
      if (beat_.beat()) open_ += kBeatNudge;
      if (open_ >= 1.0f) {
        open_ = 1.0f;
        stage_ = Stage::Full;
        stageTime_ = 0.0f;
      }
      break;
    case Stage::Full:
      if (stageTime_ > kFullSeconds) {
        stage_ = Stage::Releasing;
        stageTime_ = 0.0f;
      }
      break;
    case Stage::Releasing:
      fade_ = 1.0f - stageTime_ / kReleaseSeconds;
      if (fade_ <= 0.0f) {
        fade_ = 1.0f;
        open_ = 0.0f;
        palette_ = (palette_ + 1) % kPaletteCount;
        stage_ = Stage::Growing;
        stageTime_ = 0.0f;
      }
      break;
  }

  const Palette& p = kPalettes[palette_];
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = (cx < cy ? cx : cy) * 0.97f;
  // Drifting away, the petals spread outward as they fade.
  const float spread = 1.0f + 0.35f * (1.0f - fade_);

  canvas.fillScreen(TFT_BLACK);

  // The green sepals that cup the bud, folding back as it opens.
  const float sepal = radius * (0.30f + 0.45f * open_) * spread;
  for (int i = 0; i < kPetals; ++i) {
    const float a = -spin_ * 0.5f + kTwoPi * (i + 0.5f) / kPetals;
    shapes::fillPetal(canvas, cx, cy, a, sepal, sepal * 0.32f, fx::hsv565(0.30f, 0.75f, 0.32f * fade_));
  }

  for (int k = 0; k < kLayers; ++k) {
    // The outer rings open first and the heart last.
    const float delay = 0.55f * k / (kLayers - 1);
    const float o = smooth(clamp01((open_ - delay) / 0.45f));
    const float closedLength = radius * (0.20f - 0.025f * k);
    const float openLength = radius * (0.95f - 0.13f * k);
    const float length = (closedLength + (openLength - closedLength) * o) * (1.0f + 0.05f * pulse) * spread;
    const float wrap = kTwoPi / kPetals * (1.5f - 0.45f * o);  // a closed petal wraps the one inside
    const float width = length * wrap * 0.62f;
    const float depth = static_cast<float>(k) / (kLayers - 1);  // 0 outer, 1 heart
    const float hue = p.outer + (p.inner - p.outer) * depth;
    const float light = (0.55f + 0.25f * depth + 0.2f * pulse) * fade_;

    for (int i = 0; i < kPetals; ++i) {
      const float a = spin_ + k * kGoldenTurn + kTwoPi * i / kPetals;
      // A shadowed edge, the petal, and the light catching its middle.
      shapes::fillPetal(canvas, cx, cy, a, length * 1.03f, width * 1.06f, fx::hsv565(hue, p.saturation, light * 0.4f),
                        1.4f, 0.5f);
      shapes::fillPetal(canvas, cx, cy, a, length, width, fx::hsv565(hue, p.saturation, light), 1.4f, 0.5f);
      shapes::fillPetal(canvas, cx, cy, a, length * 0.7f, width * 0.45f,
                        fx::hsv565(hue + 0.02f, p.saturation * 0.7f, clamp01(light * 1.25f)), 1.4f, 0.5f);
    }
  }

  // The glowing heart, and pollen thrown up by the high notes.
  const float heart = radius * (0.03f + 0.05f * open_) * (1.0f + 0.6f * pulse);
  fastdraw::circle(canvas, cx, cy, heart, fx::hsv565(0.12f, 0.6f, fade_));
  const int pollen = static_cast<int>(beat_.high() * 10.0f * open_);
  for (int i = 0; i < pollen; ++i) {
    const float a = random01() * kTwoPi;
    const float d = radius * 0.35f * open_ * std::sqrt(random01());
    fastdraw::circle(canvas, cx + d * std::cos(a), cy + d * std::sin(a), 1.5f, fx::hsv565(0.13f, 0.5f, fade_));
  }
}
