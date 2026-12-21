#pragma once

#include <cstdint>

namespace fx {

// Koi Pond's fish (update 53). Each koi swims at a steady pace, wandering in
// slow curves, turning away from the pond's edge and from the others, and
// toward a finger on the screen. Its body follows its head like a chain, so
// it bends through turns. No graphics; KoiPondPattern draws them.
//
// Positions are in pond units: the pond is the unit circle.
constexpr int kKoiCount = 4;
constexpr int kKoiSpine = 10;        // points from the head back to the tail
constexpr float kKoiLength = 0.42f;  // nose to tail

struct Koi {
  float x[kKoiSpine] = {};
  float y[kKoiSpine] = {};
  float heading = 0.0f;  // radians, 0 to the right
  float turn = 0.0f;     // radians a second
  float wander = 0.0f;   // its slowly changing wish to turn
  float speed = 0.18f;   // pond units a second, steady
  float swim = 0.0f;     // tail-beat phase, 0 to 1
};

struct Pond {
  Koi koi[kKoiCount];
  uint32_t seed = 1;
};

void pondBegin(Pond& pond, uint32_t seed);

// Moves on by dt. With `touching`, (tx, ty) is the finger in pond units.
void pondUpdate(Pond& pond, float dt, bool touching, float tx, float ty);

}  // namespace fx
