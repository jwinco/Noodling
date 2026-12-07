#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// A club laser show: fans of beams sweep across the face. Beats flash the
// beams white-hot and throb the haze behind them, and every four beats the
// lasers switch to another rig: from below, from above, crossing, or a
// spinning star.
class LaserFanPattern : public Pattern {
 public:
  const char* name() const override { return "Laser Fan"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float sweep_ = 0.0f;  // radians
  float hue_ = 0.0f;
};
