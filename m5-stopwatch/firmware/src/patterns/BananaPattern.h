#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// A banana dances on a turning pop-art sunburst. Each beat it squashes and
// bounces, the rays flash, and it peels itself a little further, its peel
// flopping open in strips. Once it is fully peeled a fresh banana pops in.
class BananaPattern : public Pattern {
 public:
  const char* name() const override { return "Banana"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float turn_ = 0.0f;        // radians the sunburst has turned
  float peel_ = 0.0f;        // how far peeled, 0 to 1, easing toward peelTarget_
  float peelTarget_ = 0.0f;  // goes up a step each beat
  int beatsPeeled_ = 0;      // beats since this banana arrived
  float sincePop_ = 10.0f;   // seconds since a fresh banana popped in
};
