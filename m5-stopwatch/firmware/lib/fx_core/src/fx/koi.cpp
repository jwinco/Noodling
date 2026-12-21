#include "fx/koi.h"

#include <cmath>

namespace fx {

namespace {
constexpr float kPi = 3.14159265f;
constexpr float kTwoPi = 6.28318530718f;
constexpr float kSegment = kKoiLength / (kKoiSpine - 1);
constexpr float kMaxTurn = 1.6f;   // radians a second at most: wide, calm curves
constexpr float kEdge = 0.62f;     // past this from the centre, turn back in
constexpr float kCurious = 1.25f;  // how strongly they turn toward a finger

uint32_t next(uint32_t& seed) {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return seed;
}
float rand01(uint32_t& seed) { return (next(seed) & 0xffffff) / 16777216.0f; }

float wrap(float a) {
  while (a > kPi) a -= kTwoPi;
  while (a < -kPi) a += kTwoPi;
  return a;
}

// How far to turn to face (dx, dy), -pi to pi.
float towards(float heading, float dx, float dy) { return wrap(std::atan2(dy, dx) - heading); }
}  // namespace

void pondBegin(Pond& pond, uint32_t seed) {
  pond.seed = seed ? seed : 1;
  for (int i = 0; i < kKoiCount; ++i) {
    Koi& k = pond.koi[i];
    k = Koi();
    const float where = kTwoPi * i / kKoiCount + rand01(pond.seed) * 0.6f;
    const float r = 0.25f + rand01(pond.seed) * 0.25f;
    k.heading = where + kPi * 0.5f;  // round the pond
    k.speed = 0.15f + rand01(pond.seed) * 0.07f;
    k.swim = rand01(pond.seed);
    for (int s = 0; s < kKoiSpine; ++s) {
      k.x[s] = std::cos(where) * r - std::cos(k.heading) * kSegment * s;
      k.y[s] = std::sin(where) * r - std::sin(k.heading) * kSegment * s;
    }
  }
}

void pondUpdate(Pond& pond, float dt, bool touching, float tx, float ty) {
  if (!(dt > 0.0f)) return;
  if (dt > 0.1f) dt = 0.1f;
  if (touching && !(std::isfinite(tx) && std::isfinite(ty))) touching = false;
  for (int i = 0; i < kKoiCount; ++i) {
    Koi& k = pond.koi[i];
    // A slowly changing wish to turn one way or the other.
    k.wander += ((rand01(pond.seed) * 2.0f - 1.0f) * 2.0f - k.wander * 0.5f) * dt;
    if (k.wander > 0.8f) k.wander = 0.8f;
    if (k.wander < -0.8f) k.wander = -0.8f;
    float want = k.wander;

    const float r = std::sqrt(k.x[0] * k.x[0] + k.y[0] * k.y[0]);
    if (r > kEdge) {
      // Near the edge: turn toward the middle, harder the closer it gets.
      want += towards(k.heading, -k.x[0], -k.y[0]) * (r - kEdge) * 9.0f;
    }
    for (int j = 0; j < kKoiCount; ++j) {
      if (j == i) continue;
      const float dx = pond.koi[j].x[0] - k.x[0];
      const float dy = pond.koi[j].y[0] - k.y[0];
      const float d2 = dx * dx + dy * dy;
      if (d2 < 0.04f && d2 > 1e-6f) want -= towards(k.heading, dx, dy) * (0.04f - d2) * 30.0f;  // make room
    }
    if (touching) {
      // Curious: swim toward the finger (and circle it once there).
      want += towards(k.heading, tx - k.x[0], ty - k.y[0]) * kCurious;
    }
    if (want > kMaxTurn) want = kMaxTurn;
    if (want < -kMaxTurn) want = -kMaxTurn;
    k.turn += (want - k.turn) * (1.0f - std::exp(-3.0f * dt));
    k.heading = wrap(k.heading + k.turn * dt);

    k.x[0] += std::cos(k.heading) * k.speed * dt;
    k.y[0] += std::sin(k.heading) * k.speed * dt;
    // Never out of the pond, whatever happens.
    const float out = std::sqrt(k.x[0] * k.x[0] + k.y[0] * k.y[0]);
    if (out > 0.95f) {
      k.x[0] *= 0.95f / out;
      k.y[0] *= 0.95f / out;
    }
    // The body follows: each point stays one segment behind the one before.
    for (int s = 1; s < kKoiSpine; ++s) {
      const float dx = k.x[s] - k.x[s - 1];
      const float dy = k.y[s] - k.y[s - 1];
      const float d = std::sqrt(dx * dx + dy * dy);
      if (d > 1e-6f) {
        k.x[s] = k.x[s - 1] + dx / d * kSegment;
        k.y[s] = k.y[s - 1] + dy / d * kSegment;
      }
    }
    // The tail beats a little faster in a turn.
    k.swim += dt * (1.1f + std::fabs(k.turn) * 0.6f);
    k.swim -= std::floor(k.swim);
  }
}

}  // namespace fx
