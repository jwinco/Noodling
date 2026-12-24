#pragma once

#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Flashlight: the whole screen white at full brightness, whatever the
// brightness setting. A tap switches to red (kinder to eyes used to the
// dark) and back. The brightness goes back to normal on leaving.
//
// Not beat-reactive on purpose: a light to see by should stay steady. The
// owner asked for it as a plain white or red light.
class FlashlightPattern : public Pattern {
 public:
  const char* name() const override { return "Flashlight"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  bool wantsFullBrightness() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  os::Touches touches_;
  bool red_ = false;
  float hintFor_ = 0.0f;  // seconds left of the "tap for red" hint
};
