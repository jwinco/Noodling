#include "patterns/OrchidPattern.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/shapes.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

// The orchid's colours, changing every sixteen beats: the hue of the outer
// petals, of the lip and of its heart, and how strong the outer colour is.
struct Bloom {
  float outer, lip, heart, saturation;
};
constexpr Bloom kBlooms[] = {
    {0.92f, 0.93f, 0.97f, 0.35f},  // pink moth orchid
    {0.78f, 0.82f, 0.88f, 0.55f},  // violet
    {0.04f, 0.97f, 0.95f, 0.40f},  // peach with a crimson heart
    {0.90f, 0.88f, 0.92f, 0.12f},  // white with a magenta heart
};
constexpr int kBloomCount = sizeof(kBlooms) / sizeof(kBlooms[0]);

float deg(float d) { return d * kPi / 180.0f; }

}  // namespace

float OrchidPattern::random01() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return static_cast<float>(seed_ >> 8) * (1.0f / 16777216.0f);
}

void OrchidPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  outer_ = kBlooms[0].outer;
  lip_ = kBlooms[0].lip;
  heart_ = kBlooms[0].heart;
  saturation_ = kBlooms[0].saturation;
}

void OrchidPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;
  // A new bloom every 16 beats, its colours easing in over a second or two.
  const Bloom& next = kBlooms[(beat_.count() / 16) % kBloomCount];
  easing::towardHue(outer_, next.outer, frame.dt, 0.8f);
  easing::towardHue(lip_, next.lip, frame.dt, 0.8f);
  easing::towardHue(heart_, next.heart, frame.dt, 0.8f);
  easing::toward(saturation_, next.saturation, frame.dt, 0.8f);
  const Bloom b = {outer_, lip_, heart_, saturation_};

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float r = (cx < cy ? cx : cy) * (1.0f + 0.03f * pulse);
  const float breath = 1.0f + 0.04f * std::sin(t * 0.9f) + 0.06f * beat_.energy();
  const float lipY = cy + r * 0.08f;

  canvas.fillScreen(TFT_BLACK);

  // The three sepals behind: one up, two down and out.
  const uint16_t sepal = fx::hsv565(b.outer, b.saturation * 0.8f, 0.75f);
  shapes::fillPetal(canvas, cx, cy, deg(-90), r * 0.88f, r * 0.30f, sepal, 1.1f, 0.6f);
  shapes::fillPetal(canvas, cx, cy, deg(90 - 40), r * 0.86f, r * 0.26f, sepal, 1.1f, 0.6f);
  shapes::fillPetal(canvas, cx, cy, deg(90 + 40), r * 0.86f, r * 0.26f, sepal, 1.1f, 0.6f);

  // The two broad petals either side, each with a few darker veins.
  for (int side = -1; side <= 1; side += 2) {
    const float a = (side < 0 ? deg(-163) : deg(-17)) + (enhanced ? .07f * std::sin(t * 1.18f + side) : 0.f);
    const float len = r * .80f * breath;
#ifndef TOTEM_VISUALIZERS_ONLY
    if (enhanced) {
      const float radial = len * .46f;
      gpt::art::draw(canvas, gpt::art::orchidPetal,
                     {cx + radial * std::cos(a), cy + radial * std::sin(a)},
                     {r * .57f, len}, a + kPi * .5f, fx::hsv565(b.outer, b.saturation, .78f), .11f + .10f * pulse);
      continue;
    }
#endif
    shapes::fillPetal(canvas, cx, cy, a, len, r * 0.56f, fx::hsv565(b.outer, b.saturation, 0.55f), 1.3f, 0.5f);
    shapes::fillPetal(canvas, cx, cy, a, len * 0.97f, r * 0.52f, fx::hsv565(b.outer, b.saturation, 0.92f), 1.3f,
                      0.5f);
    for (int v = -2; v <= 2; ++v) {
      const float va = a + v * 0.12f;
      canvas.drawWideLine(cx, cy, cx + std::cos(va) * len * 0.75f, cy + std::sin(va) * len * 0.75f, 0.8f,
                          fx::hsv565(b.lip, b.saturation + 0.3f, 0.7f));
    }
  }

  // The lip: two lobes curving down round the heart, each a few layers fanned
  // slightly apart so their edges look frilled.
  const float open = 1.0f + 0.25f * pulse;  // how far the lip opens
  const uint16_t lipDark = fx::hsv565(b.lip, 0.85f, 0.45f);
  const uint16_t lipFrill = fx::hsv565(b.lip, 0.6f, 0.95f);
  const uint16_t lipColour = fx::hsv565(b.lip, 0.8f, 0.85f);
  for (int side = -1; side <= 1; side += 2) {
    const float a = deg(90 + side * 24 * open) + (enhanced ? .05f * std::sin(t * 1.53f + side) : 0.f);
#ifndef TOTEM_VISUALIZERS_ONLY
    if (enhanced) {
      gpt::art::draw(canvas, gpt::art::orchidPetal,
                     {cx + r * .25f * std::cos(a), lipY + r * .25f * std::sin(a)},
                     {r * .44f, r * .62f}, a + kPi * .5f, lipColour, .24f + .12f * pulse);
      continue;
    }
#endif
    shapes::fillPetal(canvas, cx, lipY, a, r * 0.60f, r * 0.48f, lipDark, 1.2f, 0.4f);
    for (int f = -1; f <= 1; f += 2) {
      shapes::fillPetal(canvas, cx, lipY, a + f * 0.13f, r * 0.57f, r * 0.40f, lipFrill, 1.2f, 0.4f);
    }
    shapes::fillPetal(canvas, cx, lipY, a, r * 0.55f, r * 0.42f, lipColour, 1.2f, 0.4f);
  }

  // The heart: outer folds, two soft inner folds, the glowing cleft, and the
  // little hood above it.
  const float fold = r * 0.13f * (1.0f + 0.35f * pulse) * breath;
  shapes::fillAlmond(canvas, cx, lipY, r * 0.32f, fold, fx::hsv565(b.heart, 0.85f, 0.55f));
  shapes::fillAlmond(canvas, cx, lipY, r * 0.30f, fold * 0.85f, fx::hsv565(b.heart, 0.75f, 0.85f));
  for (int side = -1; side <= 1; side += 2) {
    shapes::fillAlmond(canvas, cx + side * fold * 0.3f, lipY + r * 0.01f, r * 0.24f, fold * 0.32f,
                       fx::hsv565(b.heart - 0.03f, 0.5f, 1.0f));
  }
  shapes::fillAlmond(canvas, cx, lipY + r * 0.015f, r * 0.20f, fold * 0.16f * (1.0f + pulse),
                     fx::hsv565(b.heart, 1.0f, 0.35f + 0.25f * pulse), 1.3f);
  shapes::fillAlmond(canvas, cx, lipY + r * 0.015f, r * 0.12f, 1.0f + 1.5f * pulse,
                     fx::hsv565(b.heart + 0.05f, 0.3f, 0.8f + 0.2f * pulse), 1.3f);
  shapes::fillPetal(canvas, cx, lipY - r * 0.24f, deg(-90), r * 0.12f, r * 0.13f,
                    fx::hsv565(b.outer, b.saturation * 0.6f, 0.95f), 1.0f, 0.5f);

  // Dew and pollen catch the light with the high notes.
  const int dew = static_cast<int>(beat_.high() * 8.0f);
  for (int i = 0; i < dew; ++i) {
    const float a = random01() * kTwoPi;
    const float d = r * (0.2f + 0.6f * random01());
    canvas.fillSmoothCircle(cx + d * std::cos(a), cy + d * std::sin(a), 1.6f, fx::hsv565(0.13f, 0.2f, 1.0f));
  }
}
