#pragma once

#include "fx/beat.h"
#include "patterns/NamePattern.h"

// Hello My Name Is (129, update 54): the classic name tag sticker with your
// name written on it, on black. It hops on the kick, the ink glows, little
// doodles get drawn round the name, and the sticker's colour changes every
// 16 kicks (red, blue, green, purple, orange). Holding a finger on it opens
// the name screen (update 71), as on every Name pattern.
class HelloNamePattern : public NamePattern {
 public:
  const char* name() const override { return "Hello My Name Is"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float time_ = 0.0f;
  float sinceBeat_ = 10.0f, sinceTick_ = 0.0f;
  uint32_t ticks_ = 0;
  float hue_ = 0.0f, hueTarget_ = 0.0f;
};
