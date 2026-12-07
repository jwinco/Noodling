#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// A kaleidoscope flower: three rings of petals turning against each other.
// The petals swell and brighten on every beat as the rings turn steadily,
// and every eight beats the petals cross-fade to a different number.
class MandalaPattern : public Pattern {
 public:
  const char* name() const override { return "Mandala"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float spin_ = 0.0f;  // turns
  float hue_ = 0.0f;
  int petals_ = 8;       // petals per ring now
  int oldPetals_ = 8;    // and before the last change, fading out
  float since_ = 10.0f;  // seconds since the petal count changed
};
