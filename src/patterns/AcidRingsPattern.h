#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Ripples from three drifting centres, laid over each other and cut into
// bands of colour, like an oil-wheel light show. Each beat punches the rings
// outward and steps the colours, and every other beat swaps light and dark.
class AcidRingsPattern : public Pattern {
 public:
  const char* name() const override { return "Acid Rings"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float flow_ = 0.0f;  // how far the ripples have travelled
  float hue_ = 0.0f;
};
