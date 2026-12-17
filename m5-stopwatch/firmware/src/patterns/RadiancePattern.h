#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Radiance (130, update 54, Molly's edition only): Molly's idea, from a
// bronze pin of fine grooves that all run in to a soft centre. An oval of
// hundreds of shimmering grooves, gold, rose and teal, with light always
// flowing in along them; each kick sends a brighter wave in from the rim,
// and when it arrives the centre blooms. Abstract: light pouring into a
// glowing heart. Gentle on the beat, as her shows are, and alive in quiet.
class RadiancePattern : public Pattern {
 public:
  const char* name() const override { return "Radiance"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float time_ = 0.0f;
  float sinceBeat_ = 10.0f, sinceTick_ = 0.0f;
  uint32_t ticks_ = 0;
  static constexpr int kWaves = 6;
  float waveAt_[kWaves] = {};  // when each wave set off from the rim
  int nextWave_ = 0;
  float palette_ = 0.0f, paletteTarget_ = 0.0f;
};
