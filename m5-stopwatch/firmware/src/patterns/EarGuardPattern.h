#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// The ear guard: a gauge of how loud it is, and how much of the night's safe
// sound dose has been used (by the hearing-safety rule of 85 dB for 8 hours,
// half the time for every 3 dB more). Blue is fine, amber is loud, red is
// damaging. The lit part of the gauge flashes on the beat.
//
// Since update 56 it reads as the owner's phone meter did (98, see
// fx::EarGuard); it can be set against a meter on the phone page. Its
// warnings start off: the phone page or Settings, Features turns them on.
class EarGuardPattern : public Pattern {
 public:
  const char* name() const override { return "Ear Guard"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
};
