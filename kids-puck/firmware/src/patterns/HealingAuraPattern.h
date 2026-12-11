#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// A soft, breathing aura of layered colour, its edges rippling like a
// flame. Touch the screen and the aura gathers under the finger with motes
// of light flowing in, as in healing touch; let go and it settles back to
// the middle. Each beat makes it swell and shimmer.
class HealingAuraPattern : public Pattern {
 public:
  const char* name() const override { return "Healing Aura"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  static constexpr int kMotes = 48;
  struct Mote {
    float angle, distance, speed;
  };
  float random01();

  Mote motes_[kMotes];
  float cx_ = 0.0f, cy_ = 0.0f;  // the aura's heart
  float hue_ = 0.0f;
  uint32_t seed_ = 11;
};
