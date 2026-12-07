#pragma once

#include "fx/beat.h"
#include "fx/shake.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Lighter: hold it up. The flame always burns upward, whichever way the watch
// is tilted, and trails behind when it is waved, swaying back like a real
// one. It flares and throws sparks on the beat, gutters when shaken, and a
// tap snaps it off and on. Each crew member with their Lighter up makes it
// burn taller (the Swarm's "Lighters up" opens it on every crew watch).
class LighterPattern : public Pattern {
 public:
  const char* name() const override { return "Lighter"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void spark(float x, float y, float ux, float uy, int count);

  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  os::Touches touches_;
  float time_ = 0.0f;
  float base_ = 0.0f;              // the flame's angle at the wick, 0 straight up the screen
  float tip_ = 0.0f, tipSpeed_ = 0.0f;  // its tip, which swings behind
  float lit_ = 1.0f;               // 0 out, 1 burning
  bool on_ = true;
  uint32_t seed_ = 1;

  struct Spark {
    float x = 0, y = 0, vx = 0, vy = 0, life = 0;
  };
  static constexpr int kSparks = 48;
  Spark sparks_[kSparks];
};
