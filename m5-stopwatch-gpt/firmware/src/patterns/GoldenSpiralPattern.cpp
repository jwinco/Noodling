#include "patterns/GoldenSpiralPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"

namespace {

constexpr int kSeeds = 240;
constexpr float kGoldenAngle = 2.39996323f;  // radians: the turn between one seed and the next

// The flowers it becomes, every sixteen beats: the hue at the heart and at
// the rim, and how strong the colour is.
struct Flower {
  float heart, rim, saturation;
};
constexpr Flower kFlowers[] = {
    {0.06f, 0.14f, 0.95f},  // sunflower
    {0.78f, 0.86f, 0.60f},  // lavender
    {0.95f, 0.02f, 0.70f},  // wild rose
    {0.30f, 0.20f, 0.80f},  // moss and meadow
};
constexpr int kFlowerCount = sizeof(kFlowers) / sizeof(kFlowers[0]);

}  // namespace

void GoldenSpiralPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  spin_ = 0.0f;
  heart_ = kFlowers[0].heart;
  rim_ = kFlowers[0].rim;
  saturation_ = kFlowers[0].saturation;
}

void GoldenSpiralPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  spin_ += frame.dt * 0.08f;  // a steady turn: the beat sends light through the seeds

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = (cx < cy ? cx : cy) * 0.94f;
  const float spacing = radius * std::sqrt(3.14159f / kSeeds);
  // A new flower every 16 beats, its colours easing in over a second or two.
  const Flower& next = kFlowers[(beat_.count() / 16) % kFlowerCount];
  easing::towardHue(heart_, next.heart, frame.dt, 0.8f);
  easing::towardHue(rim_, next.rim, frame.dt, 0.8f);
  easing::toward(saturation_, next.saturation, frame.dt, 0.8f);
  const Flower f = {heart_, rim_, saturation_};
  const float wave = 1.f - beat_.pulse();  // where the beat's ripple has got to, middle to rim

  canvas.fillScreen(TFT_BLACK);
  for (int i = 0; i < kSeeds; ++i) {
    const float s = std::sqrt((i + 0.5f) / kSeeds);  // 0 heart, 1 rim
    const float r = radius * s * (enhanced ? .84f + .035f * std::sin(spin_ * .75f + i * .17f) : 1.f);
    const float a = spin_ + i * kGoldenAngle;
    const float near = s - wave;
    const float lit = std::exp(-near * near * 40.0f) * pulse;
    const float size = spacing * (0.32f + 0.14f * s) * (1.0f + 0.35f * lit + 0.08f * beat_.bass());
    const float hue = f.heart + (f.rim - f.heart) * s + 0.015f * (i % 3);
    const float light = 0.45f + 0.35f * s + 0.5f * lit;
    const float x = cx + r * std::cos(a), y = cy + r * std::sin(a);
    if (enhanced) {
      canvas.fillEllipse(x, y, size * .80f, size * 1.13f,
                         fx::hsv565(hue + .03f, f.saturation, .54f * light));
      canvas.fillEllipse(x - size * .22f, y - size * .34f, size * .46f, size * .57f,
                         fx::hsv565(hue + .07f, .54f, .42f + .46f * light));
      continue;
    }
    canvas.fillSmoothCircle(x, y, size,
                            fx::hsv565(hue, f.saturation * (1.0f - 0.6f * lit), light > 1.0f ? 1.0f : light));
  }
}
