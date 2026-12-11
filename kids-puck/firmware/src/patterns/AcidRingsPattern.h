#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Ripples from three drifting centres, laid over each other and cut into
// bands of colour, like an oil-wheel light show. The ripples flow steadily;
// each beat brightens them and nudges them outward, every 4 beats light and
// dark swap, and every 16 a new palette washes in.
class AcidRingsPattern : public Pattern {
 public:
  const char* name() const override { return "Rainbow Rings"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float flow_ = 0.0f;  // how far the ripples have travelled
  float hue_ = 0.0f;
  float shift_ = 0.0f;        // the palette's step, easing toward shiftTarget_
  float shiftTarget_ = 0.0f;  // moves on every 16 beats
};
