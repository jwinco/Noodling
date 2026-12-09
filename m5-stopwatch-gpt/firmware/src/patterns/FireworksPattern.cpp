#include "patterns/FireworksPattern.h"

#include <cmath>

#include "fx/color.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr float kLife = 1.6f;         // seconds a spark burns
constexpr float kGravity = 0.35f;     // radii per second per second
constexpr float kDrag = 1.2f;         // per second
constexpr float kTrail = 0.11f;       // seconds of movement each trail shows
constexpr float kQuietBurst = 1.4f;   // seconds between rockets with no beat

}  // namespace

void FireworksPattern::begin(int width, int height) {
  beat_.reset();
  for (Spark& s : sparks_) s.life = 0.0f;
  next_ = 0;
  sinceBurst_ = kQuietBurst;  // the first rocket goes up at once
  cx_ = width * 0.5f;
  cy_ = height * 0.5f;
  radius_ = (cx_ < cy_ ? cx_ : cy_) * 0.96f;
}

float FireworksPattern::random01() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return static_cast<float>(seed_ >> 8) * (1.0f / 16777216.0f);
}

void FireworksPattern::burst(float x, float y, float hue, float speed, int count) {
  for (int i = 0; i < count; ++i) {
    Spark& s = sparks_[next_];
    next_ = (next_ + 1) % kMaxSparks;
    const float a = kTwoPi * (i + random01() * 0.5f) / count;
    const float v = speed * (0.75f + 0.35f * random01());
    s.x = x;
    s.y = y;
    s.vx = std::cos(a) * v;
    s.vy = std::sin(a) * v;
    s.life = kLife * (0.8f + 0.2f * random01());
    s.hue = hue + 0.06f * random01();
  }
  sinceBurst_ = 0.0f;
}

void FireworksPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float accent = enhanced && frame.gentleEffects ? .34f : 1.f;
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  sinceBurst_ += dt;

  if (beat_.beat() || sinceBurst_ > kQuietBurst) {
    // Somewhere in the upper middle of the face, in units of the radius.
    const float a = random01() * kTwoPi;
    const float d = 0.45f * std::sqrt(random01());
    const float x = cx_ + radius_ * d * std::cos(a);
    const float y = cy_ + radius_ * (d * std::sin(a) - 0.15f);
    const float hue = random01();
    const float loud = enhanced ? .84f : (beat_.beat() ? .7f + .5f * beat_.energy() : .6f);
    burst(x, y, hue, radius_ * 0.9f * loud, 70);
    flashHue_ = hue;
    if (beat_.beat() && beat_.count() % 4 == 0) burst(x, y, hue + 0.5f, radius_ * 0.5f * loud, 40);
  }

  // The sky lights up for a moment with each burst.
  const float flash = std::exp(-sinceBurst_ / 0.08f);
  canvas.fillScreen(enhanced ? TFT_BLACK : fx::hsv565(flashHue_, .8f, .22f * flash));

  // The sky twinkles with the high hats.
  const int twinkles = static_cast<int>(beat_.high() * 14.f * accent);
  for (int i = 0; i < twinkles; ++i) {
    const float a = random01() * kTwoPi;
    const float d = radius_ * std::sqrt(random01());
    canvas.fillCircle(static_cast<int>(cx_ + d * std::cos(a)), static_cast<int>(cy_ + d * std::sin(a)), 1,
                      fx::hsv565(random01(), 0.3f, 0.8f));
  }

  const float drag = std::exp(-kDrag * dt);
  const float limit = radius_ * radius_;
  for (Spark& s : sparks_) {
    if (s.life <= 0.0f) continue;
    s.life -= dt;
    s.vx *= drag;
    s.vy = s.vy * drag + kGravity * radius_ * dt;
    s.x += s.vx * dt;
    s.y += s.vy * dt;
    const float dx = s.x - cx_, dy = s.y - cy_;
    if (s.life <= 0.0f || dx * dx + dy * dy > limit) {
      s.life = 0.0f;
      continue;
    }
    const float left = s.life / kLife;  // 1 new, 0 burnt out
    const uint16_t colour = fx::hsv565(s.hue, 1.0f - 0.7f * left * left, 0.45f + 0.55f * left);
    if (enhanced) {
      const float vx = s.vx * kTrail, vy = s.vy * kTrail;
      const float gravityBend = radius_ * .75f * kGravity * kTrail * kTrail;
      for (int tail = 4; tail > 0; --tail) {
        const float u = tail / 4.f, v = (tail - 1.f) / 4.f;
        canvas.drawWideLine(s.x - vx * u, s.y - vy * u + gravityBend * u * u,
                            s.x - vx * v, s.y - vy * v + gravityBend * v * v,
                            1.1f + 1.9f * left * (1.f - v),
                            fx::hsv565(s.hue, .62f + .28f * u,
                                       left * (.25f + .65f * (1.f - u)) * (.6f + .4f * accent)));
      }
    } else {
      canvas.drawWideLine(s.x, s.y, s.x - s.vx * kTrail, s.y - s.vy * kTrail, 1.2f + 2.6f * left, colour);
    }
    if (left > .5f) canvas.fillSmoothCircle(s.x, s.y, (enhanced ? 2.4f : 3.5f) * left, TFT_WHITE);
  }
}
