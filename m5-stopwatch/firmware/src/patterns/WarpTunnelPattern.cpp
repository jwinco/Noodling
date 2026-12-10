#include "patterns/WarpTunnelPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/fastdraw.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr int kRings = 18;
// The rings' shape, changing every eight beats.
constexpr int kSides[] = {6, 4, 3, 8};
constexpr int kShapes = sizeof(kSides) / sizeof(kSides[0]);

}  // namespace

void WarpTunnelPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  travel_ = 0.0f;
  sides_ = oldSides_ = kSides[0];
  since_ = 10.0f;
  twist_ = 0.0f;
  hue_ = 0.0f;
}

void WarpTunnelPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  if (beat_.beat()) hue_ += 0.01f;  // a small nudge each beat (guide 2)

  // Rings per second: a steady cruise that lifts a little with the music,
  // up to about twice as fast on a beat but never a lurch.
  travel_ += frame.dt * 1.3f * (1.0f + 0.3f * beat_.energy() + 0.8f * pulse);
  travel_ -= std::floor(travel_);
  // Every eight beats the rings change shape, the new shape sweeping out
  // from the far end to the nearest rings over a second and a half.
  const int wanted = kSides[(beat_.count() / 8) % kShapes];
  if (wanted != sides_) {
    oldSides_ = sides_;
    sides_ = wanted;
    since_ = 0.0f;
  }
  since_ += frame.dt;
  const float sweep = 0.15f + 0.9f * easing::fade(since_, 1.5f);  // depth the new shape has reached
  twist_ += frame.dt * 0.08f;  // a steady twist: the beat drives the rush, not the spin
  twist_ -= std::floor(twist_);
  hue_ += frame.dt * 0.03f;

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float reach = (cx < cy ? cx : cy) * 1.45f;  // the nearest ring is off the screen
  canvas.fillScreen(TFT_BLACK);

  // Far rings first, so the near ones are drawn over them.
  for (int i = 0; i < kRings; ++i) {
    float s = (static_cast<float>(i) + travel_) / kRings;  // 0 far, 1 near
    const float radius = reach * s * s * s;
    const int ringSides = s < sweep ? sides_ : oldSides_;
    if (radius < 4.0f) continue;
    const float thick = 0.6f + 9.0f * s * s;
    const float angle = (twist_ + s * 0.35f) * kTwoPi;
    const float bright = (0.35f + 0.65f * s) * (0.6f + 0.4f * pulse);
    const uint16_t colour = fx::hsv565(hue_ + s * 0.7f, 0.9f - 0.5f * pulse * s, bright);

    float px = cx + radius * std::cos(angle);
    float py = cy + radius * std::sin(angle);
    for (int k = 1; k <= ringSides; ++k) {
      const float a = angle + kTwoPi * k / ringSides;
      const float x = cx + radius * std::cos(a);
      const float y = cy + radius * std::sin(a);
      fastdraw::wideLine(canvas, px, py, x, y, thick, colour);
      px = x;
      py = y;
    }
  }

  // The light at the end of the tunnel.
  const float glow = 6.0f + 26.0f * pulse + 10.0f * beat_.bass();
  fastdraw::circle(canvas, cx, cy, glow, fx::hsv565(hue_ + 0.5f, 0.4f, 1.0f));
  fastdraw::circle(canvas, cx, cy, glow * 0.5f, TFT_WHITE);
}
