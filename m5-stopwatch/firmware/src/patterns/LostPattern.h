#pragma once

#include "patterns/Pattern.h"

// If Lost: who to give the watch back to, as typed on the phone page: name,
// phone, email and camp. The watch also shows this by itself when it has
// fallen and lain still for a minute (lost mode), with "I fell off!" on top.
//
// Not beat-reactive, on purpose: it's for whoever finds the watch, and it
// keeps the microphone off to save the battery while lost.
class LostPattern : public Pattern {
 public:
  const char* name() const override { return "If Lost"; }
  void render(M5Canvas& canvas, const FrameInfo& frame) override;
};
