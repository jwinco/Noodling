#pragma once

#include <cstdint>

// The watch's vibration motor, as short patterns of on and off (Kids Puck,
// update 10). Pure timing, so it is tested on the computer; the app turns the
// motor on and off as `on()` says, once a frame.
namespace fx {

enum class Buzz : uint8_t {
  Tap,     // one quick tick: a friend is near, a sticker came
  Twice,   // two short buzzes: the pet needs something, a guest arrived
  Long,    // one long buzz: the hot potato went off
  Alarm,   // three buzzes: a timer is done
};

class BuzzPlayer {
 public:
  // Starts `b` at `now` seconds, replacing anything playing.
  void start(Buzz b, float now);
  // Whether the motor should be on at `now`.
  bool on(float now) const;
  // Whether a pattern is still playing at `now`.
  bool playing(float now) const;
  void stop() { count_ = 0; }

 private:
  // On from each pair's first time to its second, in seconds from the start.
  float steps_[3][2] = {};
  int count_ = 0;
  float start_ = 0.0f;
};

}  // namespace fx
