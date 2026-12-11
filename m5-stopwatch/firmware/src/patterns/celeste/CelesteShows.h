#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// The Dragon Piggy series (update 45), for the owner's friend Celeste: two
// badges and the piggy herself, all on the beat, on black. Original
// drawings made from plain shapes. In every full build (B14, TAP and
// Molly's), not the visualizers build.

// Team Celeste (114): a round embroidered patch. Its stitched rim lights
// in a chase that jumps on each kick, a gold star swells on the beat with
// rays bursting behind it, and a ribbon across it reads CELESTE. New
// colours ease in every 16 beats.
class TeamCelestePattern : public Pattern {
 public:
  const char* name() const override { return "Team Celeste"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float turn_ = 0.0f;   // the rim and star turn slowly, always at one speed
  float chase_ = 0.0f;  // the lit stitch
  float hue_ = 0.85f;
  float time_ = 0.0f;
};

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

// Dance Commander (116): a military medal. A striped ribbon hangs it, an
// eight-pointed star swings gently (always at one speed), a glint runs round
// its points on each kick, and the wearer is promoted every 16 beats from
// Cadet to Dance Commander (fx/badge.h): stars on the medal and chevrons on
// the ribbon count up, the rank shows in the middle, and confetti flies at
// each promotion.
class DanceCommanderPattern : public Pattern {
 public:
  const char* name() const override { return "Dance Commander"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kConfetti = 60;
  struct Bit {
    float x, y, vx, vy, life, hue;
  };

  fx::BeatTracker beat_;
  Bit confetti_[kConfetti] = {};
  float time_ = 0.0f;
  float glint_ = 0.0f;   // where the glint is round the star, in points
  float promoted_ = 0.0f;  // seconds since the last promotion
  int rank_ = 0;
  uint32_t seed_ = 7;
};
