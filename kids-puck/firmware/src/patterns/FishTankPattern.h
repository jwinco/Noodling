#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "fx/fishtank.h"
#include "patterns/Pattern.h"

// Fish Tank (Kids Puck, update 11): six bright, smiling fish in a round tank.
// The water tips and sloshes when the watch is tilted, seaweed sways, and a
// tap drops food flakes on the surface that the fish race to eat (a crunch
// and a little heart). Bubbles rise all the time and burst out in a stream on
// every beat of the music, the fish glow on the beat and the surface ripples.
// The fish, food and water are fx::FishTank (tested).
class FishTankPattern : public Pattern {
 public:
  const char* name() const override { return "Fish Tank"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kBubbles = 28;
  struct Bubble {
    float x = 0.0f, y = 0.0f, r = 0.0f, phase = 0.0f;
    bool live = false;
  };
  void addBubble(float x, float y, float r);
  void drawFish(M5Canvas& c, int i, float cx, float cy, float R, float glow) const;

  fx::FishTank tank_;
  fx::BeatTracker beat_;
  Bubble bubbles_[kBubbles];
  float facing_[fx::kTankFish] = {};  // +1 right, -1 left, flipped with a little hysteresis
  float time_ = 0.0f;
  float bubbleIn_ = 0.0f;  // seconds to the next lazy bubble
  float ripple_ = 0.0f;    // the surface's beat ripple, dying away
  uint32_t seed_ = 1;
  bool wasDown_ = true;
};
