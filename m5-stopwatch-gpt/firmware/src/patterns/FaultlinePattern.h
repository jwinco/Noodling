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
//
// Living Faultline is the same stone with a crack that lives: it glows all
// along, grows down from the top a little on every beat, swells wider on
// the beat and narrows between, rests when it reaches the edge, then heals
// back up to the top and a new one starts.
class FaultlinePattern : public Pattern {
 public:
  explicit FaultlinePattern(bool living = false) : living_(living) {}
  const char* name() const override { return living_ ? "Living Faultline" : "Faultline"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kMaxSegs = 700;
  static constexpr int kGrid = 40;   // cells across, for the dots' distance to the crack
  static constexpr int kWaves = 3;   // beats whose light is still running down the crack

  struct Seg {
    int16_t x0, y0, x1, y1;
    uint8_t width;  // pixels
    uint8_t along;  // how far down the crack's paths, 0 at the top to 255
  };

  enum class Life { Growing, Resting, Healing };
  struct Fork {
    float x, y, angle, length, width, along;
  };
  static constexpr int kMaxForks = 34;

  float random01();
  void buildCrack();
  void addPath(float x, float y, float angle, float length, int steps, float width, float along, int depth);

  fx::BeatTracker beat_;
  // The crack and its map live in shared buffers (only one pattern shows at
  // a time, and begin() rebuilds them): see FaultlinePattern.cpp.
  static Seg segs_[kMaxSegs];
  static uint8_t near_[kGrid * kGrid];       // 255 on the crack, falling to 0 a fifth of the screen away
  static uint8_t nearAlong_[kGrid * kGrid];  // which part of the crack each cell is nearest
  int segCount_ = 0;
  Fork forks_[kMaxForks];  // Living: the laterals off the main crack, laid after it
  int forkCount_ = 0;
  int sideFlip_ = 0;
  const bool living_;
  Life life_ = Life::Growing;
  float grow_ = 0.0f;        // how far down the crack has grown, in `along` units (0 to 1)
  float growTarget_ = 0.0f;  // where the beats have pushed it; grow_ eases after
  float maxAlong_ = 1.0f;    // the far ends of this crack
  int restBeats_ = 0;
  float restTime_ = 0.0f;
  float waves_[kWaves] = {9.0f, 9.0f, 9.0f};  // seconds since each recent beat
  float time_ = 0.0f;
  float hue_ = 0.0f;
  uint32_t seed_ = 1;
  uint32_t round_ = 0;
  float cx_ = 0.0f, cy_ = 0.0f, r_ = 1.0f;
};
