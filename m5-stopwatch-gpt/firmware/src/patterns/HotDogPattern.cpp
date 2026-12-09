#include "patterns/HotDogPattern.h"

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

constexpr int kChecks = 32;
constexpr int kLittleDogs = 6;
constexpr int kToppingBeats = 16;

// Toppings, every 16 beats: hues of the first squiggle and, for "everything",
// a second one. A negative second hue means just one.
struct Topping {
  float first, second;
};
constexpr Topping kToppings[] = {
    {0.14f, -1.0f},  // mustard
    {0.99f, -1.0f},  // ketchup
    {0.33f, -1.0f},  // relish
    {0.14f, 0.99f},  // everything
};
constexpr int kToppingCount = sizeof(kToppings) / sizeof(kToppings[0]);

int px(float v) { return static_cast<int>(std::lround(v)); }

// A hot dog centred on (x, y), `s` pixels to one unit (its sausage is about
// 1.3 units long), with `amount` of its topping squiggle drawn.
void hotDog(M5Canvas& canvas, float x, float y, float s, const Topping& topping, float amount, float shine, bool enhanced) {
#ifndef TOTEM_VISUALIZERS_ONLY
  if (enhanced) {
    gpt::art::draw(canvas, gpt::art::hotDog, {x, y + s * .10f}, {s * 1.34f, s * .55f},
                   0.f, fx::hsv565(.07f, .57f, .74f), .06f * shine);
  } else
#else
  (void)enhanced;
#endif
  {
    // The bun behind, the sausage, then the bun's front lip.
    canvas.fillRoundRect(px(x - 0.52f * s), px(y - 0.16f * s), px(1.04f * s), px(0.30f * s), px(0.15f * s),
                         fx::hsv565(0.08f, 0.50f, 0.80f));
    canvas.fillRoundRect(px(x - 0.66f * s), px(y - 0.11f * s), px(1.32f * s), px(0.18f * s), px(0.09f * s),
                         fx::hsv565(0.01f, 0.78f, 0.78f));
    canvas.fillRoundRect(px(x - 0.58f * s), px(y - 0.085f * s), px(1.16f * s), px(0.035f * s) + 1, px(0.02f * s),
                         fx::hsv565(0.02f, 0.40f, 0.85f + 0.15f * shine));
    canvas.fillRoundRect(px(x - 0.55f * s), px(y + 0.01f * s), px(1.10f * s), px(0.20f * s), px(0.10f * s),
                         fx::hsv565(0.09f, 0.62f, 0.95f));
    canvas.fillRoundRect(px(x - 0.48f * s), px(y + 0.04f * s), px(0.96f * s), px(0.04f * s) + 1, px(0.02f * s),
                         fx::hsv565(0.11f, 0.35f, 1.0f));

  }

  // The topping: a zigzag squiggle along the top of the sausage.
  for (int line = 0; line < 2; ++line) {
    const float hue = line == 0 ? topping.first : topping.second;
    if (hue < 0.0f) break;
    const float offset = line == 0 ? 0.0f : 0.5f;
    const int steps = 36;
    const int drawn = static_cast<int>(amount * steps);
    float lx = 0.0f, ly = 0.0f;
    for (int i = 0; i <= drawn; ++i) {
      const float u = static_cast<float>(i) / steps;
      const float sx = x + (-0.55f + 1.10f * u) * s;
      const float sy = y + (enhanced ? .01f : -.03f) * s + .035f * s * std::sin((u * 7.0f + offset) * kTwoPi * 0.5f);
      if (i > 0) canvas.drawWideLine(lx, ly, sx, sy, 0.022f * s + 1.0f, fx::hsv565(hue, 0.95f, 1.0f));
      lx = sx;
      ly = sy;
    }
  }
}

}  // namespace

void HotDogPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  turn_ = 0.0f;
  orbit_ = 0.0f;
  squiggle_ = 0.0f;
}

void HotDogPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;
  turn_ += frame.dt * 0.12f;    // steady
  orbit_ -= frame.dt * 0.35f;   // steady, the other way
  const Topping& topping = kToppings[(beat_.count() / kToppingBeats) % kToppingCount];
  const float want = static_cast<float>(beat_.count() % kToppingBeats + 1) / kToppingBeats;
  if (want < squiggle_) squiggle_ = 0.0f;  // a new topping starts from nothing
  easing::toward(squiggle_, want, frame.dt, 0.15f);

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;

  // Night-blue ground, and a ring of red and white checks round the rim.
  canvas.fillScreen(enhanced ? TFT_BLACK : fx::hsv565(.63f, .85f, .20f));
  const float inner = R * (enhanced ? .77f : .80f), outer = R * (enhanced ? .86f : 1.02f);
  for (int i = 0; i < kChecks; ++i) {
    for (int row = 0; row < 2; ++row) {
      const float r0 = row == 0 ? inner : (inner + outer) * 0.5f;
      const float r1 = row == 0 ? (inner + outer) * 0.5f : outer;
      const float a0 = turn_ + kTwoPi * i / kChecks;
      const float a1 = a0 + kTwoPi / kChecks;
      const bool white = ((i + row) % 2) == 0;
      const uint16_t c = enhanced ? fx::hsv565(white ? .11f : .99f, .68f, .14f + .25f * pulse) : white ? fx::hsv565(0.0f, 0.03f, 0.82f + 0.18f * pulse) : fx::hsv565(0.99f, 0.9f, 0.75f + 0.25f * pulse);
      const int x00 = px(cx + r0 * std::cos(a0)), y00 = px(cy + r0 * std::sin(a0));
      const int x01 = px(cx + r0 * std::cos(a1)), y01 = px(cy + r0 * std::sin(a1));
      const int x10 = px(cx + r1 * std::cos(a0)), y10 = px(cy + r1 * std::sin(a0));
      const int x11 = px(cx + r1 * std::cos(a1)), y11 = px(cy + r1 * std::sin(a1));
      canvas.fillTriangle(x00, y00, x01, y01, x11, y11, c);
      canvas.fillTriangle(x00, y00, x11, y11, x10, y10, c);
    }
  }

  // Little hot dogs orbiting, already dressed.
  for (int i = 0; i < kLittleDogs; ++i) {
    const float a = orbit_ + kTwoPi * i / kLittleDogs;
    hotDog(canvas, cx + R * 0.66f * std::cos(a), cy + R * 0.66f * std::sin(a), R * 0.17f,
           kToppings[i % kToppingCount], 1.f, 0.f, enhanced);
  }

  // Steam rising off the big one, puffing up on the beat.
  const float bob = -R * 0.05f * pulse;
  for (int w = -1; w <= 1; ++w) {
    float lx = 0.0f, ly = 0.0f;
    for (int i = 0; i <= 12; ++i) {
      const float u = static_cast<float>(i) / 12.0f;
      const float x = cx + w * R * 0.15f + R * 0.04f * std::sin(u * 9.0f - t * 3.0f + w);
      const float y = cy - R * 0.14f + bob - u * R * (0.22f + 0.10f * pulse);
      if (i > 0) {
        canvas.drawWideLine(lx, ly, x, y, 2.5f * (1.0f - u) + 0.8f,
                            fx::hsv565(0.0f, 0.0f, (0.45f + 0.35f * pulse) * (1.0f - u)));
      }
      lx = x;
      ly = y;
    }
  }

  // The big hot dog, hopping on the beat.
  hotDog(canvas, cx, cy + bob, R * (0.78f + 0.04f * pulse), topping, squiggle_, pulse, enhanced);
}
