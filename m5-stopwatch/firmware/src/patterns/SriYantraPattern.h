#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// The Sri Yantra of tantra: five downward triangles, Shakti and the yoni,
// interlocking with four upward ones, Shiva, round the bindu, inside rings
// of lotus petals. Each beat lights the next triangle in turn, and the
// lotus rings turn with the music.
class SriYantraPattern : public Pattern {
 public:
  const char* name() const override { return "Sri Yantra"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float turn_ = 0.0f;  // radians the lotus rings have turned
};
