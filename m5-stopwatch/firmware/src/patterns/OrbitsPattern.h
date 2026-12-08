#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Rings of dots orbiting the centre. Shows drawing with shape primitives.
// On the beat the dots swell and brighten; the turn stays steady.
class OrbitsPattern : public Pattern {
 public:
  const char* name() const override { return "Orbits"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float t_ = 0.0f;  // seconds since the pattern started
};
