#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// The party at gate B14 in Boise. Each time it is chosen, a short intro: a
// plane comes in to land over the Boise foothills at dusk, landing lights
// blazing, and touches down in front of you. Then the gate sign lights up
// and becomes the party: marquee bulbs chase round it and flash on the beat,
// the big B14 glows with each kick, lasers sweep behind it, mirror-ball
// sparkles turn, and confetti falls on the beat. Every 16 beats the lights
// change colour.
class GateB14Pattern : public Pattern {
 public:
  const char* name() const override { return "Gate B14"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawLanding(M5Canvas& canvas, float t, float fade, bool enhanced);
  void drawParty(M5Canvas& canvas, const FrameInfo& frame, float fade);
  float random01();

  fx::BeatTracker beat_;
  float since_ = 0.0f;     // seconds since this pattern was chosen
  float hue_ = 0.0f;       // the party lights' colour, easing to the next every 16 beats
  float chase_ = 0.0f;     // how far the marquee bulbs have chased round
  float spin_ = 0.0f;      // radians the mirror-ball sparkles have turned
  uint32_t seed_ = 14;

  static constexpr int kConfetti = 60;
  struct Confetti {
    float x, y, vy, sway, hue;
    bool live;
  };
  Confetti confetti_[kConfetti] = {};
  int nextConfetti_ = 0;
};
