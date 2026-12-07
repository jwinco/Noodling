#pragma once

#include "patterns/BananaPattern.h"

// The secret: press B B A A B A anywhere in the menus or on the clock. The
// Banana show with bananas raining down, and MEGA BANANA flashing on the
// beat. It is in no menu; A or B goes back to the clock.
class MegaBananaPattern : public Pattern {
 public:
  const char* name() const override { return "Mega Banana"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kDrops = 18;
  struct Drop {
    float x, y, speed, turn, spin;
  };
  BananaPattern banana_;
  fx::BeatTracker beat_;
  Drop drops_[kDrops] = {};
  uint32_t seed_ = 7;
  int width_ = 466, height_ = 466;
};
