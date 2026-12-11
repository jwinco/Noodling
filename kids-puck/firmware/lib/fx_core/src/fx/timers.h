// Several named countdown timers at once: "John 1:00", "Molly 1:00",
// "Justin 0:30". No hardware or graphics dependencies, so it unit-tests on
// the host.
#pragma once

#include <cstddef>
#include <cstdint>

namespace fx {

constexpr size_t kTimerNameLength = 10;

// The quick choices, in minutes, before turning the dial to any time.
constexpr int kTimerPresets[] = {5, 15, 30, 45, 60, 75, 90, 105, 120};
constexpr int kTimerPresetCount = sizeof(kTimerPresets) / sizeof(kTimerPresets[0]);
constexpr int kTimerMaxMinutes = 12 * 60;

struct Timer {
  char name[kTimerNameLength + 1] = "";
  int total = 0;        // seconds it was set for
  float left = 0.0f;    // seconds to go
  bool running = false;
  bool done = false;    // ran out and not yet cleared
};

class TimerList {
 public:
  static constexpr int kMax = 10;

  // Adds a running timer. Returns its index, or -1 if the list is full or
  // the time is not positive.
  int add(const char* name, int seconds);
  void remove(int i);
  void togglePause(int i);
  // Takes a finished timer off the list.
  void clearDone();

  // Moves time on. Returns how many timers ran out just now; nextDone() then
  // gives their names.
  int update(float dt);
  const char* nextDone();

  int count() const { return count_; }
  const Timer& timer(int i) const { return timers_[i]; }
  // The order to show them in: finished first, then soonest to finish.
  void order(int* out) const;
  // Whether a change since the last save needs saving (adding, pausing,
  // finishing, removing; not time passing).
  bool changed() const { return changed_; }
  void saved() { changed_ = false; }

  // Saved as text, using `now` (seconds since 1970, 0 if unknown) so that
  // timers keep running while the watch is off. Lines are joined with '|':
  // name,total,state,value where state is r (running; value is when it
  // ends, or the seconds left if the time is unknown), p (paused; seconds
  // left) or d (done).
  size_t save(char* out, size_t size, int64_t now) const;
  void load(const char* text, int64_t now);

 private:
  Timer timers_[kMax];
  int count_ = 0;
  int doneQueue_[kMax];
  int doneCount_ = 0;
  bool changed_ = false;
};

// "1:15:00", "45:00" or "0:09" for a number of seconds.
void formatDuration(int seconds, char* out, size_t size);

}  // namespace fx
