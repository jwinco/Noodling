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
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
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
      const float hue = enhanced ? .53f + .086f * ring : t * .05f + ring * .12f + .20f * i / count;
      if (enhanced) {
        for (int sample = 4; sample > 0; --sample) {
          const float trail = sample / 4.f;
          const float previous = angle - speed * .27f * trail;
          canvas.fillSmoothCircle(cx + std::cos(previous) * radius, cy + std::sin(previous) * radius,
                                  (2.f + ring) * (1.f - .62f * trail),
                                  fx::hsv565(.56f + .085f * ring, .77f, (.48f + .27f * pulse) * (1.f - .84f * trail)));
        }
      }
      canvas.fillCircle(x, y, static_cast<int>(std::lround((4 + ring) * (1.f + (enhanced ? .14f : .60f) * pulse))),
                        fx::hsv565(hue, 0.9f - 0.3f * pulse, 0.7f + 0.3f * pulse));
    }
  }
}
