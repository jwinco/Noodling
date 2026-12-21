#pragma once

#include "fx/beat.h"
#include "fx/jar.h"
#include "fx/shake.h"
#include "patterns/Pattern.h"

// Firefly Jar (124, update 53): a glass jar of fireflies on black. Each one
// wanders and flashes on its own; the music pulls their flashes into step,
// so over a few bars the whole jar flashes on every other kick, and drifts
// back to twinkling when it stops. Shake the watch and they scatter and lose
// the beat, then find it again. Their colour changes every 16 kicks.
class FireflyJarPattern : public Pattern {
 public:
  const char* name() const override { return "Firefly Jar"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  fx::Jar jar_;
  float hue_ = 0.14f;
  float hueTarget_ = 0.14f;
  int colour_ = 0;
  uint32_t seed_ = 11;
};
