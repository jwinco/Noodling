#pragma once

#include <cstdint>

#include "fx/shake.h"
#include "patterns/Pattern.h"

// Totem OS's home: the time, the date, the battery and what's connected, with
// a dot sweeping round the edge for the seconds. Under the date: your camp
// (from the phone page's "If lost" details), the next sunrise or sunset and
// the moon. Tap it, or press a button, for the menu of apps.
//
// Easter eggs: at 14:14 the gate B14 sign lights up (a TAP sign in the TAP
// build); at 11:11 it sparkles
// for a wish; turned upside down it says G'day mate (the right way up for
// whoever is looking); shaken, it tells a fortune; and it knows birthdays
// (from the phone page) and burn night.
//
// It is not beat-reactive, on purpose: it is a watch face, not a light show,
// and keeping the microphone off here saves battery.
class ClockPattern : public Pattern {
 public:
  const char* name() const override { return "Clock"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::ShakeMeter shake_;
  float shaking_ = 0.0f;    // seconds of hard shaking
  float fortuneFor_ = 0.0f; // seconds left showing a fortune
  int fortune_ = 0;
  uint32_t seed_ = 12345;
};
