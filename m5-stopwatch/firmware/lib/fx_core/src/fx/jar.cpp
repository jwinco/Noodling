#include "fx/jar.h"

#include <cmath>

namespace fx {

namespace {
constexpr float kTwoPi = 6.28318530718f;
constexpr float kPull = 0.5f;       // how far each kick pulls a clock toward the flash
constexpr float kCruise = 0.22f;    // wandering speed, jar units a second
constexpr float kFlashFade = 3.2f;  // how fast a flash dies away

uint32_t next(uint32_t& seed) {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return seed;
}
float rand01(uint32_t& seed) { return (next(seed) & 0xffffff) / 16777216.0f; }
float randPm(uint32_t& seed) { return rand01(seed) * 2.0f - 1.0f; }

// Keeps a fly inside the jar, bouncing it off the glass and turning it
// back in, so none of them hugs the walls.
void keepInside(Firefly& f) {
  bool bounced = false;
  if (f.x > kJarHalfWidth) { f.x = kJarHalfWidth; f.vx = -std::fabs(f.vx); bounced = true; }
  if (f.x < -kJarHalfWidth) { f.x = -kJarHalfWidth; f.vx = std::fabs(f.vx); bounced = true; }
  if (f.y > kJarHalfHeight) { f.y = kJarHalfHeight; f.vy = -std::fabs(f.vy); bounced = true; }
  if (f.y < -kJarHalfHeight) { f.y = -kJarHalfHeight; f.vy = std::fabs(f.vy); bounced = true; }
  if (bounced) f.heading = std::atan2(f.vy, f.vx);
}

// Near the glass, the wandering heading bends back toward the middle.
void steerFromGlass(Firefly& f, float dt) {
  const float nx = f.x / kJarHalfWidth, ny = f.y / kJarHalfHeight;
  const float near = (nx * nx > ny * ny ? nx * nx : ny * ny);
  if (near < 0.5f) return;
  float want = std::atan2(-f.y, -f.x) - f.heading;
  while (want > 3.14159265f) want -= kTwoPi;
  while (want < -3.14159265f) want += kTwoPi;
  f.heading += want * (near - 0.5f) * 4.0f * dt;
}
}  // namespace

void jarBegin(Jar& jar, uint32_t seed) {
  jar.seed = seed ? seed : 1;
  for (Firefly& f : jar.flies) {
    f = Firefly();
    f.x = randPm(jar.seed) * kJarHalfWidth * 0.8f;
    f.y = randPm(jar.seed) * kJarHalfHeight * 0.8f;
    f.heading = rand01(jar.seed) * kTwoPi;
    f.phase = rand01(jar.seed);
    f.rate = 0.35f + rand01(jar.seed) * 0.3f;
  }
}

void jarUpdate(Jar& jar, float dt, bool beat, float beatRate, float shake) {
  if (!(dt > 0.0f)) return;
  if (dt > 0.1f) dt = 0.1f;
  if (!(shake >= 0.0f)) shake = 0.0f;
  if (shake > 3.0f) shake = 3.0f;
  for (Firefly& f : jar.flies) {
    // Wander: the heading drifts, the velocity eases toward it.
    f.heading += randPm(jar.seed) * 3.0f * dt;
    steerFromGlass(f, dt);
    const float ease = 1.0f - std::exp(-2.0f * dt);
    f.vx += (std::cos(f.heading) * kCruise - f.vx) * ease;
    f.vy += (std::sin(f.heading) * kCruise - f.vy) * ease;
    // A shake throws them about and knocks their clocks.
    if (shake > 0.4f) {
      f.vx += randPm(jar.seed) * shake * 2.5f * dt;
      f.vy += randPm(jar.seed) * shake * 2.5f * dt;
      f.phase += randPm(jar.seed) * shake * 0.8f * dt;
    }
    f.x += f.vx * dt;
    f.y += f.vy * dt;
    keepInside(f);

    // Each clock runs at its own pace, or close to the given beat once the
    // music gives a tempo (the show passes every other kick).
    const float pace = beatRate > 0.2f ? beatRate * (0.97f + 0.06f * (f.rate - 0.35f) / 0.3f) : f.rate;
    const float before = f.phase;
    f.phase += pace * dt;
    if (beat) {
      // Pulled toward flashing now: a clock just short of the flash moves on
      // to it, one just past it waits.
      if (f.phase >= 0.5f) f.phase += (1.0f - f.phase) * kPull;
      else f.phase -= f.phase * kPull;
    }
    f.phase -= std::floor(f.phase);
    if (f.phase < before - 0.5f || (beat && f.phase < 0.04f)) f.glow = 1.0f;  // it wrapped: flash
    f.glow *= std::exp(-kFlashFade * dt);
  }
}

float jarSpread(const Jar& jar) {
  // One minus the length of the average of each phase as an arrow: 0 when
  // they all point the same way.
  float cx = 0.0f;
  float cy = 0.0f;
  for (const Firefly& f : jar.flies) {
    cx += std::cos(f.phase * kTwoPi);
    cy += std::sin(f.phase * kTwoPi);
  }
  const float r = std::sqrt(cx * cx + cy * cy) / kJarFlies;
  return (1.0f - r) * 0.5f;
}

}  // namespace fx
