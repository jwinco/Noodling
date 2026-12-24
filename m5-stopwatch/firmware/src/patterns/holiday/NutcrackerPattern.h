#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Nutcracker Badge (135, update 66; the owner: "well rendered and life
// like"): a wooden nutcracker soldier in a gold badge. The picture is a 3D
// render, lit like a studio photo (m5-stopwatch/art/nutcracker/), so the
// lacquer, gold and beard look real. The watch brings it to life:
//  - his jaw cracks down on every kick (and now and then in quiet music),
//  - his painted eyes glance from side to side,
//  - a glint runs steadily round the gold rim, brighter on the beat, and
//    the star on his hat flashes every fourth beat,
//  - snow falls behind him, brighter on the beat.
// A tap makes him chomp and look your way.
class NutcrackerPattern : public Pattern {
 public:
  const char* name() const override { return "Nutcracker Badge"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kFlakes = 44;
  struct Flake {
    float x = 0.0f, y = 0.0f, speed = 20.0f, size = 1.5f, phase = 0.0f;
  };

  static bool load();
  void chomp();
  void newFlake(Flake& f, bool anywhere);
  uint32_t rand();
  float rand01() { return (rand() & 0xffffff) / 16777216.0f; }

  fx::BeatTracker beat_;
  os::Touches touches_;
  Flake flakes_[kFlakes];
  float time_ = 0.0f;
  float chompAge_ = 9.0f;     // seconds since the jaw started to drop
  float sinceBeat_ = 9.0f;
  float nextIdleChomp_ = 3.0f;
  float gaze_ = 0.0f, gazeTarget_ = 0.0f, nextGlance_ = 2.0f;
  float starFlash_ = 0.0f;
  uint32_t seed_ = 0x6e75u;
};
