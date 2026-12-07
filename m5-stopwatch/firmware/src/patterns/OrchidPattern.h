#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// An orchid seen face on, after Georgia O'Keeffe's flowers: pale sepals,
// broad veined petals, and a ruffled lip folding round a glowing cleft with
// soft inner folds. It breathes open on every beat, its heart glowing, and
// every sixteen beats it blooms in another colour.
class OrchidPattern : public Pattern {
 public:
  const char* name() const override { return "Orchid"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float random01();
  uint32_t seed_ = 5;
  // The bloom's colours as shown, easing toward the next bloom's.
  float outer_ = 0.0f, lip_ = 0.0f, heart_ = 0.0f, saturation_ = 0.0f;
};
