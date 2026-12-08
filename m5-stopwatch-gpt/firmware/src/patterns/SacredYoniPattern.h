#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// The vesica piscis, the almond where two circles meet, held in a lotus:
// sacred geometry's symbol of the yoni and of creation. Nested folds of
// rose and crimson glow within it, opening in a wave on every beat as
// golden rays stream out.
class SacredYoniPattern : public Pattern {
 public:
  const char* name() const override { return "Sacred Yoni"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float turn_ = 0.0f;  // radians the lotus has turned
};
