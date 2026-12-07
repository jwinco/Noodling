#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Heartbeat: one heart for the whole crew. Each watch showing Heartbeat finds
// the music's tempo and tells the others; the big heart beats at the crew's
// average, a ring of small hearts shows each friend's, and the heart jumps on
// every kick it hears itself.
class HeartbeatPattern : public Pattern {
 public:
  const char* name() const override { return "Heartbeat"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float sinceBeat_ = 10.0f;
  float phase_ = 0.0f;  // through the crew's beat, 0 to 1
};
