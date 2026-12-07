#pragma once

#include "fx/beat.h"
#include "patterns/Pattern.h"

// An eye filling the screen, its iris a ring of light that is also a
// spectrum analyser: fibres run out from the pupil all the way round, and how
// far each one lights up follows one band of the music, bass to treble and
// back. The iris turns steadily, its colours drift slowly, and every 16
// beats it changes colour, eased in. The pupil opens wide on each kick and
// shrinks back, opens a little more in loud parts, and the eye blinks now
// and then.
class EyePattern : public Pattern {
 public:
  const char* name() const override { return "Eye"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  static constexpr int kBands = 16;

 private:
  void listen(const FrameInfo& frame);

  fx::BeatTracker beat_;
  float levels_[kBands] = {};  // each band's loudness, 0 to 1
  float reference_ = -40.0f;   // dB that counts as loud, following the music
  float turn_ = 0.0f;          // radians the iris has turned
  float hue_ = 0.0f;           // the iris colour, easing to the next every 16 beats
  float open_ = 0.0f;          // the pupil's resting size, following the loudness
  float sinceBlink_ = 10.0f;   // seconds since the last blink began
  int blinkedAt_ = 0;          // the beat count at the last blink
};
