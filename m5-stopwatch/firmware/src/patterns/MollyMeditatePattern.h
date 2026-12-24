#pragma once

#include <cstdint>

#include "fx/meditation.h"
#include "patterns/Pattern.h"

// Molly's own Meditate (update 51, her edition only; friends keep
// MeditatePattern). Tap the left or right to choose 1 to 60 minutes, the
// middle to begin. While she sits, her living art background glows 60
// times a minute behind a ring of the time left, and a gentle prompt shows
// at the bottom, a new one every 45 seconds. A tap pauses; holding a finger
// down for 2 seconds finishes early and still records the time sat. At the
// end a singing bowl rings (the "Meditation bell" feature, not when Silent),
// the screen glows and a lotus opens, with her streak (days in a row) and
// minutes in all, which are saved (fx/meditation.h).
//
// Calm on purpose, as the Clock and Breathe are: no beat, no microphone.
// The timer keeps going if she leaves for the menus and comes back.
class MollyMeditatePattern : public Pattern {
 public:
  const char* name() const override { return "Meditate"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  enum class State { Choosing, Running, Paused, Done };
  static constexpr int kStartBellSamples = 16000 * 2;  // 2 s
  static constexpr int kEndBellSamples = 16000 * 4;    // 4 s
  static constexpr float kHoldToFinish = 2.0f;         // seconds

  void load();
  void start(uint32_t nowMs, bool bell);
  void finish(const FrameInfo& frame, bool early);
  void ring(bool end, const FrameInfo& frame);
  float secondsLeft(uint32_t nowMs) const;
  void drawText(M5Canvas& canvas, const FrameInfo& frame, float cx, float cy, float R, float t);

  State state_ = State::Choosing;
  int minutes_ = 10;
  uint32_t endMs_ = 0;      // Running: when it ends, in FrameInfo::timeMs
  float pausedLeft_ = 0.0f;  // Paused: seconds to go
  float since_ = 0.0f;       // seconds in this state
  float held_ = 0.0f;        // seconds the finger has been down
  float touchX_ = 0.0f;      // where it was
  bool wasDown_ = true;
  bool holdUsed_ = false;    // this touch already finished or chose something
  int promptBase_ = 0;
  int satSeconds_ = 0;       // the sitting just finished
  bool counted_ = false;     // and whether it was long enough to count
  bool loaded_ = false;
  int art_ = -1;             // the living art piece open, or -1
  fx::MeditationLog log_;
  int8_t startBell_[kStartBellSamples];
  int8_t endBell_[kEndBellSamples];
  bool bellsMade_ = false;
};
