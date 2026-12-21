#pragma once

// Small colour helpers shared by update 53's shows (Liquid Light, Firefly
// Jar, Koi Pond): floating-point colour, HSV, and per-pixel writes straight
// into the canvas with ordered dither, so soft glows don't band.

#include <cmath>
#include <cstdint>

#include "fx/color.h"

namespace glow {

struct Col {
  float r = 0.0f, g = 0.0f, b = 0.0f;
};

inline float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

inline Col scale(Col c, float k) { return {c.r * k, c.g * k, c.b * k}; }
inline Col add(Col a, Col b) { return {a.r + b.r, a.g + b.g, a.b + b.b}; }
inline Col mix(Col a, Col b, float t) { return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t}; }

// Hue wraps (1 is a full turn); saturation and value 0 to 1.
inline Col hsv(float h, float s, float v) {
  h -= std::floor(h);
  const float k = h * 6.0f;
  const int i = static_cast<int>(k) % 6;
  const float f = k - static_cast<int>(k);
  const float p = v * (1.0f - s), q = v * (1.0f - s * f), t = v * (1.0f - s * (1.0f - f));
  switch (i) {
    case 0: return {v, t, p};
    case 1: return {q, v, p};
    case 2: return {p, v, t};
    case 3: return {p, q, v};
    case 4: return {t, p, v};
    default: return {v, p, q};
  }
}

inline uint16_t to565(Col c) {
  return fx::rgb565(static_cast<uint8_t>(clamp01(c.r) * 255.0f), static_cast<uint8_t>(clamp01(c.g) * 255.0f),
                    static_cast<uint8_t>(clamp01(c.b) * 255.0f));
}

// Writes straight into a 16-bit canvas buffer (big-endian pixels).
struct Pixels {
  uint16_t* buf;
  int w, h;

  void set(int x, int y, Col c) const {
    static constexpr uint8_t kBayer[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
    const float d = kBayer[(y & 3) * 4 + (x & 3)] / 16.0f;
    int r = static_cast<int>(clamp01(c.r) * 31.0f + d);
    int g = static_cast<int>(clamp01(c.g) * 63.0f + d);
    int b = static_cast<int>(clamp01(c.b) * 31.0f + d);
    r = r > 31 ? 31 : r;
    g = g > 63 ? 63 : g;
    b = b > 31 ? 31 : b;
    const uint16_t v = static_cast<uint16_t>(r << 11 | g << 5 | b);
    buf[y * w + x] = static_cast<uint16_t>((v << 8) | (v >> 8));
  }
  // A 2 x 2 square, dithered pixel by pixel.
  void square(int x, int y, Col c) const {
    set(x, y, c);
    if (x + 1 < w) set(x + 1, y, c);
    if (y + 1 < h) {
      set(x, y + 1, c);
      if (x + 1 < w) set(x + 1, y + 1, c);
    }
  }
};

}  // namespace glow
