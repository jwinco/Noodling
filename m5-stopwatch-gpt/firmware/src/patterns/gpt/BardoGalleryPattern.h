#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

namespace gpt {

class BardoGalleryPattern final : public Pattern {
 public:
  const char* name() const override { return "Bardo GPT"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float turn_ = 0.f;
  float time_ = 0.f;
  float hue_ = 0.f;
  float sinceBeat_ = 10.f;
  int beatSkull_ = 0;
};

}  // namespace gpt
