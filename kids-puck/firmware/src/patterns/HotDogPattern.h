#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// A hot dog in its bun, with little hot dogs orbiting it inside a turning
// ring of picnic-tablecloth checks. Each beat it hops, steam puffs up, and a
// squiggle of topping draws a little further along it; every 16 beats a new
// topping: mustard, ketchup, relish, then everything.
class HotDogPattern : public Pattern {
 public:
  const char* name() const override { return "Hot Dog"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float turn_ = 0.0f;     // radians the tablecloth ring has turned
  float orbit_ = 0.0f;    // radians the little hot dogs have travelled
  float squiggle_ = 0.0f; // how much topping is on, 0 to 1, easing toward the beat count
};
