#include "patterns/AcidRingsPattern.h"

#include <cmath>

#include "fx/color.h"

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
}

void AcidRingsPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  if (beat_.beat()) hue_ += 0.17f;
  // The ripples travel steadily, and leap outward on each beat.
  flow_ += frame.dt * (0.8f + 1.5f * beat_.energy() + 9.0f * pulse);
  if (flow_ > 1000.0f) flow_ -= 1000.0f;
  hue_ += frame.dt * 0.025f;

  const float t = frame.timeMs * 0.001f;
  const int w = canvas.width();
  const int h = canvas.height();
  const float cx = w * 0.5f;
  const float cy = h * 0.5f;
  const float radius = cx < cy ? cx : cy;
  const float k = 1.0f / (kRippleSpacing * (1.0f - 0.25f * pulse));  // ripples per radius
  const bool invert = (beat_.count() % 2) == 1;

  // The three centres wander, in units of the radius.
  const float ax = 0.45f * std::sin(t * 0.31f), ay = 0.40f * std::cos(t * 0.23f);
  const float bx = 0.50f * std::cos(t * 0.19f + 2.0f), by = 0.45f * std::sin(t * 0.27f + 1.0f);
  const float qx = 0.35f * std::sin(t * 0.13f + 4.0f), qy = 0.50f * std::cos(t * 0.17f + 3.0f);

  canvas.fillScreen(TFT_BLACK);
  for (int y = 0; y < h; y += kCell) {
    const float v = (y + kCell * 0.5f - cy) / radius;
    for (int x = 0; x < w; x += kCell) {
      const float u = (x + kCell * 0.5f - cx) / radius;
      if (u * u + v * v > 1.05f) continue;  // outside the round panel

      const float d1 = std::sqrt((u - ax) * (u - ax) + (v - ay) * (v - ay));
      const float d2 = std::sqrt((u - bx) * (u - bx) + (v - by) * (v - by));
      const float d3 = std::sqrt((u - qx) * (u - qx) + (v - qy) * (v - qy));
      const float n = std::sin(d1 * k - flow_ * 3.0f) + std::sin(d2 * k * 0.8f - flow_ * 2.3f) +
                      std::sin(d3 * k * 1.2f + flow_ * 1.7f);  // -3..3

      int band = static_cast<int>((n + 3.0f) * (kBands / 6.0f));
      if (band >= kBands) band = kBands - 1;
      const bool lit = ((band % 2) == 0) != invert;
      const float hue = hue_ + band * 0.11f;
      const uint16_t colour = lit ? fx::hsv565(hue, 1.0f, 1.0f) : fx::hsv565(hue + 0.5f, 1.0f, 0.06f + 0.3f * pulse);
      canvas.fillRect(x, y, kCell, kCell, colour);
    }
  }
}
