#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Constellation: you are the bright star in the middle and each crew member
// in range is a star around you, nearer and brighter the closer their watch
// is (the radio says how near, not which way, so each friend keeps their own
// spot in the sky). Lines join the crew into a constellation, the stars
// twinkle on the beat, and the sky turns slowly.
class ConstellationPattern : public Pattern {
 public:
  const char* name() const override { return "Constellation"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float time_ = 0.0f;
  float near_[16] = {};  // each member's distance on screen, smoothed
};
