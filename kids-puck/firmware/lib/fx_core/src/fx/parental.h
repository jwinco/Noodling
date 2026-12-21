#pragma once

#include <cstddef>
#include <cstdint>

// Parental controls for the Kids Puck (update 4), set from the parents'
// phone page: how long a day the watch may be played with, quiet hours when
// it rests (bedtime, school), apps that still work while it rests (the
// Flashlight, the Clock), apps that never work, and a lock the parent can
// put on or take off at any time. Pure logic, no screen or radio: the app
// asks it, once a frame, whether the watch should be resting and whether an
// app may open.
namespace fx {

constexpr int kParentalApps = 128;  // app numbers 0 to 127
constexpr int kParentalPinMax = 8;

struct ParentalRules {
  int dailyMinutes = 0;             // play time a day; 0 for no limit
  int quietFrom = -1, quietTo = -1;  // minutes after midnight; -1 for no quiet hours (the screen lock times)
  int bedFrom = -1, bedTo = -1;      // the pet's bedtime and wake-up (update 13); -1 to follow the quiet hours
  uint8_t restOk[kParentalApps / 8] = {};   // apps that work while resting
  uint8_t blocked[kParentalApps / 8] = {};  // apps that never work
  char pin[kParentalPinMax + 1] = "";       // empty until the parent sets one
};

// Today's count, kept apart from the rules because it changes all the time.
struct ParentalDay {
  int day = -1;              // local days since 1970 that the count is for; -1 unknown
  float usedSeconds = 0.0f;  // play time used today
  int bonusMinutes = 0;      // extra minutes given today
  bool parentLock = false;   // locked from the phone until set free
  int freeFrom = -1, freeUntil = -1;  // quiet hours skipped between these minutes of the day (-1 none)
};

enum class RestReason : uint8_t { None, TimeUp, Quiet, Parent };

// Clock and Flashlight work while resting; nothing is blocked; no limits.
void parentalDefaults(ParentalRules& r);

bool parentalBit(const uint8_t* bits, int app);
void parentalSetBit(uint8_t* bits, int app, bool on);

// A new day (local days since 1970) starts the count again.
void parentalNewDay(ParentalDay& d, int day);
// Quiet hours skipped for the next `minutes`, from `minuteOfDay`.
void parentalFree(ParentalDay& d, int minuteOfDay, int minutes);
// Adds play time, if what is showing counts.
void parentalCount(ParentalDay& d, float seconds);

// Whether `minute` (after midnight) is inside the quiet hours from `from`
// to `to`, which may run past midnight (19:30 to 7:00).
bool parentalInQuiet(int from, int to, int minute);

// Whether it is bedtime (update 13): the pet sleeps and the watch looks
// sleepy. The pet's own bedtime if set, else the quiet hours; never when
// the time isn't known.
bool parentalBedtime(const ParentalRules& r, bool timeKnown, int minuteOfDay);

// Why the watch should rest now, if it should. Quiet hours need the time.
RestReason parentalRest(const ParentalRules& r, const ParentalDay& d, bool timeKnown, int minuteOfDay);
// Whether app `app` may open, resting for `why`. Blocked apps never open;
// resting, only the rest-ok ones do.
bool parentalAllows(const ParentalRules& r, RestReason why, int app);
// Play minutes left today, rounded up; -1 with no daily limit.
int parentalMinutesLeft(const ParentalRules& r, const ParentalDay& d);

// Checks a PIN. With none set yet, anything goes (the first phone sets one).
bool parentalPinOk(const ParentalRules& r, const char* pin);

// "19:30" or "7:05" to minutes after midnight; false if it isn't a time.
bool parentalParseClock(const char* text, int* minutes);
// "36,51,92" to bits, clearing the rest; false if anything isn't a number
// from 0 to 127. An empty list clears them all.
bool parentalParseApps(const char* text, uint8_t* bits);
// The bits back as "36,51,92".
void parentalFormatApps(const uint8_t* bits, char* out, size_t size);

// Saving: one line of text each, and reading them back (false, leaving the
// struct alone, if the text isn't one of these lines).
void parentalEncodeRules(const ParentalRules& r, char* out, size_t size);
bool parentalDecodeRules(const char* text, ParentalRules& r);
void parentalEncodeDay(const ParentalDay& d, char* out, size_t size);
bool parentalDecodeDay(const char* text, ParentalDay& d);

}  // namespace fx
