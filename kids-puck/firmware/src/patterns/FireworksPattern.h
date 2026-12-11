#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// A firework bursts on every beat, in a new colour and place, with a
// double ring every fourth beat. Sparks fly out, fall and fade with trails,
// and the high hats make the sky twinkle. Quiet music still gets the odd
// rocket.
class FireworksPattern : public Pattern {
 public:
  const char* name() const override { return "Beat Fireworks"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  static constexpr int kMaxSparks = 420;
  struct Spark {
    float x, y, vx, vy, life, hue;
  };
  void burst(float x, float y, float hue, float speed, int count);
  float random01();

  Spark sparks_[kMaxSparks];
  int next_ = 0;            // where the next spark goes, oldest first
  float sinceBurst_ = 0.0f;  // seconds
  uint32_t seed_ = 1;
  float flashHue_ = 0.0f;
  float cx_ = 0.0f, cy_ = 0.0f, radius_ = 1.0f;
};
