#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// The Dragon Piggy series (update 45), for the owner's friend Celeste: the
// piggy herself, on the beat, on black, an original drawing made from plain
// shapes. (Update 46 took out the Team Celeste and Dance Commander badges,
// 114 and 116, to be redone from pictures; they are in git, commit d808738.) In every full build (B14, TAP and
// Molly's), not the visualizers build.

// Dragon Piggy (115): a round pink piglet with little horns and bat wings
// that flap steadily. She bounces on each kick and snorts puffs of fire
// that rise and fade; every fourth beat a bigger burst. Embers drift in
// quiet music, she blinks now and then, her spiky tail wags, and the fire
// changes colour every 16 beats (orange, blue, pink, green).
class DragonPiggyPattern : public Pattern {
 public:
  const char* name() const override { return "Dragon Piggy"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kPuffs = 90;
  static constexpr int kEmbers = 28;
  struct Puff {
    float x, y, vx, vy, life, size;
  };
  void snort(float cx, float cy, float R, int count, float strength);

  fx::BeatTracker beat_;
  Puff puffs_[kPuffs] = {};
  float embers_[kEmbers][3] = {};  // x, y (shares of the radius), phase
  float time_ = 0.0f;
  float palette_ = 0.0f;  // eased towards the current fire colour
  uint32_t seed_ = 1;
};
