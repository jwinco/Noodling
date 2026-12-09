#pragma once
#include "patterns/Pattern.h"
#include "fx/beat.h"
#include "patterns/gpt/LivingMotion.h"
namespace gpt {
class PelagicPattern final : public Pattern {
 public:
  const char* name() const override { return "Pelagic"; }
  bool usesAudio() const override {return true;}
  void begin(int width,int height) override;
  void render(M5Canvas& c,const FrameInfo& f) override;
 private:
  static constexpr int chains=8, nodes=13;
  V2 tail_[chains][nodes]{};
  Wander swim_;
  fx::BeatTracker beat_;
  float t_=0,hue_=0,hit_=10,heading_=0;
  bool initialized_=false;
};
}
