// New Year's Eve (update 21): a countdown to midnight from whatever the time
// is now, the last ten seconds big, then fireworks, the new year and a
// midnight kiss. Every Puck with its clock set does the last ten seconds
// and the first minute together over any screen (the "New Year" feature);
// this app keeps celebrating for the first hour. Tap to practise.
#pragma once

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

class NewYearPattern : public Pattern {
 public:
  const char* name() const override { return "New Year"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawCountdown(M5Canvas& c, const FrameInfo& frame, int64_t left, int year, float pulse);
  fx::BeatTracker beat_;
  os::Touches touches_;
  float time_ = 0.0f;
  float practice_ = -1.0f;  // seconds into a practice run, or -1
};
