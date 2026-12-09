#pragma once
#include "patterns/Pattern.h"
#include "fx/beat.h"
#include <array>
namespace gpt {
// Original textured eye, rendered using a cached polar fibre geometry.
class BardoGalleryPattern : public Pattern {
 public:
  const char* name() const override { return "Bardo GPT"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& c, const FrameInfo& frame) override;
 private:
  struct Fibre { float x,y,inner,outer,bend,hue,value; };
  std::array<Fibre,192> fibres_{};
  fx::BeatTracker beat_;
  float turn_=0, drift_=0, hue_=0, age_=10;
};
}
