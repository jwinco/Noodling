#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Flying down a neon tunnel: polygon rings rush out of the middle, twisting
// and changing colour with depth. Each beat lifts the speed a little, flashes
// the rings and lights the far end; every eight beats a new ring shape
// sweeps out from the far end to the near rings.
class WarpTunnelPattern : public Pattern {
 public:
  const char* name() const override { return "Warp Tunnel"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float travel_ = 0.0f;  // how far down the tunnel, in ring spacings
  float twist_ = 0.0f;   // turns of the whole tunnel
  float hue_ = 0.0f;
  int sides_ = 6;        // the rings' shape now
  int oldSides_ = 6;     // and before, still on the nearer rings while the new one sweeps out
  float since_ = 10.0f;  // seconds since the shape changed
};
