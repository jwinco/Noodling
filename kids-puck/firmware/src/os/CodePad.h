#pragma once

#include <M5GFX.h>

#include "os/Theme.h"
#include "patterns/Pattern.h"

// The grown-ups' door to Settings (Kids Puck update 7, the owner: "make the
// settings code 1983"): a phone-style number pad. Four digits; the right
// ones open Settings, anything else shakes the dots, says "uh oh" and
// starts again. The left key on the bottom row rubs out a digit.
class CodePad {
 public:
  static constexpr const char* kCode = "1983";

  void open();
  // Each frame. Returns 1 when the code is right, 0 when four wrong digits
  // were typed, -1 otherwise.
  int update(float dt, const TouchInfo& touch);
  void render(M5Canvas& canvas, const os::Theme& theme) const;

 private:
  // Key k's middle: 0 to 8 are 1 to 9, 9 rubs out, 10 is 0.
  static void keyAt(int k, float R, float* x, float* y);

  char typed_[5] = "";
  bool down_ = true;  // a finger already down when it opens is not a press
  bool tracking_ = false;
  int startX_ = 0, startY_ = 0;
  int pressed_ = -1;      // the key lit by the last press
  float pressedFor_ = 0.0f;
  float shake_ = 0.0f;
  int size_ = 466;
};
