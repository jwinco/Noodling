#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Glowing beads on spiral arms whirl round the middle. A wave of light
// runs out along the arms on every beat while the spin stays steady; every
// sixteen beats it slows and eases round to turn the other way.
class SpiralVortexPattern : public Pattern {
 public:
  const char* name() const override { return "Spiral Vortex"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float spin_ = 0.0f;  // radians
  float direction_ = 1.0f;  // 1 one way, -1 the other, easing between
  float hue_ = 0.0f;
};
