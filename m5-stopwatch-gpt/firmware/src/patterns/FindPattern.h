#pragma once

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Find: hot and cold to one crew member's watch, from how strong its radio
// signal is. Walk around: the dial warms up as you get closer. Tap the left
// or right of the screen to pick who; tap SHOUT to make their watch strobe
// bright colours for 30 seconds, so it's easy to spot (a dropped one in the
// dust, or a friend in the crowd). Anyone asking for help, or whose watch has
// fallen, comes first and is marked.
//
// The radio can tell how near, not which way. The dial glows on the beat.
class FindPattern : public Pattern {
 public:
  const char* name() const override { return "Find"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  int pick_ = 0;
  float shown_ = 0.0f;      // the dial's needle, eased
  float history_[8] = {};   // the signal every half second, for warmer and colder
  float sample_ = 0.0f;
  float shouted_ = 10.0f;
};
