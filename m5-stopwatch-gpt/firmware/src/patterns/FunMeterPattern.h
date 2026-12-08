#pragma once

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Fun Meter: how much fun you're having, 1 to 10, for the crew to see. Turn
// the dial round with a finger, or tap the left or right side to go down or
// up one. It runs from cool blue at 1 to hot red at 10, and pulses on the
// beat. At 10, dance hard enough for a few seconds and it cracks open to 11.
// The level goes out to the crew on their Crew screens.
class FunMeterPattern : public Pattern {
 public:
  const char* name() const override { return "Fun Meter"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kSparks = 40;
  struct Spark {
    float x, y, vx, vy, life, hue;
  };
  void burst(float cx, float cy, float R);

  fx::BeatTracker beat_;
  os::Touches touches_;
  int level_ = 5;
  float shown_ = 5.0f;     // the needle, easing toward the level
  float hard_ = 0.0f;      // seconds of hard dancing at 10
  float eleven_ = 0.0f;    // seconds since it went to 11
  bool dragging_ = false;
  Spark sparks_[kSparks] = {};
  uint32_t seed_ = 1;
};
