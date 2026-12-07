#pragma once

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Mood Ring: tap the colour wheel round the edge to pick your mood colour;
// the crew sees it. Each friend's mood is a dot inside the wheel with their
// name, and the middle glows the crew's mood blended together: a strong
// colour when the crew agrees, a pale one when moods are all over. Tap the
// middle to clear yours. Everything throbs on the beat.
class MoodRingPattern : public Pattern {
 public:
  const char* name() const override { return "Mood Ring"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  float time_ = 0.0f;
};
