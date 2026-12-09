#pragma once

#include "fx/beat.h"
#include "fx/shake.h"
#include "patterns/Pattern.h"

// Bees: a swarm over a honeycomb. There are a dozen bees of your own and five
// more for each crew member in range, and each crew member flies among them
// as a big bee with their name. The swarm bursts outward and the comb glows
// on every beat; a shake scatters them, a finger leads them, and tilting the
// watch sideways drifts them that way.
class BeesPattern : public Pattern {
 public:
  const char* name() const override { return "Bees"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawBee(M5Canvas& canvas, float x, float y, float hx, float hy, float size, float flap, float glow, bool gallery);

  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  float time_ = 0.0f;
  float sx_ = 0.0f, sy_ = 0.0f;  // the swarm's middle
  float burst_ = 0.0f;           // how far out the bees are flung just now

  static constexpr int kMaxBees = 48;
  struct Bee {
    float radius, w1, w2, p1, p2;
    float x, y, hx, hy;  // where, and which way it faces
  };
  Bee bees_[kMaxBees];
};
