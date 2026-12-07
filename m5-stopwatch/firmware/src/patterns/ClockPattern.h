#pragma once

#include "patterns/Pattern.h"

// Totem OS's home: the time, the date, the battery and what's connected, with
// a dot sweeping round the edge for the seconds. Tap it, or press a button,
// for the menu of apps.
//
// It is not beat-reactive, on purpose: it is a watch face, not a light show,
// and keeping the microphone off here saves battery.
class ClockPattern : public Pattern {
 public:
  const char* name() const override { return "Clock"; }
  void render(M5Canvas& canvas, const FrameInfo& frame) override;
};
