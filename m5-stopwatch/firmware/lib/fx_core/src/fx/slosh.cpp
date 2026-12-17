#include "fx/slosh.h"

#include <cmath>

namespace fx {

namespace {
constexpr float kPi = 3.14159265f;
constexpr float kStep = 1.0f / 120.0f;     // physics step
constexpr float kMaxDt = 0.1f;             // a long hitch counts as this much
constexpr float kFollow = 18.0f;           // spring toward the pull's direction
constexpr float kAngleDamp = 3.2f;         // under-damped, so it overshoots a little
constexpr float kWaveSpeed2 = 0.9f;        // wave speed squared (radius units a second)
constexpr float kWaveDamp = 0.9f;          // waves die away over a few seconds
constexpr float kTiltDrive = 0.035f;       // how much turning tips the liquid to one side
constexpr float kMaxHeight = 0.35f;        // never more than this, whatever the shaking

float wrapAngle(float a) {
  while (a > kPi) a -= 2.0f * kPi;
  while (a < -kPi) a += 2.0f * kPi;
  return a;
}

float clampHeight(float h) { return h > kMaxHeight ? kMaxHeight : (h < -kMaxHeight ? -kMaxHeight : h); }

void step(Slosh& s, float dt, float target, bool hasTarget) {
  // The surface turns toward level with a spring, so a quick turn of the
  // watch leaves it behind for a moment and it swings back past level.
  const float error = hasTarget ? wrapAngle(target - s.angle) : 0.0f;
  const float accel = kFollow * error - kAngleDamp * s.spin;
  s.spin += accel * dt;
  s.angle = wrapAngle(s.angle + s.spin * dt);

  // Waves: each column pulled toward its neighbours. The turn's acceleration
  // pushes liquid toward one side (a straight tilt across the columns).
  const float dx = 2.0f / (kSloshColumns - 1);
  const float k = kWaveSpeed2 / (dx * dx);
  float next[kSloshColumns];
  float mean = 0.0f;
  for (int i = 0; i < kSloshColumns; ++i) {
    const float left = s.height[i > 0 ? i - 1 : i];
    const float right = s.height[i < kSloshColumns - 1 ? i + 1 : i];
    const float u = -1.0f + i * dx;
    const float pull = k * (left + right - 2.0f * s.height[i]) - kWaveDamp * s.speed[i] - kTiltDrive * accel * u;
    s.speed[i] += pull * dt;
    next[i] = s.height[i] + s.speed[i] * dt;
    mean += next[i];
  }
  // The amount of liquid stays the same: take the average back out.
  mean /= kSloshColumns;
  for (int i = 0; i < kSloshColumns; ++i) s.height[i] = clampHeight(next[i] - mean);
}
}  // namespace

void sloshBegin(Slosh& s, float pullX, float pullY) {
  s = Slosh();
  if (pullX * pullX + pullY * pullY > 0.04f) s.angle = std::atan2(pullX, pullY);
}

void sloshUpdate(Slosh& s, float dt, float pullX, float pullY) {
  if (!(dt > 0.0f)) return;
  if (dt > kMaxDt) dt = kMaxDt;
  const bool hasTarget = pullX * pullX + pullY * pullY > 0.04f && std::isfinite(pullX) && std::isfinite(pullY);
  const float target = hasTarget ? std::atan2(pullX, pullY) : 0.0f;
  while (dt > 0.0f) {
    const float h = dt < kStep ? dt : kStep;
    step(s, h, target, hasTarget);
    dt -= h;
  }
  if (s.spin > 30.0f) s.spin = 30.0f;
  if (s.spin < -30.0f) s.spin = -30.0f;
}

void sloshKick(Slosh& s, float u, float strength) {
  const float centre = (u + 1.0f) * 0.5f * (kSloshColumns - 1);
  for (int i = 0; i < kSloshColumns; ++i) {
    const float d = (i - centre) / 3.0f;
    s.speed[i] += strength * 6.0f * std::exp(-d * d);
  }
}

float sloshHeight(const Slosh& s, float u) {
  float f = (u + 1.0f) * 0.5f * (kSloshColumns - 1);
  if (f <= 0.0f) return s.height[0];
  if (f >= kSloshColumns - 1) return s.height[kSloshColumns - 1];
  const int i = static_cast<int>(f);
  f -= i;
  return s.height[i] + (s.height[i + 1] - s.height[i]) * f;
}

float sloshRoughness(const Slosh& s) {
  float most = 0.0f;
  for (float h : s.height) most = std::fabs(h) > most ? std::fabs(h) : most;
  return most;
}

}  // namespace fx
