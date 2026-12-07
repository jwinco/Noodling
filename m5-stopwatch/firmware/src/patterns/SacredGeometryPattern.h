#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// The Flower of Life with a six-pointed star inside, turning in opposite
// directions and breathing with the bass. Each beat flips the star to the
// opposite colour and lights the next dot in a ring that chases round; every
// 8 beats the whole flower washes round to its opposite colours.
class SacredGeometryPattern : public Pattern {
 public:
  const char* name() const override { return "Sacred Geometry"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float spin_ = 0.0f;  // radians
  float hue_ = 0.0f;
  float flip_ = 0.0f;  // 0 or 0.5 round the colour wheel, easing between
};
