#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// A kaleidoscope flower: three rings of petals turning against each other.
// The petals swell and the flower kicks round on every beat, the colours
// step, and every eight beats it grows a different number of petals.
class MandalaPattern : public Pattern {
 public:
  const char* name() const override { return "Mandala"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float spin_ = 0.0f;  // turns
  float hue_ = 0.0f;
};
