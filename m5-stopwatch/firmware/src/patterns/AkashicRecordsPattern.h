#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly.
// Rings of golden glyphs turning round a star, like the pages of a vast
// library of light. On every beat a glyph in each ring flares and sends a
// beam to the centre, as if a record were being read. The rings turn faster
// as the music builds.
class AkashicRecordsPattern : public Pattern {
 public:
  const char* name() const override { return "Akashic Records"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  static constexpr int kRings = 4;
  float random01();

  float turn_[kRings] = {};
  int lit_[kRings] = {};     // the glyph flaring in each ring
  float glow_[kRings] = {};  // and how brightly, 1 dying away to 0
  uint32_t seed_ = 3;
};
