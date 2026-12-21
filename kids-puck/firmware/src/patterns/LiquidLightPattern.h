#pragma once

#include "fx/beat.h"
#include "fx/shake.h"
#include "fx/slosh.h"
#include "patterns/Pattern.h"

// Liquid Light (123, update 53): a glowing liquid half filling the watch.
// It stays level as the watch tilts, lags behind a quick turn and sloshes
// back, with waves running across it. Every kick throws up a wave and a
// burst of bubbles and brightens the glow; the colours step every eight
// beats. A shake splashes it about. Drawn per pixel in 2 x 2 squares.
class LiquidLightPattern : public Pattern {
 public:
  const char* name() const override { return "Liquid Light"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kBubbles = 28;
  struct Bubble {
    float u = 0.0f, depth = 0.0f, size = 0.0f, wobble = 0.0f;
    bool alive = false;
  };

  static constexpr int kSinSteps = 256;
  float fastSin(float turns) const;
  void spawnBubbles(int count);
  uint32_t rand();
  float rand01() { return (rand() & 0xffffff) / 16777216.0f; }

  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  fx::Slosh slosh_;
  Bubble bubbles_[kBubbles];
  float hue_ = 0.55f;
  float hueTarget_ = 0.55f;
  float flash_ = 0.0f;
  float time_ = 0.0f;
  int kickSide_ = 1;
  uint32_t seed_ = 7;
  bool started_ = false;
  bool sinReady_ = false;
  float sin_[kSinSteps] = {};
};
