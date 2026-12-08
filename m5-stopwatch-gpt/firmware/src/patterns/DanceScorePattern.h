#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Dance score: the watch counts how hard you have danced since it was turned
// on. A ring fills with how hard you are dancing right now, sparks fly off it
// on the beat when you are going for it, and the score in the middle hops on
// each kick. Tap it 11 times quickly for a banana, for scale.
class DanceScorePattern : public Pattern {
 public:
  const char* name() const override { return "Dance Score"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float turn_ = 0.0f;

  static constexpr int kSparks = 48;
  struct Spark {
    float x, y, vx, vy, life, hue;
  };
  Spark sparks_[kSparks] = {};
  int nextSpark_ = 0;
  uint32_t seed_ = 7;

  // The banana for scale: quick taps counted, and how long it shows.
  bool wasDown_ = true;
  int taps_ = 0;
  float sinceTap_ = 10.0f;
  float banana_ = 0.0f;
};
