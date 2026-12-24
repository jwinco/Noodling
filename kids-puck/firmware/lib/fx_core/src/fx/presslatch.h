#pragma once

#include <cstdint>

namespace fx {

// Update 36 (the owner: a double press of A "doesn't work everywhere", in
// the pet above all): the buttons were looked at once a frame, so on a slow
// frame a quick press could start and end in between and never be seen.
// The watch now counts each press as it happens (an interrupt adds one to
// `presses`) and PressLatch turns those counts into "down" for one look
// each, with an "up" between, so fx::Button still sees every click.
class PressLatch {
 public:
  // `raw`: the button is down right now. `presses`: presses counted since
  // the last look. Returns whether to report it down this look.
  bool look(bool raw, uint32_t presses) {
    pending_ += presses;
    if (raw) {
      pending_ = 0;  // this press (and any before it) is seen now
      wasDown_ = true;
      return true;
    }
    if (pending_ > 0 && !wasDown_) {
      --pending_;
      wasDown_ = true;
      return true;
    }
    wasDown_ = false;
    return false;
  }
  void reset() { pending_ = 0; wasDown_ = false; }

 private:
  uint32_t pending_ = 0;
  bool wasDown_ = false;
};

}  // namespace fx
