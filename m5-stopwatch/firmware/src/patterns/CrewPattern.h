#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Find my crew: a radar showing the friends whose watches are near, by name,
// closer to the middle the stronger their signal. The radio can tell how near
// but not which way, so each friend keeps their own spot round the dial.
// The rings pulse on the beat while the sweep turns steadily.
//
// Tap the top of the screen to call the crew: their watches flash your name.
// Tap the bottom to turn crew sync on or off: with it on, changing pattern
// changes it on every crew watch that has sync on too.
class CrewPattern : public Pattern {
 public:
  const char* name() const override { return "Crew"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float sweep_ = 0.0f;
  bool wasDown_ = false;
  float sinceCall_ = 10.0f;
};
