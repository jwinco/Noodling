#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Flowing colour field built from summed sine waves. Shows per-cell drawing
// on a coarse grid, which keeps a full-screen field cheap on the device.
// Each beat brightens it; loud music lifts the flow a little.
class PlasmaPattern : public Pattern {
 public:
  const char* name() const override { return "Plasma"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float t_ = 0.0f;  // the flow's clock
};
