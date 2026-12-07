#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// A rosebud seen from above that slowly unfurls, the outer petals first,
// into a full rose with a glowing heart. It rests in full bloom, lets its
// petals drift away, and a new bud in another colour begins. Every beat
// warms the petals and coaxes the flower a little further open, and the
// high notes scatter golden pollen.
class RoseBloomPattern : public Pattern {
 public:
  const char* name() const override { return "Rose Bloom"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  enum class Stage { Growing, Full, Releasing };
  float random01();

  Stage stage_ = Stage::Growing;
  float open_ = 0.0f;       // 0 a tight bud, 1 in full bloom
  float stageTime_ = 0.0f;  // seconds into the stage
  float fade_ = 1.0f;       // 1 whole, falling to 0 as the petals drift away
  float spin_ = 0.0f;       // radians
  int palette_ = 0;
  uint32_t seed_ = 7;
};
