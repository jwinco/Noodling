// Noticing that the watch has fallen off its owner, and that it is lying
// somewhere untouched. No hardware or graphics dependencies, so it
// unit-tests on the host.
#pragma once

#include "fx/vec3.h"

namespace fx {

// A fall, as the motion sensor feels it: a moment of near weightlessness
// while it drops, a hard knock as it lands, then stillness, because nobody is
// wearing it any more. A jump on the dance floor has the first two but not
// the third, which is what keeps it from going off all night. It can still be
// fooled (a jump that ends in standing very still), so the app lets it be
// turned off.
struct FallConfig {
  float weightless = 0.4f;     // g: below this it is dropping
  float dropTime = 0.12f;      // seconds of dropping, about 7 cm or more
  float knock = 2.0f;          // g: the landing
  float knockWithin = 0.6f;    // seconds after the drop
  float settle = 0.8f;         // seconds after the knock before stillness counts
  float stillFor = 1.5f;       // seconds of stillness that make it a fall
  float stillWithin = 4.0f;    // seconds after the knock to find them
  float still = 0.12f;         // g: how far the pull may wander and still count as still
};

class FallDetector {
 public:
  explicit FallDetector(const FallConfig& config = FallConfig()) : config_(config) {}

  void reset();

  // Takes the pull now, in g (FrameInfo::gravity). Returns true on the frame
  // a fall is recognised.
  bool update(float dt, const Vec3& pull);

 private:
  enum class Stage { Waiting, Dropping, Dropped, Landed };
  FallConfig config_;
  Stage stage_ = Stage::Waiting;
  float time_ = 0.0f;     // seconds in this stage
  float stillFor_ = 0.0f;
  Vec3 last_;
};

// How long the watch has lain still: untouched, unworn.
class StillMeter {
 public:
  // Returns the seconds it has been still.
  float update(float dt, const Vec3& pull);
  float seconds() const { return still_; }
  void reset() { still_ = 0.0f; started_ = false; }

 private:
  Vec3 steady_;
  bool started_ = false;
  float still_ = 0.0f;
};

}  // namespace fx
