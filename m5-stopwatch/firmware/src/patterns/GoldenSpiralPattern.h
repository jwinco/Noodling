#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// Seeds packed in the Fibonacci spiral of a sunflower's head, nature's
// golden angle at work. A wave of light ripples out through the seeds on
// every beat and the head turns slowly; every sixteen beats it becomes
// another flower.
class GoldenSpiralPattern : public Pattern {
 public:
  const char* name() const override { return "Golden Spiral"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float spin_ = 0.0f;  // radians
  // The flower's colours as shown, easing toward the next flower's.
  float heart_ = 0.0f, rim_ = 0.0f, saturation_ = 0.0f;
};
