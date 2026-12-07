#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// The Flower of Life with a six-pointed star inside, turning in opposite
// directions and breathing with the bass. Each beat swaps the colours for
// their opposites and lights the next dot in a ring that chases round.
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
};
