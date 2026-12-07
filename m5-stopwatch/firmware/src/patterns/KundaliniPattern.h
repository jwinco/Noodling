#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// The seven chakras as lotuses up the spine, root to crown, with the two
// serpent channels winding round them. Energy rises one chakra each beat,
// lighting each in its colour, and bursts out of the crown at the top
// before starting again from the root. In quiet music it rises slowly on
// its own.
class KundaliniPattern : public Pattern {
 public:
  const char* name() const override { return "Kundalini"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  int stage_ = 0;            // the chakra the energy has reached; 7 is the crown burst
  float quiet_ = 0.0f;       // seconds since the energy last rose
  float flow_ = 0.0f;        // how far the light along the channels has travelled
  float turn_ = 0.0f;        // radians the lotuses have turned
};
