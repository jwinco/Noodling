#pragma once

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Follow the Leader: tap LEAD and every crew watch in range with "Follow the
// leader" on (Settings, Features) switches to whatever you pick, as you pick
// it, until you tap again. Shows who is leading and who is following, the
// names bobbing on the beat. Following stops on a watch whose owner changes
// pattern by hand, until the leader leads again or they tap FOLLOW here.
class LeaderPattern : public Pattern {
 public:
  const char* name() const override { return "Follow the Leader"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  float time_ = 0.0f;
};
