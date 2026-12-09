#include "patterns/AcidRingsPattern.h"

#include <algorithm>
#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"

namespace {

constexpr int kCell = 7;      // pixels per grid cell
constexpr int kBands = 7;     // colour bands across the field's range
constexpr float kRippleSpacing = 0.09f;  // between ripples, as a share of the radius

}  // namespace

void AcidRingsPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  flow_ = 0.0f;
  hue_ = 0.0f;
  shift_ = 0.0f;
  shiftTarget_ = 0.0f;
}

void AcidRingsPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  // Colour: a small nudge each beat, and a new palette every 16 beats that
  // eases in over a second or so (guides 2 and 5).
  if (beat_.beat()) {
    hue_ += 0.01f;
    if (beat_.count() % 16 == 0) shiftTarget_ += 0.3f;
  }
  easing::toward(shift_, shiftTarget_, frame.dt, 0.6f);
  // The ripples travel steadily, lifting a little with the music: at most
  // half as fast again on a beat, never a lurch.
  flow_ += frame.dt * 1.1f * (enhanced ? 1.f : 1.f + .25f * beat_.energy() + .5f * pulse);
  if (flow_ > 1000.0f) flow_ -= 1000.0f;
  hue_ += frame.dt * 0.025f;

  const float t = frame.timeMs * 0.001f;
  const int w = canvas.width();
  const int h = canvas.height();
  const float cx = w * 0.5f;
  const float cy = h * 0.5f;
  const float radius = cx < cy ? cx : cy;
  const float k = 1.0f / (kRippleSpacing * (1.0f - 0.06f * pulse));  // ripples per radius
  // Light and dark swap every 4 beats: a full-screen change, so never more
  // than about once a second (guide 2, rule 8).
  const bool invert = (beat_.count() / 4) % 2 == 1;

  // The three centres wander, in units of the radius.
  const float ax = 0.45f * std::sin(t * 0.31f), ay = 0.40f * std::cos(t * 0.23f);
  const float bx = 0.50f * std::cos(t * 0.19f + 2.0f), by = 0.45f * std::sin(t * 0.27f + 1.0f);
  const float qx = 0.35f * std::sin(t * 0.13f + 4.0f), qy = 0.50f * std::cos(t * 0.17f + 3.0f);

  canvas.fillScreen(TFT_BLACK);
  for (int y = 0; y < h; y += kCell) {
    const float v = (y + kCell * 0.5f - cy) / radius;
    for (int x = 0; x < w; x += kCell) {
      const float u = (x + kCell * 0.5f - cx) / radius;
      const float distanceSq = u * u + v * v;
      if (distanceSq > (enhanced ? .74f : 1.05f)) continue;

      const float d1 = std::sqrt((u - ax) * (u - ax) + (v - ay) * (v - ay));
      const float d2 = std::sqrt((u - bx) * (u - bx) + (v - by) * (v - by));
      const float d3 = std::sqrt((u - qx) * (u - qx) + (v - qy) * (v - qy));
      const float n = std::sin(d1 * k - flow_ * 3.0f) + std::sin(d2 * k * 0.8f - flow_ * 2.3f) +
                      std::sin(d3 * k * 1.2f + flow_ * 1.7f);  // -3..3

      if (enhanced) {
        const float edge = std::max(0.f, 1.f - 1.34f * distanceSq);
        const float slick = .5f + .5f * std::cos(n * 4.4f + shift_ * k * .35f);
        const float specular = slick * slick * slick;
        const float value = edge * (.04f + slick * .34f + specular * (.52f + .10f * pulse));
        if (value > .032f) {
          const float color = .61f + .26f * std::sin(n + hue_ + shift_) + .06f * (d2 - d1);
          canvas.fillRect(x, y, kCell, kCell, fx::hsv565(color, .9f - .75f * specular, value));
        }
        continue;
      }
      int band = static_cast<int>((n + 3.0f) * (kBands / 6.0f));
      if (band >= kBands) band = kBands - 1;
      const bool lit = ((band % 2) == 0) != invert;
      const float hue = hue_ + shift_ + band * 0.11f;
      const uint16_t colour = lit ? fx::hsv565(hue, 1.0f, 0.72f + 0.28f * pulse)
                                     : fx::hsv565(hue + 0.5f, 1.0f, 0.06f + 0.14f * pulse);
      canvas.fillRect(x, y, kCell, kCell, colour);
    }
  }
}
