#pragma once

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Tally: four counters for the night - water, drinks, gifts given and gifts
// got. Tap a tile to add one, hold it to take one off. They reset 12 hours
// after the last change. If no water has been counted for an hour the watch
// reminds you to drink some. The tiles pulse on the beat.
class TallyPattern : public Pattern {
 public:
  const char* name() const override { return "Tally"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  float bump_[4] = {};
};
