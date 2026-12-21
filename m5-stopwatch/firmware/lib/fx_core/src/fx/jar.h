#pragma once

#include <cstdint>

namespace fx {

// Firefly Jar's fireflies (update 53). Each one wanders inside the jar and
// flashes on its own clock. Every kick nudges every clock toward flashing on
// the beat, so over a few bars the jar falls into step with the music; with
// no music they drift apart and twinkle. A shake scatters them and knocks
// them out of step. No graphics; FireflyJarPattern draws them.
//
// Positions are in jar units: x from -1 to 1 across, y from -1 (top) to 1
// (bottom), inside kJarHalfWidth x kJarHalfHeight.
constexpr int kJarFlies = 18;
constexpr float kJarHalfWidth = 0.78f;
constexpr float kJarHalfHeight = 0.86f;

struct Firefly {
  float x = 0.0f, y = 0.0f;
  float vx = 0.0f, vy = 0.0f;
  float heading = 0.0f;  // where it is wandering
  float phase = 0.0f;    // 0 to 1; it flashes as this passes 0
  float rate = 0.5f;     // cycles a second when left alone
  float glow = 0.0f;     // 0 to 1, how bright it is now
};

struct Jar {
  Firefly flies[kJarFlies];
  uint32_t seed = 1;
};

void jarBegin(Jar& jar, uint32_t seed);

// Moves on by dt. `beat` is true on the frame a flash is due (Firefly Jar
// passes every other kick); `beatRate` those beats a second (0 if unknown);
// `shake` from fx::ShakeMeter, in g.
void jarUpdate(Jar& jar, float dt, bool beat, float beatRate, float shake);

// How spread out the flashes are: 0 all together, about 0.5 at random.
float jarSpread(const Jar& jar);

}  // namespace fx
