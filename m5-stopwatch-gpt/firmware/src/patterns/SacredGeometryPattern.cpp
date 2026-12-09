#include "patterns/SacredGeometryPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr int kChaseDots = 24;

// A circle outline `thick` pixels wide.
void ring(M5Canvas& canvas, float x, float y, float r, int thick, uint16_t colour) {
  for (int i = 0; i < thick; ++i) canvas.drawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(r) - i, colour);
}

// A triangle outline, its corners `r` from (x, y), one of them at `angle`.
void triangle(M5Canvas& canvas, float x, float y, float r, float angle, float thick, uint16_t colour) {
  float px = x + r * std::cos(angle), py = y + r * std::sin(angle);
  for (int k = 1; k <= 3; ++k) {
    const float a = angle + kTwoPi * k / 3.0f;
    const float nx = x + r * std::cos(a), ny = y + r * std::sin(a);
    canvas.drawWideLine(px, py, nx, ny, thick, colour);
    px = nx;
    py = ny;
  }
}

}  // namespace

void SacredGeometryPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  spin_ = 0.0f;
  hue_ = 0.0f;
  flip_ = 0.0f;
}

void SacredGeometryPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  spin_ += frame.dt * 0.3f;  // a steady turn: the beat makes it breathe instead
  if (spin_ > kTwoPi) spin_ -= kTwoPi;
  hue_ += frame.dt * 0.03f;
  if (hue_ > 1.0f) hue_ -= 1.0f;
  // Every 8 beats the colours wash round to their opposites. The star alone
  // flips on every beat, so one thing hits hard and the rest stays calm.
  easing::toward(flip_, (beat_.count() / 8) % 2 ? 0.5f : 0.0f, frame.dt, 0.5f);
  const float hue = hue_ + flip_;
  const float starHue = hue + (enhanced ? .12f : ((beat_.count() % 2) ? 0.f : .5f));

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = (cx < cy ? cx : cy) * 0.96f;
  const float breathe = 1.0f + 0.08f * beat_.bass() + 0.1f * pulse;

  canvas.fillScreen(TFT_BLACK);

  // The Flower of Life: a circle with six more round it, each through the
  // middle, inside a bounding circle.
  const float r = radius * 0.29f * breathe;
  const uint16_t petal = fx::hsv565(hue, 0.8f, 0.55f + 0.45f * pulse);
  ring(canvas, cx, cy, r, 3, petal);
  for (int i = 0; i < 6; ++i) {
    const float a = spin_ + kTwoPi * i / 6.0f;
    ring(canvas, cx + r * std::cos(a), cy + r * std::sin(a), r, 3, fx::hsv565(hue + i * 0.04f, 0.8f, 0.55f + 0.45f * pulse));
  }
  if (enhanced) {
    for (int i = 0; i < 12; ++i) {
      const float a = kTwoPi * i / 12.f - spin_ * .65f;
      const float next = a + kTwoPi / 12.f;
      const float red = r * (1.72f + .056f * std::sin(a * 6.f + spin_));
      const float x = cx + red * std::cos(a), y = cy + red * std::sin(a);
      const float nx = cx + red * std::cos(next), ny = cy + red * std::sin(next);
      canvas.drawWideLine(x, y, nx, ny, 1.4f, fx::hsv565(hue + .25f, .55f, .53f + .22f * pulse));
      canvas.fillSmoothCircle(x, y, 2.6f + 1.5f * pulse, fx::hsv565(hue + .20f, .34f, .70f));
    }
  } else {
    ring(canvas, cx, cy, r * 2.f + 3.f, 4, fx::hsv565(hue + .25f, .9f, .8f));
  }

  // The star: two triangles turning against the flower.
  const float star = r * 1.9f;
  triangle(canvas, cx, cy, star, -spin_ * 1.5f, 3.0f + 3.0f * pulse, fx::hsv565(starHue, 0.9f, 1.0f));
  triangle(canvas, cx, cy, star, -spin_ * 1.5f + kTwoPi / 6.0f, 3.0f + 3.0f * pulse,
           fx::hsv565(starHue + 0.1f, 0.9f, 1.0f));
  canvas.fillSmoothCircle(cx, cy, 5.0f + 14.0f * pulse, fx::hsv565(starHue, 0.2f, 1.0f));

  // A ring of dots that chase round, one step a beat, with a fading tail.
  const int head = static_cast<int>(beat_.count() % kChaseDots);
  const float outer = radius * (enhanced ? .72f : .9f);
  for (int d = 0; d < kChaseDots; ++d) {
    const int behind = (head - d + kChaseDots) % kChaseDots;
    const float glow = behind < 6 ? 1.0f - behind / 6.0f : 0.0f;
    const float a = kTwoPi * d / kChaseDots - spin_ * 0.3f;
    canvas.fillSmoothCircle(cx + outer * std::cos(a), cy + outer * std::sin(a), 3.0f + 6.0f * glow,
                            fx::hsv565(hue + 0.25f + d * 0.02f, 0.9f - 0.5f * glow, 0.3f + 0.7f * glow));
  }
}
