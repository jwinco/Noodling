#include "patterns/TripleMoonPattern.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"

namespace {

constexpr float kRippleLife = 1.6f;  // seconds a ripple of moonlight lasts
// Tints of the moonlight, changing every eight beats: hue and saturation.
constexpr float kTints[][2] = {{0.62f, 0.10f}, {0.75f, 0.30f}, {0.92f, 0.25f}, {0.55f, 0.30f}};
constexpr int kTintCount = sizeof(kTints) / sizeof(kTints[0]);

}  // namespace

void TripleMoonPattern::begin(int width, int height) {
  beat_.reset();
  tintHue_ = kTints[0][0];
  tintSaturation_ = kTints[0][1];
  const float cx = width * 0.5f;
  const float cy = height * 0.5f;
  const float radius = cx < cy ? cx : cy;
  uint32_t seed = 12345;
  auto random01 = [&seed]() {
    seed = seed * 1664525u + 1013904223u;
    return static_cast<float>(seed >> 8) * (1.0f / 16777216.0f);
  };
  for (Star& s : stars_) {
    const float a = random01() * 6.2832f;
    const float d = radius * 0.97f * std::sqrt(random01());
    s.x = cx + d * std::cos(a);
    s.y = cy + d * std::sin(a);
    s.size = 0.8f + 1.6f * random01() * random01();
    s.rate = 0.8f + 2.5f * random01();
    s.phase = random01() * 6.2832f;
  }
  for (float& r : ripple_) r = -1.0f;
  nextRipple_ = 0;
}

void TripleMoonPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;
  if (beat_.beat()) {
    ripple_[nextRipple_] = 0.0f;
    nextRipple_ = (nextRipple_ + 1) % kRipples;
  }
  for (float& r : ripple_) {
    if (r >= 0.0f) r += frame.dt;
    if (r > kRippleLife) r = -1.0f;
  }

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = cx < cy ? cx : cy;
  // A new tint every 8 beats, easing in over a second or two.
  const float* next = kTints[(beat_.count() / 8) % kTintCount];
  easing::towardHue(tintHue_, next[0], frame.dt, 0.8f);
  easing::toward(tintSaturation_, next[1], frame.dt, 0.8f);
  const float tint[] = {tintHue_, tintSaturation_};
  const uint16_t sky = TFT_BLACK;  // true black, so the moons float

  canvas.fillScreen(sky);

  // Stars twinkle, more brightly with the high notes.
  for (const Star& s : stars_) {
    const float twinkle = 0.5f + 0.5f * std::sin(t * s.rate + s.phase);
    const float light = 0.25f + 0.45f * twinkle + 0.3f * beat_.high();
    canvas.fillSmoothCircle(s.x, s.y, s.size, fx::hsv565(tint[0], 0.15f, light > 1.0f ? 1.0f : light));
  }

  // Ripples of moonlight spreading from the full moon.
  const float moon = radius * 0.29f * (1.0f + 0.05f * pulse);
  for (float r : ripple_) {
    if (r < 0.0f) continue;
    const float age = r / kRippleLife;
    const int ring = static_cast<int>(moon + age * radius * (enhanced ? .42f : .80f));
    const uint16_t colour = fx::hsv565(tint[0], tint[1] + 0.2f, (enhanced && frame.gentleEffects ? .21f : .60f) * (1.f - age));
    canvas.drawCircle(static_cast<int>(cx), static_cast<int>(cy), ring, colour);
    canvas.drawCircle(static_cast<int>(cx), static_cast<int>(cy), ring + 1, colour);
  }

  // The full moon in its halo.
  for (int i = 4; i >= 1; --i) {
    const float glow = (0.08f + 0.06f * (4 - i)) * (0.7f + 0.6f * pulse + 0.3f * beat_.bass());
    canvas.fillSmoothCircle(cx, cy, moon * (1.0f + 0.09f * i), fx::hsv565(tint[0], tint[1] + 0.3f, glow));
  }
#ifndef TOTEM_VISUALIZERS_ONLY
  if (enhanced) {
    gpt::art::draw(canvas, gpt::art::moon, {cx, cy}, {2.f * moon, 2.f * moon}, t * .009f,
                   fx::hsv565(tintHue_, .49f, .83f), .08f + .10f * pulse);
  } else
#endif
  {
    canvas.fillSmoothCircle(cx, cy, moon, fx::hsv565(tint[0], tint[1], 0.88f + 0.12f * pulse));
    // Its seas, soft and grey.
    const float seas[][3] = {{-0.30f, -0.25f, 0.22f}, {0.25f, -0.35f, 0.15f}, {0.10f, 0.20f, 0.26f},
                             {-0.35f, 0.30f, 0.12f}, {0.42f, 0.15f, 0.10f}};
    for (const auto& s : seas) {
      canvas.fillSmoothCircle(cx + s[0] * moon, cy + s[1] * moon, s[2] * moon, fx::hsv565(tint[0], tint[1], 0.72f));
    }

  }

  // The crescents either side: a lit disc with the sky's shadow across it,
  // waxing on the left and waning on the right. They float gently.
  const float crescent = radius * 0.19f;
  const float offset = radius * 0.64f;
  const float bob = std::sin(t * 0.6f) * radius * 0.015f;
  const uint16_t lit = fx::hsv565(tint[0], tint[1], 0.80f + 0.2f * pulse);
  for (int side = -1; side <= 1; side += 2) {
    const float x = cx + side * offset;
    const float y = cy + side * bob;
    canvas.fillSmoothCircle(x, y, crescent * 1.15f, fx::hsv565(tint[0], tint[1] + 0.3f, 0.10f + 0.1f * pulse));
#ifndef TOTEM_VISUALIZERS_ONLY
    if (enhanced) {
      gpt::art::draw(canvas, gpt::art::moon, {x, y}, {2.f * crescent, 2.f * crescent}, -.014f * t,
                     fx::hsv565(tintHue_, .48f,.80f), .09f + .08f * pulse);
    } else
#endif
    {
      canvas.fillSmoothCircle(x, y, crescent, lit);
    }
    canvas.fillSmoothCircle(x + side * crescent * 0.45f, y, crescent * 0.92f, sky);
  }
}
