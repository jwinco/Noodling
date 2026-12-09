#include "patterns/PlasmaPattern.h"

#include <algorithm>
#include <cmath>

#include "fx/color.h"

namespace {
constexpr int kCell = 6;  // pixels per grid cell
}  // namespace

void PlasmaPattern::begin(int width, int height) {
  Pattern::begin(width, height);
  beat_.reset();
  t_ = 0.0f;
}

void PlasmaPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  t_ += frame.dt * (enhanced ? 1.f : 1.f + .5f * beat_.energy());  // livelier in loud music, at most 1.5 times
  const float t = t_;
  const float value = 0.6f + 0.4f * pulse;
  const int w = canvas.width();
  const int h = canvas.height();
  const float cx = w * 0.5f;
  const float cy = h * 0.5f;

  canvas.fillScreen(TFT_BLACK);

  for (int y = 0; y < h; y += kCell) {
    const float v = (y + kCell * 0.5f - cy) / cy;  // -1..1
    for (int x = 0; x < w; x += kCell) {
      const float u = (x + kCell * 0.5f - cx) / cx;  // -1..1
      const float r2 = u * u + v * v;
      if (r2 > (enhanced ? .72f : 1.05f)) continue;  // outside the round panel

      const float n = std::sin(u * 3.1f + t) +
                      std::sin(v * 4.3f - t * 1.3f) +
                      std::sin((u + v) * 2.7f + t * 0.7f) +
                      std::sin(std::sqrt(r2) * 6.0f - t * 2.0f);
      if (enhanced) {
        const float mask = std::max(0.f, 1.f - 1.40f * r2);
        const float filament = .5f + .5f * std::cos(n * 3.6f);
        const float shade = mask * mask * (.29f + .71f * filament * filament) * value;
        if (shade > .039f) canvas.fillRect(x, y, kCell, kCell,
                                           fx::hsv565(.68f + .15f * std::sin(n + t * .19f), .76f, shade));
      } else {
        canvas.fillRect(x, y, kCell, kCell, fx::hsv565(n * .125f + t * .03f, .85f, value));
      }
    }
  }
}
