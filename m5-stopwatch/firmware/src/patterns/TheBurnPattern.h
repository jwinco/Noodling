#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Burn night on the playa: a neon effigy with its arms raised stands on its
// base under the stars while fire grows around it. Each beat makes the
// flames leap and the embers glow, and the fire builds beat by beat until
// the effigy turns from neon blue to burning orange and fireworks burst
// behind it; then it settles and builds again. Inspired by the burn, not a
// copy of anyone's logo.
class TheBurnPattern : public Pattern {
 public:
  const char* name() const override { return "The Burn"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float burn_ = 0.0f;        // how big the fire is, 0 to 1, easing toward burnTarget_
  float burnTarget_ = 0.0f;  // climbs with each beat; back down after the climax
  float sinceBurst_ = 10.0f; // seconds since the climax's fireworks
  float rise_ = 0.0f;        // how far the embers have risen
  float burstHue_ = 0.0f;
};
