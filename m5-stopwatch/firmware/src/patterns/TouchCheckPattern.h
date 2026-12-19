#pragma once

#include "patterns/Pattern.h"

// Settings, Touch check (update 56, copied from the Kids Puck's update 6):
// tap five dots (middle, top, right, bottom, left) and the watch learns how
// far its touch is off, then fixes it (app/TouchFix, fx/touchfix.h). Then a
// try-out: four bubbles where Gizmoth's care buttons are, which pop when
// tapped, a ring under the finger, "again" to check again and "undo" to go
// back to no correction. It shows how far the worst dot's tap landed from
// the dot. In no menu: Settings opens it. Not beat-reactive: it's a tool,
// like the Clock. Not in the visualizers build.
class TouchCheckPattern : public Pattern {
 public:
  const char* name() const override { return "Touch check"; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  static constexpr int kDots = 5;

 private:
  void restart();
  void finish(float R);

  enum class Stage { Dots, Try };
  Stage stage_ = Stage::Dots;
  int dot_ = 0;
  float gotX_[kDots] = {}, gotY_[kDots] = {};
  // The press under way: the sum of its points, to average out a wobble.
  bool down_ = false;
  bool ignore_ = true;  // a finger already down at the start doesn't count
  float sumX_ = 0.0f, sumY_ = 0.0f;
  int samples_ = 0;
  float time_ = 0.0f;
  char result_[48] = "";
  char detail_[64] = "";
  bool fixed_ = false;
  float popped_[4] = {};
};
