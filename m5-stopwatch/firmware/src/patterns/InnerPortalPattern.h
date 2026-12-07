#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// A tunnel of nested almond folds in deep reds, roses and violets, flowing
// endlessly inward toward a glowing heart, framed by a ring of lotus petals
// turning slowly behind them, with sparkles drifting into the portal. Each
// beat brightens the folds, petals and sparkles and widens the heart, with
// only a gentle lift in the flow.
class InnerPortalPattern : public Pattern {
 public:
  const char* name() const override { return "Inner Portal"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float travel_ = 0.0f;  // how far in, in folds
  float hue_ = 0.0f;
  float turn_ = 0.0f;   // radians the lotus behind has turned
  float drift_ = 0.0f;  // how far the sparkles have drifted in
};
