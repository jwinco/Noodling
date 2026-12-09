#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"
#include "patterns/gpt/PucklingMotion.h"

namespace gpt {

class PucklingPattern final : public Pattern {
 public:
  const char* name() const override { return "Puckling"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  PucklingMotion pet_;
  fx::BeatTracker beat_;
  float seconds_ = 0.f;
  float hueOffset_ = 0.f;
  float statusTime_ = 0.f;
  bool loaded_ = false;
  bool touched_ = false;
};

}  // namespace gpt
