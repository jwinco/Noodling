#pragma once

#include "fx/beat.h"
#include "fx/shake.h"
#include "fx/snowglobe.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Snowman Globe (update 33): a snowman in a red scarf inside a glass globe.
// Shake the watch and the snow flies up and swirls, more the harder you
// shake; then it drifts down and piles up on the floor, on his hat and on
// his shoulders, slowly, like a real one. Tilt it and the pile slides to the
// low side. Tap the glass to stir it a little. His scarf streams in the
// swirl. On the beat the falling flakes glint, the little lights round his
// feet blink, and (since update 42) the snow gets a small knock, as in Snow
// Globe Rave. The snow's life is fx/snowglobe.h.
class SnowmanGlobePattern : public Pattern {
 public:
  const char* name() const override { return "Snowman Globe"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawFlakes(M5Canvas& c, bool front, float pulse);
  void drawPiles(M5Canvas& c);
  void drawFloor(M5Canvas& c, float pulse);
  void drawSnowman(M5Canvas& c, float pulse);

  fx::SnowGlobe globe_;
  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  os::Touches touches_;
  float time_ = 0.0f;
  int beats_ = 0;
  float scarf_ = 0.0f;      // the scarf tail's angle, radians from hanging
  float blinkAt_ = 3.0f;
  float wave_ = 0.0f;       // arm wave, 0 to 1 and back
  float waveAt_ = 8.0f;
  int size_ = 466;
  bool started_ = false;
};
