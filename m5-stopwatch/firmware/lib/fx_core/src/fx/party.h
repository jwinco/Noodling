// Small helpers for a night out: an ear guard that adds up how much loud
// sound the ears have taken, a dance meter that turns the watch's movement
// into points, and the festival's set times.
#pragma once

#include <cstddef>
#include <cstdint>

#include "fx/vec3.h"

namespace fx {

// ------------------------------------------------------------- ear guard ---

// Adds up the night's sound dose the way hearing-safety guides do (NIOSH):
// 85 dB for 8 hours is a full day's dose, and every 3 dB louder halves the
// time, so 100 dB uses it up in 15 minutes. A dose of 1 is 100%.
//
// The microphone hears digital levels, not decibels: `calibration` is what to
// add to its level (in dB below full scale) to get dB of sound. The default,
// 98 since update 56, is what the owner found matched a sound meter on their
// phone, on their real watch (December 2026; it was 120, a guess). Each watch
// can still be set against a meter on the phone page.
class EarGuard {
 public:
  static constexpr float kDefaultCalibration = 98.0f;

  explicit EarGuard(float calibration = kDefaultCalibration) : calibration_(calibration) {}

  // `rms` is the loudness of the last frame's sound, 0 to 1 of full scale.
  void update(float dt, float rms);

  float level() const { return level_; }          // dB, smoothed over about a second
  float dose() const { return dose_; }            // 0 to 1 and beyond
  float loudSeconds() const { return loud_; }     // time spent at 100 dB or more
  void setDose(float dose) { dose_ = dose; }
  void setCalibration(float dB) { calibration_ = dB; }

  // The minutes at the current level that would use up what is left of the
  // dose, or a large number when quiet.
  float minutesLeft() const;

 private:
  float calibration_;
  float level_ = 0.0f;
  float dose_ = 0.0f;
  float loud_ = 0.0f;
};

// ----------------------------------------------------------- dance meter ---

// Turns the motion sensor's readings into how hard the wearer is dancing,
// 0 (still) to 1 (going off), and points that add up over the night.
class DanceMeter {
 public:
  void update(float dt, const Vec3& gravity);

  float intensity() const { return intensity_; }
  float points() const { return points_; }
  float best() const { return best_; }  // the highest intensity held for a few seconds
  void setPoints(float points) { points_ = points; }

  // A word for how hard the dancing is right now.
  const char* mood() const;

 private:
  Vec3 last_ = {0.0f, 1.0f, 0.0f};
  bool started_ = false;
  float intensity_ = 0.0f;
  float held_ = 0.0f;
  float points_ = 0.0f;
  float best_ = 0.0f;
};

// ------------------------------------------------------------- set times ---

// One set on the schedule.
struct Set {
  int start = 0;        // minutes from the start of the week, Sunday 00:00
  char artist[25] = "";
  char stage[17] = "";
};

// A festival schedule, typed or pasted on the phone page one set to a line:
//
//   Fri 21:30 Artist Name @ Main Stage
//   Sat 0:15 Another Artist
//
// The day is the first three letters of its name. The stage is optional.
class SetTimes {
 public:
  static constexpr int kMaxSets = 48;
  static constexpr int kMinutesPerWeek = 7 * 24 * 60;

  // Reads `text`, whose lines are separated by newlines or '|'. Lines it
  // cannot read are skipped. Returns how many sets it read.
  int parse(const char* text);

  int count() const { return count_; }
  const Set& set(int i) const { return sets_[i]; }

  // The sets on now (started in the last `longest` minutes and not followed
  // by another on the same stage) and the next ones to start, at `now`
  // minutes into the week. Each returns how many it wrote, up to `max`.
  int onNow(int now, const Set** out, int max, int longest = 120) const;
  int upNext(int now, const Set** out, int max) const;

 private:
  Set sets_[kMaxSets];
  int count_ = 0;
};

// Minutes from the start of the week (Sunday 00:00) for a time in seconds
// since 1970, already shifted to local time.
int minuteOfWeek(int64_t localSeconds);

// A date and time of day.
struct LocalTime {
  int year = 1970, month = 1, day = 1;  // month 1 to 12
  int weekday = 4;                      // 0 Sunday to 6 Saturday
  int hour = 0, minute = 0, second = 0;
};

// The calendar date and time for seconds since 1970, already shifted to
// local time.
LocalTime localTimeOf(int64_t localSeconds);

const char* weekdayName(int weekday);  // "Sunday"
const char* monthName(int month);      // "Jan"

// Minutes from `now` to `then`, both minutes into the week, going forward and
// round the end of the week if need be.
int minutesUntil(int now, int then);

}  // namespace fx
