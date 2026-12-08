#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly, after a card she loves (the Bardo, the in-between).
// A great eye of watercolour light, blue at the rim through green to gold
// round a dark mirrored pupil, fine black fibres raying out from it, and a
// ring of skulls turning slowly round it. Each beat the pupil swells a
// little, the dark corona round it reaches out, and a wave of light runs
// round the skulls, lighting their eyes. Every sixteen beats the iris's
// colours drift on.
class BardoPattern : public Pattern {
 public:
  const char* name() const override { return "Bardo"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawSkull(M5Canvas& c, float x, float y, float s, float angle, float lit) const;
  fx::BeatTracker beat_;
  float time_ = 0.0f;
  float hue_ = 0.0f;       // the iris's colour shift, easing toward its target
  float sinceBeat_ = 9.0f; // for the wave round the skulls
};
