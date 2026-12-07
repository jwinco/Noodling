// Drawing helpers shared by the nature patterns: petals and lotuses, built
// from triangles since M5GFX has no filled curve.
#pragma once

#include <M5GFX.h>

#include <cmath>
#include <cstdint>

namespace shapes {

constexpr float kPi = 3.14159265359f;
constexpr float kTwoPi = 6.28318530718f;

// A petal growing from (x, y) toward `angle`, `length` long and `width` across
// at its widest. `belly` sets where the widest point is (1 halfway, more for
// further out) and `round` how blunt the tip is (1 pointed, 0.5 rounded).
inline void fillPetal(M5Canvas& canvas, float x, float y, float angle, float length, float width,
                      uint16_t colour, float belly = 1.0f, float round = 1.0f) {
  if (length < 1.0f || width < 0.5f) return;
  constexpr int kSegments = 7;
  const float c = std::cos(angle);
  const float s = std::sin(angle);
  int lx = static_cast<int>(x), ly = static_cast<int>(y);
  int rx = lx, ry = ly;
  for (int i = 1; i <= kSegments; ++i) {
    const float t = static_cast<float>(i) / kSegments;
    const float along = t * length;
    const float shape = std::sin(kPi * std::pow(t, belly));
    const float half = 0.5f * width * (shape > 0.0f ? std::pow(shape, round) : 0.0f);
    const int nlx = static_cast<int>(x + c * along - s * half);
    const int nly = static_cast<int>(y + s * along + c * half);
    const int nrx = static_cast<int>(x + c * along + s * half);
    const int nry = static_cast<int>(y + s * along - c * half);
    canvas.fillTriangle(lx, ly, rx, ry, nlx, nly, colour);
    canvas.fillTriangle(rx, ry, nlx, nly, nrx, nry, colour);
    lx = nlx;
    ly = nly;
    rx = nrx;
    ry = nry;
  }
}

// A ring of `count` pointed petals round (x, y), turned by `turn` radians.
inline void fillLotus(M5Canvas& canvas, float x, float y, int count, float radius, float turn, uint16_t colour) {
  const float width = count <= 2 ? radius * 0.9f : radius * 2.4f / count + radius * 0.25f;
  for (int i = 0; i < count; ++i) {
    fillPetal(canvas, x, y, turn + kTwoPi * i / count, radius, width, colour);
  }
}

}  // namespace shapes
