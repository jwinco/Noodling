#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// The ear guard: a gauge of how loud it is, and how much of the night's safe
// sound dose has been used (by the hearing-safety rule of 85 dB for 8 hours,
// half the time for every 3 dB more). Blue is fine, amber is loud, red is
// damaging. The lit part of the gauge flashes on the beat.
//
// The numbers are rough until the ear guard is calibrated against a sound
// meter on the phone page; its warnings are off until then.
class EarGuardPattern : public Pattern {
 public:
  const char* name() const override { return "Ear Guard"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
};
