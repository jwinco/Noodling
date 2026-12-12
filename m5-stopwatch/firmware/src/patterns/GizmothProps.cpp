#include "patterns/GizmothProps.h"

#include <algorithm>
#include <cmath>

#include "patterns/fastdraw.h"

namespace gizmothprops {

namespace {

constexpr float kPi = 3.14159265f;
constexpr float kTwoPi = 6.2831853f;

struct Rgb {
  float r, g, b;
};

inline float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }
inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
inline Rgb mix(Rgb a, Rgb b, float t) { return {mixf(a.r, b.r, t), mixf(a.g, b.g, t), mixf(a.b, b.b, t)}; }
inline Rgb scale(Rgb a, float k) { return {a.r * k, a.g * k, a.b * k}; }
inline uint16_t swap16(uint16_t v) { return static_cast<uint16_t>((v << 8) | (v >> 8)); }
inline float fract(float v) { return v - std::floor(v); }

Rgb hsvf(float h, float s, float v) {
  h -= std::floor(h);
  const float k = h * 6.0f;
  const int i = static_cast<int>(k) % 6;
  const float f = k - std::floor(k);
  const float p = v * (1 - s), q = v * (1 - s * f), t = v * (1 - s * (1 - f));
  switch (i) {
    case 0: return {v, t, p};
    case 1: return {q, v, p};
    case 2: return {p, v, t};
    case 3: return {p, q, v};
    case 4: return {t, p, v};
    default: return {v, p, q};
  }
}

uint16_t to565(Rgb c) {
  return static_cast<uint16_t>(static_cast<int>(clamp01(c.r) * 31) << 11 | static_cast<int>(clamp01(c.g) * 63) << 5 |
                               static_cast<int>(clamp01(c.b) * 31));
}

// The canvas's pixels (their two bytes are stored swapped).
struct Px {
  uint16_t* buf;
  int w, h;
  explicit Px(M5Canvas& c) : buf(static_cast<uint16_t*>(c.getBuffer())), w(c.width()), h(c.height()) {}
  bool in(int x, int y) const { return buf && static_cast<unsigned>(x) < static_cast<unsigned>(w) && static_cast<unsigned>(y) < static_cast<unsigned>(h); }
  Rgb get(int x, int y) const {
    const uint16_t c = swap16(buf[y * w + x]);
    return {(c >> 11) / 31.0f, ((c >> 5) & 63) / 63.0f, (c & 31) / 31.0f};
  }
  void set(int x, int y, Rgb c) { buf[y * w + x] = swap16(to565(c)); }
  void blend(int x, int y, Rgb c, float a) {
    if (!in(x, y) || a <= 0.004f) return;
    if (a >= 1.0f) return set(x, y, c);
    set(x, y, mix(get(x, y), c, a));
  }
  void add(int x, int y, Rgb c) {
    if (!in(x, y)) return;
    const Rgb o = get(x, y);
    set(x, y, {o.r + c.r, o.g + c.g, o.b + c.b});
  }
};

// Signed distances (negative inside), in the shape's own units.
float len(float x, float y) { return std::sqrt(x * x + y * y); }
float sdCircle(float u, float v, float cx, float cy, float r) { return len(u - cx, v - cy) - r; }
float sdEllipse(float u, float v, float cx, float cy, float rx, float ry) {
  // Close enough for drawing: scaled to the smaller radius.
  const float k = std::fmin(rx, ry);
  return (len((u - cx) / rx, (v - cy) / ry) - 1.0f) * k;
}
float sdBox(float u, float v, float cx, float cy, float hx, float hy, float round = 0.0f) {
  const float qx = std::fabs(u - cx) - hx + round, qy = std::fabs(v - cy) - hy + round;
  return len(std::fmax(qx, 0.0f), std::fmax(qy, 0.0f)) + std::fmin(std::fmax(qx, qy), 0.0f) - round;
}
float sdSeg(float u, float v, float ax, float ay, float bx, float by, float r) {
  const float px = u - ax, py = v - ay, dx = bx - ax, dy = by - ay;
  const float t = clamp01((px * dx + py * dy) / (dx * dx + dy * dy));
  return len(px - dx * t, py - dy * t) - r;
}
float sdTri(float u, float v, float x0, float y0, float x1, float y1, float x2, float y2) {
  const float e0x = x1 - x0, e0y = y1 - y0, e1x = x2 - x1, e1y = y2 - y1, e2x = x0 - x2, e2y = y0 - y2;
  const float v0x = u - x0, v0y = v - y0, v1x = u - x1, v1y = v - y1, v2x = u - x2, v2y = v - y2;
  auto proj = [](float vx, float vy, float ex, float ey, float* qx, float* qy) {
    const float t = clamp01((vx * ex + vy * ey) / (ex * ex + ey * ey));
    *qx = vx - ex * t, *qy = vy - ey * t;
  };
  float q0x, q0y, q1x, q1y, q2x, q2y;
  proj(v0x, v0y, e0x, e0y, &q0x, &q0y);
  proj(v1x, v1y, e1x, e1y, &q1x, &q1y);
  proj(v2x, v2y, e2x, e2y, &q2x, &q2y);
  const float s = (e0x * e2y - e0y * e2x) > 0.0f ? 1.0f : -1.0f;
  const float d0 = q0x * q0x + q0y * q0y, s0 = s * (v0x * e0y - v0y * e0x);
  const float d1 = q1x * q1x + q1y * q1y, s1 = s * (v1x * e1y - v1y * e1x);
  const float d2 = q2x * q2x + q2y * q2y, s2 = s * (v2x * e2y - v2y * e2x);
  const float d = std::fmin(d0, std::fmin(d1, d2));
  const float sg = std::fmin(s0, std::fmin(s1, s2));
  return -std::sqrt(d) * (sg < 0.0f ? -1.0f : 1.0f);
}
// A five-pointed star, point up.
float sdStar(float u, float v, float r, float inner) {
  const float a = std::atan2(u, -v);
  const float seg = kTwoPi / 5.0f;
  const float b = std::fabs(std::fmod(a + kTwoPi + seg * 0.5f, seg) - seg * 0.5f);
  const float d = len(u, v);
  const float px = d * std::sin(b), py = d * std::cos(b);
  // The edge from the point (0, r) to the inner corner.
  const float ix = inner * std::sin(seg * 0.5f), iy = inner * std::cos(seg * 0.5f);
  const float ex = ix, ey = iy - r;
  const float t = clamp01((px * ex + (py - r) * ey) / (ex * ex + ey * ey));
  const float dist = len(px - ex * t, py - r - ey * t);
  const float side = px * ey - (py - r) * ex;  // which side of the edge
  return side < 0.0f ? dist : -dist;
}

// Layers a shape onto the colour so far: `d` its distance, `e` a pixel.
struct Paint {
  Rgb col{0, 0, 0};
  float a = 0.0f;
  float e = 0.02f;
  void put(float d, Rgb c, float alpha = 1.0f) {
    const float k = clamp01(0.5f - d / e) * alpha;
    if (k <= 0.0f) return;
    col = a <= 0.0f ? c : mix(col, c, k);
    a = std::fmax(a, k);
  }
};

// A shape painted over a box round (x, y) of half-size r: `fn(u, v, paint)`
// is told each pixel's place in the shape's units (-1 to 1, v down) and
// paints it.
template <typename Fn>
void paintShape(M5Canvas& c, float x, float y, float r, float angle, float alpha, Fn fn) {
  Px px(c);
  if (!px.buf || r < 2.0f) return;
  const float ca = std::cos(angle), sa = std::sin(angle);
  const int reach = static_cast<int>(r * 1.15f) + 2;
  const float inv = 1.0f / r;
  for (int py = static_cast<int>(y) - reach; py <= static_cast<int>(y) + reach; ++py) {
    if (py < 0 || py >= px.h) continue;
    for (int pxi = static_cast<int>(x) - reach; pxi <= static_cast<int>(x) + reach; ++pxi) {
      if (pxi < 0 || pxi >= px.w) continue;
      const float dx = (pxi - x) * inv, dy = (py - y) * inv;
      Paint p;
      p.e = inv * 1.2f;
      fn(dx * ca + dy * sa, -dx * sa + dy * ca, p);
      if (p.a > 0.0f) px.blend(pxi, py, p.col, p.a * alpha);
    }
  }
}

// Light from above left, for a round thing: brighter there, darker below right.
float lit(float u, float v, float cx, float cy, float r) {
  return 0.75f + 0.4f * clamp01(-((u - cx) + (v - cy)) / (r * 1.4f) * 0.7f + 0.3f) - 0.15f;
}

// Gizmoth's party snacks, in the order of the list in fx/critter.cpp.
const Rgb kCrumbs[kFoods] = {
    {0.85f, 0.75f, 0.55f}, {0.8f, 0.65f, 0.4f},  {0.85f, 0.35f, 0.3f}, {0.9f, 0.5f, 1.0f},  {0.4f, 0.65f, 0.2f},
    {1.0f, 0.85f, 0.45f},  {0.3f, 1.0f, 0.5f},   {1.0f, 0.75f, 0.2f}, {0.95f, 0.95f, 1.0f}, {0.85f, 0.75f, 0.6f},
    {0.95f, 0.85f, 0.6f},  {1.0f, 0.85f, 0.35f}, {0.65f, 0.4f, 0.85f}, {0.55f, 0.28f, 0.15f}, {0.4f, 1.0f, 0.4f},
};

void paintFood(int id, float u, float v, Paint& p) {
  switch (id) {
    case 0: {  // half a burrito: foil round the bottom, the filling showing at the top
      const float wrap = sdBox(u, v, 0.0f, 0.1f, 0.48f, 0.78f, 0.3f);
      p.put(wrap, scale({0.92f, 0.82f, 0.6f}, lit(u, v, 0, 0, 0.8f)));
      p.put(sdEllipse(u, v, 0.0f, -0.6f, 0.42f, 0.2f), {0.55f, 0.3f, 0.15f});
      p.put(sdCircle(u, v, -0.18f, -0.62f, 0.09f), {0.95f, 0.85f, 0.3f});
      p.put(sdCircle(u, v, 0.15f, -0.58f, 0.08f), {0.3f, 0.75f, 0.3f});
      p.put(sdCircle(u, v, 0.02f, -0.68f, 0.07f), {0.9f, 0.25f, 0.2f});
      const float foil = std::fmax(sdBox(u, v, 0.0f, 0.4f, 0.5f, 0.5f, 0.28f), -(v - 0.05f - 0.06f * std::sin(u * 14.0f)));
      p.put(foil, scale({0.8f, 0.82f, 0.86f}, 0.8f + 0.35f * fract(u * 3.0f + v)));
      break;
    }
    case 1: {  // a Clif-style bar in a wrapper, dusted with playa
      const float bar = sdBox(u, v, 0.0f, 0.0f, 0.4f, 0.85f, 0.08f);
      p.put(bar, scale({0.85f, 0.62f, 0.3f}, 0.85f + 0.2f * clamp01(-u)));
      p.put(sdBox(u, v, 0.0f, -0.1f, 0.3f, 0.3f, 0.05f), {0.95f, 0.92f, 0.85f});
      p.put(sdSeg(u, v, -0.15f, 0.0f, 0.15f, -0.2f, 0.06f), {0.75f, 0.15f, 0.15f});
      // The crimped ends of the wrapper.
      p.put(std::fmax(std::fabs(std::fabs(v) - 0.8f) - 0.04f, std::fabs(u) - 0.42f), {0.6f, 0.4f, 0.2f});
      const float du = fract(u * 6.0f + 0.37f * std::floor(v * 6.0f)) - 0.5f, dv = fract(v * 6.0f) - 0.5f;
      if (bar < -0.04f) p.put(len(du, dv) - 0.07f, {0.92f, 0.88f, 0.78f}, 0.7f);
      break;
    }
    case 2: {  // a rasher of bacon, wavy
      const float vv = std::fmax(-0.85f, std::fmin(0.85f, v));
      const float wave = 0.22f * std::sin(vv * 6.0f);
      const float d = std::fabs(u - wave) - 0.32f;
      const float strip = std::fmax(d, std::fabs(v) - 0.9f);
      p.put(strip, {0.7f, 0.2f, 0.15f});
      p.put(std::fmax(std::fabs(u - wave - 0.02f) - 0.07f, std::fabs(v) - 0.85f), {1.0f, 0.82f, 0.7f});
      p.put(std::fmax(std::fabs(u - wave + 0.2f) - 0.04f, std::fabs(v) - 0.8f), {0.95f, 0.65f, 0.55f}, 0.8f);
      break;
    }
    case 3: {  // a sequin, shimmering
      const float d = sdCircle(u, v, 0.0f, 0.0f, 0.75f);
      const float a = std::atan2(v, u);
      p.put(d, hsvf(0.78f + 0.15f * std::sin(a * 3.0f + u * 2.0f), 0.55f, 0.75f + 0.25f * std::sin(a * 6.0f)));
      p.put(sdCircle(u, v, 0.0f, 0.0f, 0.14f), {0.05f, 0.03f, 0.08f});
      p.put(sdCircle(u, v, -0.3f, -0.32f, 0.12f), {1.0f, 1.0f, 1.0f}, 0.85f);
      break;
    }
    case 4: {  // a pickle, bumpy, standing up
      const float d = sdEllipse(u, v, 0.0f, 0.0f, 0.42f, 0.88f);
      p.put(d, scale({0.42f, 0.62f, 0.18f}, lit(u, v, 0, 0, 0.6f)));
      const float bumps[6][2] = {{-0.2f, -0.5f}, {0.15f, -0.2f}, {-0.18f, 0.15f}, {0.2f, 0.45f}, {-0.05f, 0.65f}, {0.22f, -0.6f}};
      for (auto& b : bumps) p.put(sdCircle(u, v, b[0], b[1], 0.07f), {0.62f, 0.8f, 0.35f});
      break;
    }
    case 5: {  // a cup of cold ramen, noodles over the top
      const float cup = std::fmax(sdBox(u, v, 0.0f, 0.25f, 0.6f - 0.15f * clamp01((v + 0.35f) / 1.2f), 0.6f, 0.05f), 0.0f);
      p.put(cup, scale({0.95f, 0.95f, 0.92f}, 0.85f + 0.15f * clamp01(-u)));
      p.put(std::fmax(cup, std::fabs(v - 0.2f) - 0.1f), {0.85f, 0.15f, 0.15f});
      for (int k = 0; k < 3; ++k) {
        const float uu = std::fmax(-0.6f, std::fmin(0.6f, u));
        const float nv = -0.42f - k * 0.12f + 0.07f * std::sin(uu * 12.0f + k * 2.0f);
        p.put(std::fmax(std::fabs(v - nv) - 0.05f, std::fabs(u) - 0.62f), {1.0f, 0.88f, 0.5f});
      }
      break;
    }
    case 6: {  // a glow stick, glowing
      const float d = sdSeg(u, v, -0.25f, 0.8f, 0.25f, -0.8f, 0.17f);
      p.put(d - 0.18f, {0.1f, 0.55f, 0.2f}, 0.45f);
      p.put(d, {0.35f, 1.0f, 0.5f});
      p.put(sdSeg(u, v, -0.3f, 0.7f, 0.18f, -0.85f, 0.04f), {0.85f, 1.0f, 0.85f}, 0.8f);
      break;
    }
    case 7: {  // a grilled cheese, toasted, cheese oozing out the side
      const float bread = sdBox(u, v, 0.0f, 0.05f, 0.72f, 0.72f, 0.25f);
      p.put(bread, {0.72f, 0.42f, 0.15f});
      p.put(bread + 0.09f, scale({0.92f, 0.68f, 0.32f}, lit(u, v, 0, 0, 0.8f)));
      p.put(sdBox(u, v, 0.0f, 0.82f, 0.5f, 0.06f, 0.05f), {1.0f, 0.78f, 0.2f});
      p.put(sdEllipse(u, v, 0.3f, 0.95f, 0.1f, 0.14f), {1.0f, 0.78f, 0.2f});
      for (int k = 0; k < 3; ++k) p.put(sdSeg(u, v, -0.45f + k * 0.3f, -0.4f, -0.3f + k * 0.3f, 0.4f, 0.03f), {0.6f, 0.32f, 0.1f}, 0.6f);
      break;
    }
    case 8: {  // an electrolyte tab, fizzing
      const float d = sdCircle(u, v, 0.0f, 0.1f, 0.65f);
      p.put(d, scale({0.95f, 0.95f, 1.0f}, lit(u, v, 0, 0.1f, 0.65f)));
      p.put(std::fmax(std::fabs(u) - 0.03f, std::fabs(v - 0.1f) - 0.5f), {0.7f, 0.72f, 0.8f});
      const float fizz[5][3] = {{-0.4f, -0.75f, 0.08f}, {0.1f, -0.85f, 0.06f}, {0.45f, -0.7f, 0.07f}, {-0.1f, -0.65f, 0.05f}, {0.3f, -0.95f, 0.05f}};
      for (auto& f : fizz) p.put(std::fabs(sdCircle(u, v, f[0], f[1], f[2])) - 0.02f, {0.6f, 0.85f, 1.0f});
      break;
    }
    case 9: {  // a handful of playa dust
      const float puffs[6][3] = {{0.0f, 0.1f, 0.5f}, {-0.45f, 0.25f, 0.35f}, {0.45f, 0.25f, 0.38f}, {-0.2f, -0.3f, 0.33f}, {0.25f, -0.25f, 0.3f}, {0.0f, 0.5f, 0.35f}};
      float d = 9.0f;
      for (auto& pf : puffs) d = std::fmin(d, sdCircle(u, v, pf[0], pf[1], pf[2]));
      p.put(d, scale({0.88f, 0.8f, 0.68f}, lit(u, v, 0, 0, 0.8f)));
      const float gu = fract(u * 5.0f + 0.5f * std::floor(v * 5.0f)) - 0.5f, gv = fract(v * 5.0f) - 0.5f;
      if (d < -0.05f) p.put(len(gu, gv) - 0.06f, {0.7f, 0.62f, 0.5f}, 0.7f);
      break;
    }
    case 10: {  // a pierogi, a half moon with a crimped edge
      const float a = std::atan2(v - 0.3f, u);
      const float d = std::fmax(len(u, v - 0.3f) - 0.82f - 0.05f * std::cos(a * 16.0f), v - 0.35f);
      p.put(d, scale({0.98f, 0.88f, 0.62f}, lit(u, v, 0, 0, 0.8f)));
      p.put(std::fmax(std::fabs(len(u, v - 0.3f) - 0.72f) - 0.02f, v - 0.3f), {0.85f, 0.7f, 0.4f});
      p.put(sdEllipse(u, v, -0.2f, -0.05f, 0.18f, 0.09f), {0.95f, 0.75f, 0.35f}, 0.7f);
      break;
    }
    case 11: {  // a lost earring: a gold hoop with a gem
      const float hoop = std::fabs(sdCircle(u, v, 0.0f, -0.2f, 0.55f)) - 0.08f;
      p.put(hoop, scale({1.0f, 0.82f, 0.3f}, 0.8f + 0.3f * clamp01(-u - v)));
      const float gem = sdTri(u, v, -0.22f, 0.45f, 0.22f, 0.45f, 0.0f, 0.9f) - 0.02f;
      p.put(std::fmin(gem, sdCircle(u, v, 0.0f, 0.45f, 0.2f)), {0.25f, 0.9f, 0.85f});
      p.put(sdCircle(u, v, -0.06f, 0.4f, 0.06f), {1.0f, 1.0f, 1.0f}, 0.8f);
      break;
    }
    case 12: {  // a frozen grape, frosty
      const float d = sdCircle(u, v, 0.0f, 0.1f, 0.72f);
      p.put(d, scale({0.6f, 0.35f, 0.82f}, lit(u, v, 0, 0.1f, 0.72f)));
      const float gu = fract(u * 7.0f + 0.4f * std::floor(v * 7.0f)) - 0.5f, gv = fract(v * 7.0f) - 0.5f;
      if (d < -0.03f) p.put(len(gu, gv) - 0.1f, {0.9f, 0.93f, 1.0f}, 0.55f);
      p.put(sdSeg(u, v, 0.0f, -0.6f, 0.08f, -0.9f, 0.05f), {0.45f, 0.35f, 0.2f});
      break;
    }
    case 13: {  // a strip of beef jerky, ragged
      const float edge = 0.06f * std::sin(v * 17.0f) + 0.04f * std::sin(v * 31.0f + 1.0f);
      const float d = std::fmax(std::fabs(u + 0.12f * v) - 0.32f - edge, std::fabs(v) - 0.88f);
      p.put(d, scale({0.5f, 0.24f, 0.12f}, 0.8f + 0.3f * fract(v * 4.0f + u)));
      for (int k = 0; k < 4; ++k) p.put(sdSeg(u, v, -0.15f, -0.6f + k * 0.38f, 0.12f, -0.5f + k * 0.38f, 0.025f), {0.35f, 0.15f, 0.08f}, 0.8f);
      break;
    }
    default: {  // a mystery gummy bear, see-through green
      float d = sdCircle(u, v, 0.0f, -0.45f, 0.36f);
      d = std::fmin(d, sdCircle(u, v, -0.28f, -0.78f, 0.13f));
      d = std::fmin(d, sdCircle(u, v, 0.28f, -0.78f, 0.13f));
      d = std::fmin(d, sdEllipse(u, v, 0.0f, 0.3f, 0.48f, 0.55f));
      d = std::fmin(d, sdCircle(u, v, -0.5f, 0.05f, 0.16f));
      d = std::fmin(d, sdCircle(u, v, 0.5f, 0.05f, 0.16f));
      d = std::fmin(d, sdCircle(u, v, -0.3f, 0.82f, 0.17f));
      d = std::fmin(d, sdCircle(u, v, 0.3f, 0.82f, 0.17f));
      p.put(d, scale({0.35f, 1.0f, 0.4f}, 0.7f + 0.4f * clamp01(-u - v)), 0.9f);
      p.put(sdCircle(u, v, -0.15f, -0.5f, 0.1f), {0.9f, 1.0f, 0.9f}, 0.7f);
      break;
    }
  }
}

}  // namespace

uint16_t foodCrumb(int id, int n) {
  const Rgb c = kCrumbs[((id % kFoods) + kFoods) % kFoods];
  return to565(scale(c, 0.8f + 0.1f * (n % 3)));
}

void food(M5Canvas& c, int id, float x, float y, float r, int bites, float angle, float alpha) {
  if (bites >= 3) return;
  // The bites come from the top, where the mouth is, each with a row of
  // little tooth marks round its edge.
  static constexpr float kBite[3][3] = {{-0.45f, -0.95f, 0.5f}, {0.4f, -0.85f, 0.55f}, {0.0f, -0.35f, 0.62f}};
  paintShape(c, x, y, r, angle, alpha, [&](float u, float v, Paint& p) {
    paintFood(id, u, v, p);
    for (int b = 0; b < bites; ++b) {
      const float du = u - kBite[b][0], dv = v - kBite[b][1];
      const float a = std::atan2(dv, du);
      const float d = len(du, dv) - kBite[b][2] * (1.0f + 0.06f * std::cos(a * 18.0f));
      p.a *= clamp01(0.5f + d / p.e);
    }
  });
}

void glass(M5Canvas& c, float x, float y, float h, float tilt, float fill, float alpha, float* lipX, float* lipY,
           bool bottle) {
  // The glass in its own units: 1 tall from the middle to the rim, a little
  // wider at the top. Tipped by `tilt` towards the left.
  const float a = -tilt;  // positive tips the rim to the left, towards its mouth
  const float ca = std::cos(a), sa = std::sin(a);
  auto halfWidth = [](float ly) { return 0.56f - 0.1f * (ly + 1.0f) * 0.5f; };  // ly -1 rim, 1 bottom
  // The lip nearest the mouth: the rim's left corner.
  // A baby's bottle drinks from the tip of its teat.
  const float lx0 = bottle ? 0.0f : -halfWidth(-1.0f), ly0 = bottle ? -1.5f : -1.0f;
  if (lipX) *lipX = x + h * (lx0 * ca - ly0 * sa);
  if (lipY) *lipY = y + h * (lx0 * sa + ly0 * ca);
  // Where the water's surface is: level on the screen, high enough to hold
  // `fill` of the glass. Found by sampling the inside of the glass.
  float level = 1e9f;
  fill = clamp01(fill);
  if (fill > 0.01f) {
    float heights[16 * 24];
    int n = 0;
    for (int j = 0; j < 24; ++j) {
      const float ly = -1.0f + (j + 0.5f) / 24.0f * 1.9f;
      for (int i = 0; i < 16; ++i) {
        const float lx = (-1.0f + (i + 0.5f) / 16.0f * 2.0f) * halfWidth(ly) * 0.88f;
        heights[n++] = lx * sa + ly * ca;  // how far down the screen
      }
    }
    const int keep = static_cast<int>(fill * n);
    std::nth_element(heights, heights + (n - keep), heights + n);
    level = keep > 0 ? heights[n - keep] : 1e9f;
  }
  Px px(c);
  if (!px.buf) return;
  const int reach = static_cast<int>(h * (bottle ? 1.6f : 1.25f)) + 2;
  const float inv = 1.0f / h, e = inv * 1.2f;
  const float wall = 0.09f;
  const Rgb deep = bottle ? Rgb{0.92f, 0.88f, 0.8f} : Rgb{0.15f, 0.45f, 0.95f};
  const Rgb shallow = bottle ? Rgb{1.0f, 0.98f, 0.93f} : Rgb{0.55f, 0.85f, 1.0f};
  for (int py = static_cast<int>(y) - reach; py <= static_cast<int>(y) + reach; ++py) {
    if (py < 0 || py >= px.h) continue;
    for (int pxi = static_cast<int>(x) - reach; pxi <= static_cast<int>(x) + reach; ++pxi) {
      if (pxi < 0 || pxi >= px.w) continue;
      const float dx = (pxi - x) * inv, dy = (py - y) * inv;
      const float lx = dx * ca + dy * sa, ly = -dx * sa + dy * ca;
      if (ly < (bottle ? -1.55f : -1.05f) || ly > 1.05f) continue;
      const float hw = halfWidth(ly);
      if (bottle) {
        // A soft teat on a pastel blue cap.
        const float teat = std::sqrt(lx * lx / (0.2f * 0.2f) + (ly + 1.22f) * (ly + 1.22f) / (0.28f * 0.28f)) - 1.0f;
        const float tk = clamp01(0.5f - teat * 0.22f / e);
        if (tk > 0.0f) px.blend(pxi, py, mix({0.98f, 0.82f, 0.62f}, {1.0f, 0.92f, 0.8f}, clamp01(-lx * 3.0f)), tk * alpha);
        const float cap = std::fmax(std::fabs(lx) - (halfWidth(-1.0f) + 0.06f), std::fabs(ly + 1.02f) - 0.11f);
        const float ck = clamp01(0.5f - cap / e);
        if (ck > 0.0f) px.blend(pxi, py, {0.55f, 0.75f, 1.0f}, ck * alpha);
        if (ly < -0.95f) continue;
      }
      const float side = std::fabs(lx) - hw;      // < 0 inside the sides
      const float bottom = ly - 1.0f;              // < 0 above the bottom
      const float outer = std::fmax(side, std::fmax(bottom, -1.0f - ly));
      if (outer > e) continue;
      const float inner = std::fmax(side + wall, std::fmax(bottom + wall * 1.6f, -1.0f - ly));
      // The water, with a bright line along its surface.
      if (inner < 0.0f && dy > level) {
        const float k = clamp01(0.5f - inner / e);
        const float depth = (dy - level) * 3.0f;
        Rgb water = mix(shallow, deep, clamp01(depth));
        if (dy - level < 0.05f) water = bottle ? Rgb{1.0f, 1.0f, 1.0f} : Rgb{0.85f, 0.97f, 1.0f};
        px.blend(pxi, py, water, k * 0.92f * alpha);
      } else if (inner < 0.0f) {
        px.add(pxi, py, {0.06f * alpha, 0.08f * alpha, 0.1f * alpha});  // the empty glass, faintly
      }
      // The glass itself: bright walls, a shine down one side, a rim.
      const float glassK = clamp01(0.5f - outer / e) * (1.0f - clamp01(0.5f - inner / e));
      if (glassK > 0.0f) px.blend(pxi, py, {0.85f, 0.95f, 1.0f}, glassK * alpha);
      if (inner < 0.0f && std::fabs(lx + hw * 0.55f) < 0.06f && ly > -0.8f && ly < 0.6f) {
        px.add(pxi, py, {0.25f * alpha, 0.28f * alpha, 0.3f * alpha});
      }
    }
  }
}

void ball(M5Canvas& c, float x, float y, float r, float spin, float squash) {
  // Squashed flat at the bottom when it bounces; stripes of six colours
  // round it, turning.
  static const Rgb kStripes[6] = {{1.0f, 0.2f, 0.25f}, {1.0f, 0.85f, 0.2f}, {0.2f, 0.55f, 1.0f},
                                  {1.0f, 1.0f, 1.0f},  {0.25f, 0.8f, 0.35f}, {1.0f, 0.5f, 0.1f}};
  const float sy = 1.0f - squash, sx = 1.0f + squash * 0.6f;
  paintShape(c, x, y + r * squash, r * sx, 0.0f, 1.0f, [&](float u, float v, Paint& p) {
    const float uu = u, vv = v * sx / sy;
    const float d = len(uu, vv) - 1.0f;
    if (d > p.e) return;
    const float a = std::atan2(vv, uu) + spin;
    const int s = static_cast<int>(std::floor((a + kTwoPi * 4.0f) / kTwoPi * 6.0f)) % 6;
    const float w = std::sqrt(std::fmax(0.0f, 1.0f - uu * uu - vv * vv));
    const float light = clamp01(0.35f + 0.75f * clamp01(-0.45f * uu - 0.5f * vv + 0.7f * w));
    Rgb col = scale(kStripes[s], light);
    if (len(uu + 0.35f, vv + 0.4f) < 0.18f) col = mix(col, {1, 1, 1}, 0.75f);  // a shine
    if (len(uu, vv) < 0.14f) col = {0.95f, 0.95f, 0.95f};
    p.put(d, col);
  });
}

void blanket(M5Canvas& c, float bx, float by, float rb, float up, float time) {
  if (up <= 0.01f) return;
  (void)time;
  // Its top edge rises from below the body to just under the chin.
  const float top = mixf(1.5f, 0.55f, clamp01(up));
  static const Rgb kPatch[4] = {{0.55f, 0.3f, 0.8f}, {0.95f, 0.45f, 0.65f}, {0.35f, 0.6f, 0.95f}, {0.45f, 0.75f, 0.55f}};
  Px px(c);
  if (!px.buf) return;
  const float inv = 1.0f / rb, e = inv * 1.2f;
  const int x0 = static_cast<int>(bx - rb * 1.4f), x1 = static_cast<int>(bx + rb * 1.4f);
  const int y0 = static_cast<int>(by + rb * (top - 0.1f)), y1 = static_cast<int>(by + rb * 1.45f);
  for (int py = y0; py <= y1; ++py) {
    if (py < 0 || py >= px.h) continue;
    const float v = (py - by) * inv;
    for (int pxi = x0; pxi <= x1; ++pxi) {
      if (pxi < 0 || pxi >= px.w) continue;
      const float u = (pxi - bx) * inv;
      const float edge = top + 0.05f * std::sin(u * 7.0f);
      // Wrapped round the body, a little wider than the fur.
      const float d = std::fmax(len(u, v * 0.92f) - 1.25f, edge - v);
      const float k = clamp01(0.5f - d / e);
      if (k <= 0.0f) continue;
      const float fromTop = v - edge;
      Rgb col;
      if (fromTop < 0.16f) {
        col = {0.95f, 0.92f, 0.85f};  // the folded-over sheet
        if (fromTop > 0.12f) col = {0.75f, 0.7f, 0.65f};
      } else {
        const int cu = static_cast<int>(std::floor(u * 2.4f + 10.0f)), cv = static_cast<int>(std::floor((v - edge) * 2.4f));
        col = kPatch[(cu * 3 + cv * 5 + (cu & cv)) & 3];
        const float fu = fract(u * 2.4f + 10.0f), fv = fract((v - edge) * 2.4f);
        // Stitches round each patch.
        const bool stitch = (fu < 0.06f || fu > 0.94f) ? fract(v * 14.0f) < 0.5f : ((fv < 0.06f || fv > 0.94f) && fract(u * 14.0f) < 0.5f);
        if (stitch) col = mix(col, {1, 1, 1}, 0.5f);
      }
      // Curved over the body: darker towards the sides and the bottom.
      col = scale(col, (0.95f - 0.3f * u * u / 1.7f) * (1.0f - 0.25f * clamp01(v - 0.9f)));
      px.blend(pxi, py, col, k);
    }
  }
}

void night(M5Canvas& c, float cx, float cy, float R, float k, float time) {
  if (k <= 0.01f) return;
  const float mx = cx - R * 0.5f, my = cy - R * 0.5f, mr = R * 0.12f;
  paintShape(c, mx, my, mr * 1.4f, 0.0f, k, [&](float u, float v, Paint& p) {
    const float d = std::fmax(sdCircle(u, v, 0.0f, 0.0f, 0.7f), -sdCircle(u, v, 0.32f, -0.22f, 0.58f));
    p.put(d - 0.15f, {0.35f, 0.32f, 0.15f}, 0.45f);
    p.put(d, {1.0f, 0.93f, 0.55f});
  });
  static constexpr float kStars[7][3] = {{-0.25f, -0.62f, 1.0f}, {0.3f, -0.58f, 0.7f}, {0.52f, -0.4f, 1.1f}, {-0.68f, -0.2f, 0.8f},
                                         {0.66f, -0.12f, 0.9f},  {0.08f, -0.68f, 0.6f}, {-0.45f, -0.72f, 0.7f}};
  for (int i = 0; i < 7; ++i) {
    const float tw = 0.55f + 0.45f * std::sin(time * (1.3f + 0.3f * i) + i * 2.1f);
    const float s = R * 0.025f * kStars[i][2] * (0.7f + 0.3f * tw);
    const float x = cx + kStars[i][0] * R, y = cy + kStars[i][1] * R;
    const uint16_t col = to565(scale({1.0f, 0.95f, 0.75f}, k * tw));
    fastdraw::wideLine(c, x - s * 1.6f, y, x + s * 1.6f, y, s * 0.35f, col);
    fastdraw::wideLine(c, x, y - s * 1.6f, x, y + s * 1.6f, s * 0.35f, col);
    fastdraw::circle(c, x, y, s * 0.5f, col);
  }
}

void sun(M5Canvas& c, float x, float y, float r, float k, float time) {
  if (k <= 0.01f) return;
  const uint16_t ray = to565(scale({1.0f, 0.75f, 0.2f}, k));
  for (int i = 0; i < 10; ++i) {
    const float a = i * kTwoPi / 10.0f + time * 0.4f;
    const float l = r * (1.45f + 0.15f * std::sin(time * 4.0f + i));
    fastdraw::wideLine(c, x + std::cos(a) * r * 1.15f, y + std::sin(a) * r * 1.15f, x + std::cos(a) * l, y + std::sin(a) * l,
                       r * 0.1f, ray);
  }
  paintShape(c, x, y, r, 0.0f, k, [&](float u, float v, Paint& p) {
    p.put(sdCircle(u, v, 0, 0, 1.0f), scale({1.0f, 0.85f, 0.25f}, 0.9f + 0.2f * clamp01(-u - v)));
    // A happy face.
    p.put(sdCircle(u, v, -0.33f, -0.15f, 0.1f), {0.5f, 0.25f, 0.05f});
    p.put(sdCircle(u, v, 0.33f, -0.15f, 0.1f), {0.5f, 0.25f, 0.05f});
    p.put(std::fmax(std::fabs(sdCircle(u, v, 0.0f, 0.05f, 0.45f)) - 0.06f, -(v - 0.2f)), {0.5f, 0.25f, 0.05f});
  });
}

void heart(M5Canvas& c, float x, float y, float r, float hue, float k) {
  if (k <= 0.01f) return;
  const Rgb col = hsvf(hue, 0.65f, 1.0f);
  paintShape(c, x, y, r, 0.0f, k, [&](float u, float v, Paint& p) {
    const float d = std::fmin(std::fmin(sdCircle(u, v, -0.42f, -0.25f, 0.47f), sdCircle(u, v, 0.42f, -0.25f, 0.47f)),
                              sdTri(u, v, -0.86f, -0.1f, 0.86f, -0.1f, 0.0f, 0.9f));
    p.put(d, scale(col, 0.85f + 0.3f * clamp01(-u - v)));
    p.put(sdCircle(u, v, -0.45f, -0.35f, 0.14f), {1, 1, 1}, 0.6f);
  });
}

void note(M5Canvas& c, float x, float y, float r, float hue, float k) {
  if (k <= 0.01f) return;
  const Rgb col = scale(hsvf(hue, 0.6f, 1.0f), 1.0f);
  paintShape(c, x, y, r, 0.0f, k, [&](float u, float v, Paint& p) {
    float d = sdEllipse(u, v, -0.25f, 0.62f, 0.34f, 0.25f);
    d = std::fmin(d, sdSeg(u, v, 0.06f, 0.6f, 0.06f, -0.75f, 0.08f));
    d = std::fmin(d, sdSeg(u, v, 0.06f, -0.75f, 0.55f, -0.4f, 0.1f));
    p.put(d, col);
  });
}

}  // namespace gizmothprops
