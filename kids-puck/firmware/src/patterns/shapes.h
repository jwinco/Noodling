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

// An upright almond, the vesica or mandorla shape: centred on (x, y),
// `halfHeight` to each point and `halfWidth` across at its middle. Its sides
// are gentle curves meeting in points top and bottom. `fullness` 1 is that
// almond; below 1 rounds it toward an oval, above 1 slims it to a slit.
// Drawn a row at a time, which is quick even when it is large.
inline void fillAlmond(M5Canvas& canvas, float x, float y, float halfHeight, float halfWidth, uint16_t colour,
                       float fullness = 1.0f) {
  if (halfHeight < 1.0f || halfWidth < 0.5f) return;
  int top = static_cast<int>(std::ceil(y - halfHeight));
  int bottom = static_cast<int>(std::floor(y + halfHeight));
  if (top < 0) top = 0;
  if (bottom >= canvas.height()) bottom = canvas.height() - 1;
  for (int row = top; row <= bottom; ++row) {
    const float v = (row + 0.5f - y) / halfHeight;
    const float k = 1.0f - v * v;
    if (k <= 0.0f) continue;
    const float half = halfWidth * (fullness == 1.0f ? k : std::pow(k, fullness));
    const int width = static_cast<int>(std::lround(2.0f * half));
    if (width < 1) continue;
    canvas.drawFastHLine(static_cast<int>(std::lround(x - half)), row, width, colour);
  }
}

}  // namespace shapes
