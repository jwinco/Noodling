#include "patterns/OrbitsPattern.h"

#include <cmath>

#include "fx/color.h"

namespace {
constexpr float kTwoPi = 6.28318530718f;
constexpr int kRings = 5;
}  // namespace

void OrbitsPattern::begin(int width, int height) {
  Pattern::begin(width, height);
  beat_.reset();
  t_ = 0.0f;
}

void OrbitsPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  t_ += frame.dt;  // a steady turn: the beat drives size and brightness, never speed
  const float t = t_;
  const int cx = canvas.width() / 2;
  const int cy = canvas.height() / 2;
  const float maxRadius = (cx < cy ? cx : cy) * 0.86f;

  canvas.fillScreen(TFT_BLACK);

  for (int ring = 0; ring < kRings; ++ring) {
    const float radius = maxRadius * (ring + 1) / kRings;
    const int count = 6 + ring * 4;
    // Alternate direction per ring, outer rings turn more slowly.
    const float speed = (ring % 2 == 0 ? 1.0f : -1.0f) * (1.2f - ring * 0.18f);

    for (int i = 0; i < count; ++i) {
      const float angle = kTwoPi * i / count + t * speed;
      const int x = cx + static_cast<int>(std::lround(std::cos(angle) * radius));
      const int y = cy + static_cast<int>(std::lround(std::sin(angle) * radius));
      const float hue = t * 0.05f + ring * 0.12f + 0.2f * i / count;
      canvas.fillCircle(x, y, static_cast<int>(std::lround((4 + ring) * (1.0f + 0.6f * pulse))),
                        fx::hsv565(hue, 0.9f - 0.3f * pulse, 0.7f + 0.3f * pulse));
    }
  }
}
