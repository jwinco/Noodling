#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Fireflies: a meadow at night. Your firefly glows in the middle on its own
// clock (fx::FireflyClock, kept by Party), each crew member's watch showing
// Fireflies too glows around it on theirs, and every clock is nudged toward
// the others' blinks, so in half a minute the whole crew blinks as one, as
// real fireflies do. A meter says how in sync you are. The grass sways and
// little fireflies spark on each beat.
class FirefliesPattern : public Pattern {
 public:
  const char* name() const override { return "Fireflies"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawFly(M5Canvas& canvas, float x, float y, float glow, float size, bool gallery);

  fx::BeatTracker beat_;
  float time_ = 0.0f;
  float sync_ = 0.0f;  // the meter, smoothed
};
