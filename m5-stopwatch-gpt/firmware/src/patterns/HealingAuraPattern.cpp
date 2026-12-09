#include "patterns/HealingAuraPattern.h"

#include <cmath>

#include "fx/color.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr int kLayers = 5;     // outermost first
constexpr int kSegments = 40;  // around each layer's edge
constexpr float kFollowTime = 0.35f;  // seconds; how quickly the aura gathers under a finger

}  // namespace

float HealingAuraPattern::random01() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return static_cast<float>(seed_ >> 8) * (1.0f / 16777216.0f);
}

void HealingAuraPattern::begin(int width, int height) {
  beat_.reset();
  cx_ = width * 0.5f;
  cy_ = height * 0.5f;
  hue_ = 0.75f;
  for (Mote& m : motes_) {
    m.angle = random01() * kTwoPi;
    m.distance = random01();
    m.speed = 0.15f + 0.25f * random01();
  }
}

void HealingAuraPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  if (beat_.beat()) hue_ += 0.01f;
  hue_ += dt * 0.015f;

  const float midX = canvas.width() * 0.5f;
  const float midY = canvas.height() * 0.5f;
  const float radius = midX < midY ? midX : midY;

  // The aura's heart eases toward the finger, or back to the middle.
  const float wantX = frame.touch.down ? static_cast<float>(frame.touch.x) : midX;
  const float wantY = frame.touch.down ? static_cast<float>(frame.touch.y) : midY;
  const float ease = 1.0f - std::exp(-dt / kFollowTime);
  cx_ += (wantX - cx_) * ease;
  cy_ += (wantY - cy_) * ease;

  // The aura's colour drifts to and fro between teal, blue, violet and rose,
  // keeping clear of yellows and greens, which go muddy when dimmed.
  const float drift = hue_ - std::floor(hue_);
  const float auraHue = 0.48f + 0.52f * (drift < 0.5f ? drift * 2.0f : 2.0f - drift * 2.0f);
  const float breath = 1.0f + 0.05f * std::sin(t * 0.8f) + 0.06f * beat_.energy() + 0.08f * pulse;
  canvas.fillScreen(TFT_BLACK);

  for (int layer = 0; layer < kLayers; ++layer) {
    const float inward = static_cast<float>(layer) / (kLayers - 1);  // 0 outer, 1 core
    // Inner layers follow the finger more closely than outer ones.
    const float x0 = midX + (cx_ - midX) * (0.4f + 0.6f * inward);
    const float y0 = midY + (cy_ - midY) * (0.4f + 0.6f * inward);
    const float base = radius * ((enhanced ? .76f : .98f) - .14f * layer - (enhanced ? 0.f : .03f * layer)) * breath;
    const uint16_t colour =
        fx::hsv565(auraHue + 0.04f * layer, 0.85f - 0.16f * layer, 0.22f + 0.16f * layer + 0.1f * pulse);
    float px = 0.0f, py = 0.0f;
    for (int i = 0; i <= kSegments; ++i) {
      const float a = kTwoPi * i / kSegments;
      const float edge = 1.0f + 0.06f * std::sin(3.0f * a + t * 0.7f + layer) +
                         0.04f * std::sin(5.0f * a - t * 1.1f + 2.0f * layer) +
                         0.05f * pulse * std::sin(7.0f * a + static_cast<float>(beat_.count()));
      const float x = x0 + base * edge * std::cos(a);
      const float y = y0 + base * edge * std::sin(a);
      if (i > 0) {
        if (enhanced) {
          const float intensity = .28f + .28f * inward + .26f * pulse;
          canvas.drawWideLine(px, py, x, y, 15.f - 8.f * inward,
                              fx::hsv565(auraHue + .05f * layer, .79f, intensity * .42f));
          canvas.drawWideLine(px, py, x, y, 4.5f + 2.f * pulse,
                              fx::hsv565(auraHue + .045f * layer, .61f, intensity));
        } else canvas.fillTriangle(static_cast<int>(x0), static_cast<int>(y0), static_cast<int>(px), static_cast<int>(py),
                            static_cast<int>(x), static_cast<int>(y), colour);
      }
      px = x;
      py = y;
    }
  }

  // Motes of light spiral in to the heart at their own steady pace, a little
  // quicker with louder music, and glow brighter on the beat.
  for (Mote& m : motes_) {
    m.distance -= dt * m.speed * (enhanced ? 1.f : 1.f + .3f * beat_.energy());
    m.angle += dt * 0.6f;
    if (m.distance <= 0.05f) {
      m.distance = 1.0f;
      m.angle = random01() * kTwoPi;
    }
    const float d = m.distance * radius * 0.95f;
    const float x = cx_ + d * std::cos(m.angle);
    const float y = cy_ + d * std::sin(m.angle);
    const float light = (0.4f + 0.6f * (1.0f - m.distance)) * (0.7f + 0.3f * pulse);
    canvas.fillSmoothCircle(x, y, 1.2f + 1.8f * (1.0f - m.distance), fx::hsv565(0.13f, 0.25f, light));
  }
  canvas.fillSmoothCircle(cx_, cy_, radius * (0.05f + 0.04f * pulse), TFT_WHITE);
}
