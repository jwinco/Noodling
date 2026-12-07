#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Flying down a neon tunnel: polygon rings rush out of the middle, twisting
// and changing colour with depth. Each beat surges the speed, flashes the
// rings and shifts the colours; every eight beats the rings change shape.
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
};
