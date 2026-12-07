#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// The Triple Goddess: a waxing crescent, the full moon and a waning
// crescent, in a night sky. The full moon glows and sends out a ripple of
// moonlight on every beat; the stars twinkle with the high notes, and every
// eight beats the moonlight takes on another tint.
class TripleMoonPattern : public Pattern {
 public:
  const char* name() const override { return "Triple Moon"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  static constexpr int kStars = 70;
  static constexpr int kRipples = 5;
  struct Star {
    float x, y, size, rate, phase;
  };
  Star stars_[kStars];
  float tintHue_ = 0.0f, tintSaturation_ = 0.0f;  // as shown, easing toward the next tint
  float ripple_[kRipples];  // seconds since each ripple left the moon; < 0 unused
  int nextRipple_ = 0;
};
