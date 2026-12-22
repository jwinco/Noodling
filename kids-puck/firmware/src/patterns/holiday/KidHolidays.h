#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "fx/holiday.h"
#include "patterns/Pattern.h"

// Kids Puck update 23 (the owner: "The kids always want countdowns to
// various dates like school and Christmas etc. they also want birthday
// reminders"). Countdown: one date at a time, soonest first, as a big
// picture, the number of sleeps and a row of little moons to count (Bjorn
// can't read yet). The holidays, the birthdays and the grown-ups' dates
// from the phone. Tap the left or right side for the one before or after,
// the middle to hear it. The picture bounces to the beat.
class CountdownPattern : public Pattern {
 public:
  const char* name() const override { return "Countdown"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kMax = fx::kHolidayCount + fx::kMaxBirthdays + fx::kMaxCountdowns;
  fx::CountItem items_[kMax];
  int count_ = 0;
  int index_ = 0;
  int builtDay_ = -1;
  float sinceBuilt_ = 0.0f;
  float time_ = 0.0f;
  float swap_ = 1.0f;  // 0 just changed, eases to 1
  int swapDir_ = 1;
  bool wasDown_ = true;
  fx::BeatTracker beat_;
};

// Holidays: a scene for each big holiday (New Year, Valentine's, St.
// Patrick's, Easter, Mother's and Father's Day, the Fourth of July, a
// friendly Halloween, Thanksgiving, Christmas). It opens on today's, or the
// next one. Its picture in the middle bounces to the beat, little things
// float, fall or twinkle on their own (hearts, coins and shamrocks, eggs,
// ghosts and sweets, leaves, snow) and jump on the beat; New Year and the
// Fourth have fireworks on the beat. Tilting the watch blows them about.
// Tap the sides to change holiday, the middle for a shower of them.
class HolidaysPattern : public Pattern {
 public:
  const char* name() const override { return "Holidays"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kBits = 18, kBursts = 6;
  struct Bit {
    float x = 0.0f, y = 0.0f, vx = 0.0f, vy = 0.0f, spin = 0.0f, turn = 0.0f, size = 1.0f;
    int variant = 0;
  };
  struct Burst {
    float x = 0.0f, y = 0.0f, k = 2.0f, hue = 0.0f;
  };
  void scatter(float R, bool everywhere);
  void place(Bit& b, float R, bool everywhere);
  uint32_t rand();

  Bit bits_[kBits];
  Burst bursts_[kBursts];
  int holiday_ = 0;
  bool chosen_ = false;  // opened on today's or the next one already
  float time_ = 0.0f;
  float pop_ = 0.0f;     // the middle picture's beat bounce
  bool wasDown_ = true;
  uint32_t seed_ = 7;
  fx::BeatTracker beat_;
};
