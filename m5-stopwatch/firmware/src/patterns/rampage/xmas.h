// Drawing helpers the Santa Rampage patterns share: snowflakes, presents,
// stateless falling snow, big words, a heart.
#pragma once

#include <M5GFX.h>

#include <cmath>
#include <cstdint>

#include "fx/color.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace xmas {

using shapes::kPi;
using shapes::kTwoPi;

inline int px(float v) { return static_cast<int>(std::lround(v)); }

inline uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s < 0.0f ? 0.0f : (s > 1.0f ? 1.0f : s), v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}
inline uint16_t red(float v = 1.0f) { return hsv(0.99f, 0.92f, 0.85f * v); }
inline uint16_t green(float v = 1.0f) { return hsv(0.36f, 0.85f, 0.70f * v); }
inline uint16_t gold(float v = 1.0f) { return hsv(0.12f, 0.80f, v); }
inline uint16_t white(float v = 1.0f) { return hsv(0.0f, 0.0f, v); }

// A number from 0 to 1 that is the same every time for the same `i`.
inline float rnd(uint32_t i) {
  i = (i ^ 61u) ^ (i >> 16);
  i *= 9u;
  i ^= i >> 4;
  i *= 0x27d4eb2du;
  i ^= i >> 15;
  return (i & 0xFFFFFF) / 16777216.0f;
}

// A six-armed snowflake with little branches.
inline void snowflake(M5Canvas& c, float x, float y, float r, float turn, uint16_t colour, float width = 2.0f) {
  for (int i = 0; i < 6; ++i) {
    const float a = turn + kTwoPi * i / 6;
    const float ex = x + r * std::cos(a), ey = y + r * std::sin(a);
    fastdraw::wideLine(c, x, y, ex, ey, width, colour);
    const float bx = x + r * 0.55f * std::cos(a), by = y + r * 0.55f * std::sin(a);
    for (int s = -1; s <= 1; s += 2) {
      const float b = a + s * 0.7f;
      fastdraw::wideLine(c, bx, by, bx + r * 0.3f * std::cos(b), by + r * 0.3f * std::sin(b), width * 0.8f, colour);
    }
  }
}

// Falling snow with no state: flake `i` of `count`, `t` seconds in, across a
// `w` by `h` screen. Each falls at its own speed and sways.
inline void snow(M5Canvas& c, int count, float t, float speed, float bright, float size = 1.0f) {
  const float w = c.width(), h = c.height();
  for (int i = 0; i < count; ++i) {
    const float fall = (0.4f + 0.6f * rnd(i * 3 + 1)) * speed;
    const float y = std::fmod(rnd(i * 3 + 2) * h + t * fall, h + 20.0f) - 10.0f;
    const float x = rnd(i * 3) * w + 12.0f * std::sin(t * (0.5f + rnd(i)) + i);
    const float r = size * (1.0f + 2.5f * rnd(i * 7));
    c.fillCircle(px(x), px(y), px(r), white(bright * (0.5f + 0.5f * rnd(i * 5))));
  }
}

// A wrapped present centred on (x, y): `w` wide, `h` tall, with a ribbon
// across both ways and a bow on top. `lid` lifts the lid by that many
// pixels.
inline void present(M5Canvas& c, float x, float y, float w, float h, uint16_t box, uint16_t ribbon, float lid = 0.0f,
                    bool bow = true) {
  const float lidH = h * 0.22f;
  c.fillRect(px(x - w / 2), px(y - h / 2 + lidH), px(w), px(h - lidH), box);
  c.fillRect(px(x - w * 0.08f), px(y - h / 2 + lidH), px(w * 0.16f), px(h - lidH), ribbon);
  const float ly = y - h / 2 - lid;
  c.fillRect(px(x - w * 0.56f), px(ly), px(w * 1.12f), px(lidH), box);
  c.fillRect(px(x - w * 0.08f), px(ly), px(w * 0.16f), px(lidH), ribbon);
  if (bow) {
    shapes::fillPetal(c, x, ly, -kPi * 0.82f, w * 0.38f, w * 0.26f, ribbon, 1.0f, 0.5f);
    shapes::fillPetal(c, x, ly, -kPi * 0.18f, w * 0.38f, w * 0.26f, ribbon, 1.0f, 0.5f);
    c.fillCircle(px(x), px(ly), px(w * 0.07f) + 1, ribbon);
  }
}

// A heart centred on (x, y), `s` across.
inline void heart(M5Canvas& c, float x, float y, float s, uint16_t colour) {
  const float r = s * 0.27f;
  c.fillCircle(px(x - r), px(y - r * 0.4f), px(r), colour);
  c.fillCircle(px(x + r), px(y - r * 0.4f), px(r), colour);
  c.fillTriangle(px(x - 2 * r), px(y - r * 0.1f), px(x + 2 * r), px(y - r * 0.1f), px(x), px(y + s * 0.55f), colour);
}

// A word in the big bold font, `scale` times its size.
inline void word(M5Canvas& c, const char* text, float x, float y, float scale, uint16_t colour,
                 const lgfx::IFont* font = &fonts::FreeSansBold24pt7b) {
  c.setFont(font);
  c.setTextSize(scale);
  c.setTextDatum(textdatum_t::middle_center);
  c.setTextColor(colour);
  c.drawString(text, px(x), px(y));
  c.setTextSize(1);
}

// A word with a dark outline, to read over anything.
inline void loudWord(M5Canvas& c, const char* text, float x, float y, float scale, uint16_t colour,
                     uint16_t outline = 0, const lgfx::IFont* font = &fonts::FreeSansBold24pt7b) {
  const int o = static_cast<int>(2 + scale);
  for (int dx = -1; dx <= 1; ++dx) {
    for (int dy = -1; dy <= 1; ++dy) {
      if (dx != 0 || dy != 0) word(c, text, x + dx * o, y + dy * o, scale, outline, font);
    }
  }
  word(c, text, x, y, scale, colour, font);
}

// A filled ring sector from radius r0 to r1 and angle a0 to a1.
inline void sector(M5Canvas& c, float cx, float cy, float r0, float r1, float a0, float a1, uint16_t colour) {
  const int x00 = px(cx + r0 * std::cos(a0)), y00 = px(cy + r0 * std::sin(a0));
  const int x01 = px(cx + r0 * std::cos(a1)), y01 = px(cy + r0 * std::sin(a1));
  const int x10 = px(cx + r1 * std::cos(a0)), y10 = px(cy + r1 * std::sin(a0));
  const int x11 = px(cx + r1 * std::cos(a1)), y11 = px(cy + r1 * std::sin(a1));
  c.fillTriangle(x00, y00, x01, y01, x11, y11, colour);
  c.fillTriangle(x00, y00, x11, y11, x10, y10, colour);
}

}  // namespace xmas
