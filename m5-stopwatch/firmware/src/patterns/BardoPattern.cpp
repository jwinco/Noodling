#include "patterns/BardoPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/fastdraw.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr int kSkulls = 22;
constexpr int kRings = 12;    // colour bands across the iris
constexpr int kFibres = 96;   // fine lines from the pupil to the rim
constexpr int kCorona = 72;   // dark spikes round the pupil

inline int px(float v) { return static_cast<int>(std::lround(v)); }

// A steady pseudo-random number in [0, 1) for each index.
inline float rnd(uint32_t i) {
  i = (i ^ 61u) ^ (i >> 16);
  i *= 9u;
  i ^= i >> 4;
  i *= 0x27d4eb2du;
  i ^= i >> 15;
  return (i & 0xFFFFFF) / 16777216.0f;
}

// The iris from rim (0) to pupil (1): blue, teal, green, gold. Bright, so
// the greens and golds stay clear rather than muddy.
uint16_t irisColour(float inward, float shift, float bright) {
  const float hue = 0.6f - 0.46f * inward + shift;
  const float sat = 0.8f - 0.15f * inward;
  return fx::hsv565(hue, sat, (0.7f + 0.3f * inward) * bright);
}

}  // namespace

void BardoPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  time_ = 0.0f;
  hue_ = 0.0f;
  sinceBeat_ = 9.0f;
}

// A skull facing out from the ring: `angle` is the way its crown points.
void BardoPattern::drawSkull(M5Canvas& c, float x, float y, float s, float angle, float lit) const {
  const float ux = std::cos(angle + kTwoPi / 4.0f), uy = std::sin(angle + kTwoPi / 4.0f);  // across
  const float vx = std::cos(angle), vy = std::sin(angle);                                  // crown-ward
  const auto X = [&](float u, float v) { return px(x + s * (u * ux + v * vx)); };
  const auto Y = [&](float u, float v) { return px(y + s * (u * uy + v * vy)); };
  const uint16_t bone = fx::hsv565(0.72f, 0.1f, 0.5f + 0.4f * lit);
  const uint16_t shade = fx::hsv565(0.72f, 0.15f, 0.3f + 0.25f * lit);
  c.fillCircle(X(0.0f, 0.12f), Y(0.0f, 0.12f), px(s * 0.5f), bone);  // cranium
  c.fillTriangle(X(-0.3f, -0.1f), Y(-0.3f, -0.1f), X(0.3f, -0.1f), Y(0.3f, -0.1f), X(0.0f, -0.62f), Y(0.0f, -0.62f), bone);
  c.fillCircle(X(0.0f, -0.42f), Y(0.0f, -0.42f), px(s * 0.24f), bone);  // jaw
  // Sockets that glow on the wave, a nose, teeth.
  const uint16_t socket = fx::hsv565(0.78f - 0.25f * lit, 0.75f, 0.08f + 0.85f * lit * lit);
  c.fillCircle(X(-0.2f, -0.05f), Y(-0.2f, -0.05f), px(s * 0.15f), socket);
  c.fillCircle(X(0.2f, -0.05f), Y(0.2f, -0.05f), px(s * 0.15f), socket);
  c.fillTriangle(X(-0.06f, -0.3f), Y(-0.06f, -0.3f), X(0.06f, -0.3f), Y(0.06f, -0.3f), X(0.0f, -0.2f), Y(0.0f, -0.2f),
                 TFT_BLACK);
  for (int k = -2; k <= 2; ++k) {
    c.drawLine(X(k * 0.07f, -0.45f), Y(k * 0.07f, -0.45f), X(k * 0.07f, -0.58f), Y(k * 0.07f, -0.58f), shade);
  }
}

void BardoPattern::render(M5Canvas& c, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  time_ += dt;
  sinceBeat_ += dt;
  if (beat_.beat()) sinceBeat_ = 0.0f;
  const float pulse = beat_.pulse();
  const float energy = beat_.energy();
  // Every sixteen beats the colours drift on a step, easing over a couple of seconds.
  const float target = 0.07f * static_cast<float>((beat_.count() / 16) % 6);
  easing::toward(hue_, target, dt, 0.8f);

  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  c.fillScreen(TFT_BLACK);

  // The iris, banded from the rim inward, breathing a little.
  const float breath = 1.0f + 0.015f * std::sin(time_ * 0.9f) + 0.02f * pulse;
  const float iris = R * 0.56f * breath;
  const float glow = 0.75f + 0.15f * energy + 0.1f * pulse;
  for (int k = 0; k < kRings; ++k) {
    const float inward = static_cast<float>(k) / (kRings - 1);
    c.fillCircle(px(cx), px(cy), px(iris * (1.0f - 0.62f * inward)), irisColour(inward, hue_, glow));
  }
  // Two warm flares of orange in the gold, like paint bleeding.
  for (int side = 0; side < 2; ++side) {
    const float mid = kTwoPi * (0.62f + 0.5f * side) + 0.15f * std::sin(time_ * 0.3f + side);
    const int steps = 8;
    for (int i = 0; i < steps; ++i) {
      const float a0 = mid - 0.35f + 0.7f * i / steps, a1 = mid - 0.35f + 0.7f * (i + 1) / steps;
      const float r = iris * (0.62f + 0.12f * std::sin(i * 1.3f));
      c.fillTriangle(px(cx), px(cy), px(cx + r * std::cos(a0)), px(cy + r * std::sin(a0)), px(cx + r * std::cos(a1)),
                     px(cy + r * std::sin(a1)), fx::hsv565(0.06f + hue_, 0.85f, 0.95f * glow));
    }
  }

  // The pupil and its dark corona, which reaches out on the beat.
  const float pupil = R * 0.15f * (1.0f + 0.04f * std::sin(time_ * 0.7f) + 0.12f * pulse);
  const uint16_t ink = fx::hsv565(0.66f, 0.5f, 0.08f);
  for (int i = 0; i < kCorona; ++i) {
    const float a = kTwoPi * (i + 0.5f * rnd(i)) / kCorona;
    const float len = iris * (0.06f + 0.2f * rnd(i + 100)) * (0.8f + 0.4f * pulse);
    fastdraw::wideLine(c, cx + pupil * std::cos(a), cy + pupil * std::sin(a), cx + (pupil + len) * std::cos(a),
                   cy + (pupil + len) * std::sin(a), 1.0f + 1.5f * rnd(i + 200), ink);
  }
  // Fine fibres from pupil to rim, with a slow waver.
  for (int i = 0; i < kFibres; ++i) {
    const float a = kTwoPi * i / kFibres;
    const float bend = 0.02f * std::sin(time_ * 0.8f + i * 0.7f);
    const float r0 = pupil * 1.1f, r1 = iris * 0.99f, rm = (r0 + r1) * 0.5f;
    const int x0 = px(cx + r0 * std::cos(a)), y0 = px(cy + r0 * std::sin(a));
    const int xm = px(cx + rm * std::cos(a + bend)), ym = px(cy + rm * std::sin(a + bend));
    const int x1 = px(cx + r1 * std::cos(a)), y1 = px(cy + r1 * std::sin(a));
    c.drawLine(x0, y0, xm, ym, ink);
    c.drawLine(xm, ym, x1, y1, ink);
  }
  // A dark rim to the iris.
  c.drawCircle(px(cx), px(cy), px(iris), fx::hsv565(0.62f, 0.8f, 0.35f));
  c.drawCircle(px(cx), px(cy), px(iris) - 1, fx::hsv565(0.62f, 0.8f, 0.3f));

  // The pupil: a dark mirrored orb, a soft highlight and a red glint.
  c.fillCircle(px(cx), px(cy), px(pupil), fx::hsv565(0.66f, 0.55f, 0.16f));
  c.fillCircle(px(cx - pupil * 0.12f), px(cy - pupil * 0.12f), px(pupil * 0.82f), fx::hsv565(0.66f, 0.45f, 0.28f));
  c.fillCircle(px(cx - pupil * 0.18f), px(cy - pupil * 0.2f), px(pupil * 0.55f), fx::hsv565(0.66f, 0.35f, 0.42f));
  c.fillEllipse(px(cx - pupil * 0.3f), px(cy - pupil * 0.42f), px(pupil * 0.28f), px(pupil * 0.14f),
                fx::hsv565(0.6f, 0.1f, 0.85f + 0.15f * pulse));
  c.fillEllipse(px(cx - pupil * 0.2f), px(cy + pupil * 0.35f), px(pupil * 0.16f), px(pupil * 0.26f),
                fx::hsv565(0.99f, 0.8f, 0.55f + 0.3f * pulse));

  // The skulls, turning slowly; a wave of light runs once round them after
  // each beat, and in a quiet room drifts round on its own.
  const float turn = time_ * 0.05f;
  const bool music = sinceBeat_ < 2.0f;
  const float head = music ? std::fmin(sinceBeat_ / 0.6f, 1.2f) * kTwoPi : std::fmod(time_ * 0.6f, kTwoPi);
  const float ring = R * 0.79f, size = R * 0.2f;
  for (int i = 0; i < kSkulls; ++i) {
    const float a = turn + kTwoPi * i / kSkulls;
    float d = std::fmod(kTwoPi * i / kSkulls - head + 3.0f * kTwoPi, kTwoPi);
    if (d > kTwoPi / 2.0f) d -= kTwoPi;
    const float wave = std::exp(-d * d / 0.08f) * (music ? (1.0f - std::fmin(sinceBeat_ / 1.2f, 1.0f)) : 0.5f);
    drawSkull(c, cx + ring * std::cos(a), cy + ring * std::sin(a), size, a, 0.25f + 0.75f * wave);
  }
}
