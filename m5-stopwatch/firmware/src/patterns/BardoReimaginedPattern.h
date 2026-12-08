#pragma once
#include <cstdint>
#include "fx/beat.h"
#include "patterns/Pattern.h"

// Written by ChatGPT (December 2026) as a second take on Bardo, for
// comparison; added unchanged apart from this note.
// Original procedural artwork: a luminous liminal eye, surrounded by
// anatomical skull silhouettes. Fixed-size state; no per-frame allocation.
class BardoReimaginedPattern : public Pattern {
 public:
  const char* name() const override { return "Bardo Reimagined"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;
 private:
  static constexpr int kFibres = 160;
  struct Fibre { float x, y, phase, length, tint; };
  Fibre fibres_[kFibres]{};
  fx::BeatTracker beat_;
  float time_ = 0.0f, hue_ = 0.0f, sinceBeat_ = 10.0f;
  void skull(M5Canvas& c, float x, float y, float size,
             float ux, float uy, float light, float hue) const;
};
