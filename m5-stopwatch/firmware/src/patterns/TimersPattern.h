#pragma once

#include "app/NameEditScreen.h"
#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Timers: up to ten countdowns at once, each with a name ("John 1:00",
// "Molly 1:00", "Justin 0:30"). They keep running whatever the watch shows,
// and pop up "time's up" when done.
//
//  - The list: tap a timer to pause or restart it (or to clear it once
//    done), hold it to delete it, tap + to add one.
//  - Adding: type a name (up to 10 letters), B for next, A to cancel. Then
//    turn the dial round the edge with a finger, or tap one of the times on
//    it (5, 15, 30, 45 min, 1, 1:15, 1:30, 1:45, 2 h); going round again goes
//    past 2 hours. Tap START or press B.
//
// The list's bars and the + glow on the beat.
class TimersPattern : public Pattern {
 public:
  const char* name() const override { return "Timers"; }
  bool usesAudio() const override { return true; }
  bool capturesButtons() const override { return state_ != State::List; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  enum class State { List, Name, Time };
  void renderList(M5Canvas& canvas, const FrameInfo& frame, float pulse);
  void renderTime(M5Canvas& canvas, const FrameInfo& frame, float pulse);

  fx::BeatTracker beat_;
  os::Touches touches_;
  NameEditScreen nameEdit_;
  State state_ = State::List;
  char name_[24] = "";  // kept to 10 letters by the timer list
  float minutes_ = 60.0f;
  bool turning_ = false;
  float lastAngle_ = 0.0f;
  int page_ = 0;
  int width_ = 466, height_ = 466;
};
