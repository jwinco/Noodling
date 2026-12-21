#pragma once

#include "fx/beat.h"
#include "fx/koi.h"
#include "patterns/Pattern.h"

// Koi Pond (125, update 53): four koi circling a dark pond under three lily
// pads. They swim at a steady pace in slow curves, their bodies bending
// through the turns. Every kick drops a ripple on the water, flicks their
// tails and lifts their glow; the ripples' colour moves on every eight
// beats. Touch the water and they come to your finger, with a ripple there.
class KoiPondPattern : public Pattern {
 public:
  const char* name() const override { return "Koi Pond"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kRipples = 10;
  struct Ripple {
    float x = 0.0f, y = 0.0f, age = 0.0f;
    bool alive = false;
  };

  void addRipple(float x, float y);
  void drawKoi(M5Canvas& canvas, const fx::Koi& koi, int which, float cx, float cy, float r);
  uint32_t rand();
  float rand01() { return (rand() & 0xffffff) / 16777216.0f; }

  fx::BeatTracker beat_;
  fx::Pond pond_;
  Ripple ripples_[kRipples];
  float flick_ = 0.0f;
  float rippleHue_ = 0.48f;
  float rippleTarget_ = 0.48f;
  float touchRipple_ = 0.0f;
  uint32_t seed_ = 23;
};
