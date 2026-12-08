#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Set times: the clock, who is on now and who is up next, with a countdown
// ring round the edge that fills toward the next set and glows on the beat.
// The schedule and the time come from the phone page.
class SetTimesPattern : public Pattern {
 public:
  const char* name() const override { return "Set Times"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float chase_ = 0.0f;
};
