#pragma once

#include "patterns/Pattern.h"

// Update 27 (the owner: "Timers should be an extra tab under clock. Clock
// could also have a digital clock section you could scroll to. And a
// calendar."): the Clock's pages, swiped or stepped with A and B: the
// clock face (36), these two, then Timers (42) and Stopwatch (45).
// Like the Clock they are watch faces, not light shows: not beat-reactive.

// 110: the time in big rainbow numbers, the day and the date under it.
class DigitalClockPattern : public Pattern {
 public:
  const char* name() const override { return "Digital Clock"; }
  uint32_t calmFrameMs() const override { return 50; }
  void render(M5Canvas& canvas, const FrameInfo& frame) override;
};

// 111: this month, today in a circle, holidays and birthdays marked.
class CalendarPattern : public Pattern {
 public:
  const char* name() const override { return "Calendar"; }
  uint32_t calmFrameMs() const override { return 50; }
  void render(M5Canvas& canvas, const FrameInfo& frame) override;
};
