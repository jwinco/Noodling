#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Update 71 (the owner: "a slow peel that's sort of comedically sexy and
// suggestive but just in a funny way", then "doesn't need to have a face
// ... just more phallic and suggestive since it's already a banana"): under
// a warm spotlight a banana starts out drooping, and over about 32 beats
// slowly rises as its peel slides down, with a boing on every kick and the
// odd coy slip back. Nearly upright it swells on every kick for 16 beats,
// vibrating harder and harder ("make sure it moves to the beat as well and
// takes its time"), then explodes into confetti, and a fresh one starts. When the
// music stops it carries on at a slow tempo of its own.
// The update 1 to 70 banana (dancing on a sunburst) is in git, and its
// preview in previews/just-for-fun/update-70-banana/.
class BananaPattern : public Pattern {
 public:
  const char* name() const override { return "Banana"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void step();  // one beat of the routine

  static constexpr int kBits = 48;
  fx::BeatTracker beat_;
  int count_ = 0;           // beats into this routine
  float sinceStep_ = 0.0f;  // seconds since the last step, for the quiet fallback
  float peel_ = 0.0f, peelTarget_ = 0.0f;  // how far the peel is down, 0 to 1
  float rise_ = 0.0f, riseTarget_ = 0.0f;  // drooping 0 to standing tall 1
  float boing_ = 0.0f;      // the wobble from the last kick, decays
  float quiver_ = 0.0f;     // trembling before the burst, 0 to 1
  float burst_ = -1.0f;     // seconds since the burst, -1 not yet
  float fresh_ = 10.0f;     // seconds since a fresh banana arrived
  float bitX_[kBits] = {}, bitY_[kBits] = {}, bitVx_[kBits] = {}, bitVy_[kBits] = {}, bitHue_[kBits] = {};
};
