#pragma once

#include <cstdint>

#include "fx/sway.h"
#include "patterns/Pattern.h"

// Holiday (update 42): quiet, realistic pieces for a work party or a family
// dinner, painted pixel by pixel. At the owner's request these do NOT react
// to the beat (like the Clock, Breathe and Meditate): they drift slowly on
// their own and sway a little when the watch moves.

// A sprig of holly: four waxy, spiny leaves and a cluster of glossy berries.
// The light drifts slowly so the shine slides across the leaves; a berry
// twinkles now and then.
class HollyPattern : public Pattern {
 public:
  static constexpr int kTable = 256;
  const char* name() const override { return "Holly"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::Sway sway_;
  float time_ = 0.0f;
  float envelope_[kTable] = {};
};

// A cream pillar candle: a flickering flame that stays upright when the
// watch tilts and trails when it moves, warm light glowing through the wax,
// a glossy pool of melted wax, and now and then a new drip running down.
class CandlePattern : public Pattern {
 public:
  CandlePattern();
  const char* name() const override { return "Candle"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  struct Drip {
    float u = 0.0f;       // across the candle, -1 to 1
    float width = 10.0f;  // pixels
    float length = 0.0f, target = 0.0f;
  };
  static constexpr int kDrips = 4;

  void newDrip(int slot, bool grown);
  uint32_t rand();
  // The wax body changes only as drips grow, so it is kept here, painted
  // at full light, and a few rows are repainted each frame (update 54: the
  // whole body every frame was far too slow on the watch).
  void paintBodyRows(int from, int to, int width, int height);

  static constexpr int kCacheW = 160, kCacheH = 270;
  uint16_t body_[kCacheW * kCacheH] = {};  // RGB565, 0 = nothing here
  int bodyX0_ = 0, bodyY0_ = 0, bodyW_ = 0, bodyH_ = 0, nextRow_ = 0;

  fx::Sway sway_;
  Drip drips_[kDrips];
  float time_ = 0.0f;
  float nextDrip_ = 14.0f;
  float gust_ = 0.0f, nextGust_ = 6.0f;
  uint32_t seed_ = 0x4a11u;
};
