#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Made for Molly, after a card she loves (the Faultline).
// A disc of stippled stone, its dots glowing softly on black and crowding
// thicker toward a dark crack that runs top to bottom with branches
// spreading out like roots or rivers. Each beat, light pours down the crack
// from the top and out along the branches, catching the dots beside it.
// Every eight beats the light turns another colour: rose gold, violet,
// teal. The crack is new every time the pattern is chosen.
class FaultlinePattern : public Pattern {
 public:
  const char* name() const override { return "Faultline"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kMaxSegs = 420;
  static constexpr int kGrid = 40;   // cells across, for the dots' distance to the crack
  static constexpr int kWaves = 3;   // beats whose light is still running down the crack

  struct Seg {
    int16_t x0, y0, x1, y1;
    uint8_t width;  // pixels
    uint8_t along;  // how far down the crack's paths, 0 at the top to 255
  };

  float random01();
  void addPath(float x, float y, float angle, float length, int steps, float width, float along, int depth);

  fx::BeatTracker beat_;
  Seg segs_[kMaxSegs];
  int segCount_ = 0;
  uint8_t near_[kGrid * kGrid] = {};   // 255 on the crack, falling to 0 a fifth of the screen away
  uint8_t nearAlong_[kGrid * kGrid] = {};
  float waves_[kWaves] = {9.0f, 9.0f, 9.0f};  // seconds since each recent beat
  float time_ = 0.0f;
  float hue_ = 0.0f;
  uint32_t seed_ = 1;
  uint32_t round_ = 0;
  float cx_ = 0.0f, cy_ = 0.0f, r_ = 1.0f;
};
