#pragma once

#include "patterns/Pattern.h"

// Meditate, for Molly: a timer. Tap the left or right of the screen to choose
// how long (1 to 30 minutes), and the middle to begin. A ring of light slowly
// empties round a softly breathing glow; tap the middle to pause. At the end
// a lotus blooms and the screen gently brightens, a bell for the eyes (the
// watch's speaker and buzzer aren't used yet).
//
// It ignores the music on purpose, and keeps the microphone off.
class MeditatePattern : public Pattern {
 public:
  const char* name() const override { return "Meditate"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  enum class State { Choosing, Running, Paused, Done };
  State state_ = State::Choosing;
  int choice_ = 3;        // index into the lengths
  float left_ = 0.0f;     // seconds to go
  float since_ = 0.0f;    // seconds in this state
  bool wasDown_ = false;
};
