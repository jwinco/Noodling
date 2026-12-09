#include "patterns/MegaBananaPattern.h"

#include <cmath>

#include "os/AppKit.h"
#include "patterns/shapes.h"

namespace {

float rnd(uint32_t& s) {
  s = s * 1664525u + 1013904223u;
  return static_cast<float>(s >> 8) / 16777216.0f;
}

// A little banana: a curved yellow crescent with a brown tip.
void smallBanana(M5Canvas& c, float x, float y, float r, float turn) {
  const uint16_t yellow = os::hsv(0.14f, 0.95f, 1.0f);
  for (int i = 0; i < 7; ++i) {
    const float a = turn - 0.9f + 1.8f * i / 6.0f;
    const float w = r * (0.18f + 0.14f * std::sin(shapes::kPi * i / 6.0f));
    c.fillSmoothCircle(x + r * std::cos(a), y + r * std::sin(a), w, yellow);
  }
  c.fillSmoothCircle(x + r * std::cos(turn + 0.95f), y + r * std::sin(turn + 0.95f), r * 0.1f,
                     os::hsv(0.07f, 0.8f, 0.4f));
}

}  // namespace

void MegaBananaPattern::begin(int width, int height) {
  width_ = width;
  height_ = height;
  banana_.begin(width, height);
  beat_.reset();
  for (Drop& d : drops_) {
    d = {rnd(seed_) * width, -rnd(seed_) * height, 0.3f + 0.5f * rnd(seed_), rnd(seed_) * 6.28f,
         rnd(seed_) * 4.0f - 2.0f};
  }
}

void MegaBananaPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  banana_.render(canvas, frame);
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float R = width_ * 0.5f;
  for (Drop& d : drops_) {
    d.y += d.speed * R * frame.dt * (enhanced ? 1.f : 1.f + .6f * pulse);
    d.turn += d.spin * frame.dt;
    if (d.y > height_ + R * 0.2f) {
      d.y = -R * 0.2f;
      d.x = rnd(seed_) * width_;
    }
    smallBanana(canvas, d.x, d.y, R * (.09f + (enhanced ? .009f * pulse : 0.f)), d.turn);
  }
  const float t = frame.timeMs * 0.001f;
  canvas.setFont(&fonts::FreeSansBold18pt7b);
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1.0f + 0.3f * pulse);
  canvas.setTextColor(TFT_BLACK);
  canvas.drawString("MEGA BANANA", static_cast<int>(R) + 3, static_cast<int>(height_ * 0.18f) + 3);
  canvas.setTextColor(os::hsv(t * 0.5f, 0.9f, 1.0f));
  canvas.drawString("MEGA BANANA", static_cast<int>(R), static_cast<int>(height_ * 0.18f));
  canvas.setTextSize(1);
}
