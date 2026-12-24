#pragma once

#include "patterns/Pattern.h"

struct PartyInfo;

// If Lost: who to give the watch back to, as typed on the phone page: name,
// phone, email and camp. The watch also shows this by itself when it has
// fallen and lain still for a minute (lost mode), with "I fell off!" on top,
// or when party mode locks it ("Lost?"). Locked, a padlock shows, and dots
// count the owner's presses toward their unlock code.
//
// Not beat-reactive, on purpose: it's for whoever finds the watch, and it
// keeps the microphone off to save the battery while lost.
class LostPattern : public Pattern {
 public:
  const char* name() const override { return "If Lost"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static void drawLock(M5Canvas& canvas, const PartyInfo& p, float cx, float cy, float R);
};
