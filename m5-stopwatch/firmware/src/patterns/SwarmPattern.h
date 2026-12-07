#pragma once

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Swarm: tap a cue and every crew watch in range does it at the same moment
// (fx/swarm.h): Pulse, Wave (a flash round the crew), Countdown (3, 2, 1 for
// the drop), Lighters up, Bees, and Colour (everyone glows the colour the
// button shows when it is tapped). The buttons glow on the beat.
//
// Friends' watches hear it while their crew radio is on: Crew sync or
// Crew messages on in Settings (the second is on unless turned off), and
// not Silent.
class SwarmPattern : public Pattern {
 public:
  const char* name() const override { return "Swarm Cues"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  float time_ = 0.0f;
  int sent_ = 0;          // the cue last tapped
  float sentAge_ = 10.0f;
};
