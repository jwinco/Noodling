#include "patterns/KundaliniPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr int kChakras = 7;  // root to crown
// Each chakra's colour, as a hue, and its traditional number of petals.
constexpr float kHue[kChakras] = {0.00f, 0.07f, 0.15f, 0.33f, 0.56f, 0.69f, 0.80f};
constexpr int kPetalCount[kChakras] = {4, 6, 10, 12, 16, 2, 24};
constexpr float kQuietRise = 2.5f;  // seconds before the energy rises on its own

}  // namespace

void KundaliniPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  stage_ = 0;
  quiet_ = 0.0f;
  flow_ = 0.0f;
  turn_ = 0.0f;
}

void KundaliniPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  quiet_ += frame.dt;
  if (beat_.beat() || quiet_ > kQuietRise) {
    stage_ = (stage_ + 1) % (kChakras + 1);
    quiet_ = 0.0f;
  }
  flow_ += frame.dt * 0.2f * (1.0f + 0.3f * beat_.energy());  // steady, a little quicker when loud
  flow_ -= std::floor(flow_);
  turn_ += frame.dt * 0.3f;  // a steady turn: the beat lifts the energy instead

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = cx < cy ? cx : cy;
  const float bottom = cy + radius * 0.74f;
  const float span = radius * 1.48f;
  const bool crown = stage_ == kChakras;

  canvas.fillScreen(TFT_BLACK);

  // The crown's burst: rays of violet and white.
  if (crown) {
    const float top = bottom - span;
    for (int i = 0; i < 24; ++i) {
      const float a = turn_ + kTwoPi * i / 24;
      const float reach = radius * (0.35f + 0.25f * pulse);
      fastdraw::wideLine(canvas, cx, top, cx + reach * std::cos(a), top + reach * std::sin(a), 1.5f + 2.0f * pulse,
                          fx::hsv565(i % 2 ? 0.80f : 0.75f, 0.4f, 0.5f + 0.5f * pulse));
    }
  }

  // The central channel, and the two serpents crossing at every chakra.
  fastdraw::wideLine(canvas, cx, bottom, cx, bottom - span, 1.0f, fx::hsv565(0.0f, 0.0f, 0.35f));
  constexpr int kSteps = 48;
  const float sway = radius * (0.24f + 0.05f * beat_.energy());
  for (int side = -1; side <= 1; side += 2) {
    const float hue = side < 0 ? 0.58f : 0.04f;  // the cool moon channel and the warm sun channel
    float px = cx, py = bottom;
    for (int i = 1; i <= kSteps; ++i) {
      const float u = static_cast<float>(i) / kSteps;
      const float x = cx + side * sway * std::sin(kPi * 6.0f * u);
      const float y = bottom - span * u;
      // Light runs up the serpents.
      const float near = std::fmod(u - flow_ + 1.0f, 0.25f) / 0.25f;
      const float light = 0.35f + 0.5f * near * near * near;
      fastdraw::wideLine(canvas, px, py, x, y, 3.0f, fx::hsv565(hue, 0.6f, light));
      px = x;
      py = y;
    }
  }

  for (int i = 0; i < kChakras; ++i) {
    const float y = bottom - span * i / (kChakras - 1);
    const bool active = i == stage_;
    const bool lit = crown || i < stage_;
    float size = radius * 0.10f;
    float light = 0.25f;
    if (lit) light = 0.75f;
    if (active) {
      size *= 1.35f + 0.35f * pulse;
      light = 1.0f;
    }
    if (crown && i == kChakras - 1) size *= 1.6f + 0.4f * pulse;
    const float spin = (i % 2 ? -1.0f : 1.0f) * turn_ * (lit || active ? 1.0f : 0.3f);
    if (active || (crown && i == kChakras - 1)) {
      fastdraw::circle(canvas, cx, y, size * 1.5f, fx::hsv565(kHue[i], 1.0f, 0.25f + 0.2f * pulse));
    }
    shapes::fillLotus(canvas, cx, y, kPetalCount[i], size, spin, fx::hsv565(kHue[i], 0.95f, light));
    fastdraw::circle(canvas, cx, y, size * 0.45f, fx::hsv565(kHue[i], 0.6f, light));
    fastdraw::circle(canvas, cx, y, size * 0.18f, fx::hsv565(kHue[i], 0.1f, light));
  }
}
