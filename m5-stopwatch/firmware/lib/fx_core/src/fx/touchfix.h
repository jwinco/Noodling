// Making the watch's touch easier to land (from the Kids Puck's update 6,
// brought to the Party Puck in update 56).
// No hardware or graphics dependencies, so it unit-tests on the host.
//
// On the real watch taps near the bottom edge were hard to land. Two things
// help, whatever the cause turns out to be:
//  - TouchSmoother bridges the moments the touch chip loses a finger for a
//    frame or two (it does that near the edge), so one press stays one
//    press, and it keeps the point where the finger landed until the finger
//    really moves, so a wobble near the edge isn't taken for a drag.
//  - TouchCal moves and stretches the touch to match the screen. The owner
//    sets it with the Touch check (Settings): tap five dots, and the fit
//    takes where the taps landed to where the dots were.
#pragma once

#include <cstddef>

namespace fx {

// x on the screen = sx * x from the chip + ox; the same for y.
struct TouchCal {
  float sx = 1.0f, ox = 0.0f;
  float sy = 1.0f, oy = 0.0f;
};

// The closest TouchCal taking each (gotX, gotY) to (wantX, wantY), each axis
// fitted on its own by least squares. False, and `out` untouched, if there
// are fewer than 3 points, the points don't spread out along an axis, or the
// answer stretches by more than a third or moves by more than `maxShift`
// pixels anywhere on a `size` screen: that means a missed dot, not a touch
// that is off.
bool touchCalFit(const float* gotX, const float* gotY, const float* wantX, const float* wantY, int n, int size,
                 float maxShift, TouchCal* out);

// `x` and `y` from the chip, corrected and kept on a `size` screen.
void touchCalApply(const TouchCal& cal, int size, int* x, int* y);

// `first` then `second`: the corrections one after another, as one.
TouchCal touchCalThen(const TouchCal& first, const TouchCal& second);

// How far `cal` moves the point (x, y), in pixels.
float touchCalShift(const TouchCal& cal, float x, float y);

// Save lines: "t1,<sx>,<ox>,<sy>,<oy>". Decode returns false (and leaves
// `cal` alone) for anything else.
void touchCalEncode(const TouchCal& cal, char* out, size_t size);
bool touchCalDecode(const char* text, TouchCal* cal);

struct TouchSmootherConfig {
  float bridge = 0.07f;  // seconds a finger may vanish and still be the same press
  int stay = 18;         // pixels a finger must move from where it landed before the point moves
};

class TouchSmoother {
 public:
  explicit TouchSmoother(const TouchSmootherConfig& config = TouchSmootherConfig()) : config_(config) {}

  // Each frame: what the chip says. Afterwards down(), x() and y() say what
  // the app should see.
  void update(float dt, bool down, int x, int y);
  bool down() const { return down_; }
  int x() const { return x_; }
  int y() const { return y_; }

 private:
  TouchSmootherConfig config_;
  bool down_ = false;
  bool moving_ = false;  // moved past `stay` since landing: follow the finger
  int x_ = 0, y_ = 0;
  int landX_ = 0, landY_ = 0;
  float goneFor_ = 0.0f;
};

}  // namespace fx
