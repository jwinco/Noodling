#pragma once

#include "patterns/Pattern.h"

// Breathe, for Molly: a lotus that opens as you breathe in and closes as you
// breathe out, with the words and a count to follow. Tap to change the
// rhythm: Calm (in 4, out 6), Box (4 in, 4 hold, 4 out, 4 hold) or 4-7-8.
//
// It ignores the music on purpose: the breath sets the pace, not the beat,
// and the microphone stays off.
class BreathePattern : public Pattern {
 public:
  const char* name() const override { return "Breathe"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  int rhythm_ = 0;
  float time_ = 0.0f;   // seconds into the current rhythm
  bool wasDown_ = false;
  float glow_ = 0.0f;   // the lotus's size, eased, 0 closed to 1 open
};
