#include "patterns/holiday/HolidayShows.h"

#include <algorithm>
#include <cmath>

// Both shows write straight into the canvas's pixels (stored with their two
// bytes swapped), the way Gizmoth does, so light can be worked out for every
// pixel: a leaf's waxy shine, a berry's highlight, wax glowing from inside.
namespace {

constexpr float kPi = 3.14159265f;

struct Rgb {
  float r, g, b;
};

inline float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }
inline float smooth(float e0, float e1, float x) {
  const float t = clamp01((x - e0) / (e1 - e0));
  return t * t * (3.0f - 2.0f * t);
}
inline Rgb mix(Rgb a, Rgb b, float t) { return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t}; }
inline Rgb scale(Rgb a, float k) { return {a.r * k, a.g * k, a.b * k}; }
inline Rgb plus(Rgb a, Rgb b) { return {a.r + b.r, a.g + b.g, a.b + b.b}; }

struct Pixels {
  uint16_t* buf;
  int w, h;

  static uint16_t swap16(uint16_t v) { return static_cast<uint16_t>((v << 8) | (v >> 8)); }
  Rgb get(int x, int y) const {
    const uint16_t c = swap16(buf[y * w + x]);
    return {(c >> 11) / 31.0f, ((c >> 5) & 63) / 63.0f, (c & 31) / 31.0f};
  }
  // Ordered dither, so soft glows don't break into rings of 16-bit colour.
  void set(int x, int y, Rgb c) {
    static constexpr uint8_t kBayer[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
    const float d = kBayer[(y & 3) * 4 + (x & 3)] / 16.0f;
    const int r = std::min(31, static_cast<int>(clamp01(c.r) * 31.0f + d)),
              g = std::min(63, static_cast<int>(clamp01(c.g) * 63.0f + d)),
              b = std::min(31, static_cast<int>(clamp01(c.b) * 31.0f + d));
    buf[y * w + x] = swap16(static_cast<uint16_t>(r << 11 | g << 5 | b));
  }
  void blend(int x, int y, Rgb c, float a) {
    if (a >= 0.999f) return set(x, y, c);
    set(x, y, mix(get(x, y), c, a));
  }
  void add(int x, int y, Rgb c) { set(x, y, plus(get(x, y), c)); }
};

// Light from the upper left and in front, drifting a little over time.
struct Light {
  float lx, ly, lz;  // toward the light
  float hx, hy, hz;  // halfway between it and the eye, for shine
};

Light lightAt(float t) {
  float lx = -0.45f + 0.16f * std::sin(t * 0.21f), ly = -0.55f + 0.10f * std::sin(t * 0.17f + 1.0f), lz = 0.70f;
  float n = 1.0f / std::sqrt(lx * lx + ly * ly + lz * lz);
  lx *= n, ly *= n, lz *= n;
  float hx = lx, hy = ly, hz = lz + 1.0f;
  n = 1.0f / std::sqrt(hx * hx + hy * hy + hz * hz);
  return {lx, ly, lz, hx * n, hy * n, hz * n};
}

inline float pow8(float x) {
  x *= x;
  x *= x;
  return x * x;
}

// ------------------------------------------------------------- holly ---

constexpr int kTable = HollyPattern::kTable;

// A leaf's half-width along its length, 0 to 1. Kept in the pattern (in
// PSRAM) rather than here, to spare internal RAM.
void makeEnvelope(float* gEnvelope) {
  for (int i = 0; i < kTable; ++i) {
    const float t = i / (kTable - 1.0f);
    float w;
    if (t < 0.05f) {
      w = 0.06f;  // the stalk
    } else {
      const float s = (t - 0.05f) / 0.95f;
      w = std::pow(std::sin(kPi * (0.04f + 0.96f * s)), 0.7f) * (1.0f - 0.22f * s);
      w *= std::fmin(1.0f, (1.0f - s) * 3.2f);  // a sharp point at the tip
      w = std::fmax(w, 0.06f * (1.0f - s));
    }
    gEnvelope[i] = w;
  }
}

struct Leaf {
  float angle;   // which way it points from the middle, radians (y down)
  float length;  // pixels
  float width;   // half-width at its widest, pixels
  int spikes;    // points along each side
  float bend;    // how far its midrib curves, as a share of the width
};

constexpr Leaf kLeaves[] = {
    {2.50f, 138.0f, 50.0f, 3, -0.10f},  // behind, lower left
    {0.62f, 172.0f, 58.0f, 4, 0.10f},   // behind, lower right
    {-2.42f, 200.0f, 68.0f, 4, 0.12f},  // upper left
    {-0.66f, 190.0f, 64.0f, 4, -0.12f}, // upper right
};

void drawLeaf(Pixels& px, const float* gEnvelope, const Leaf& leaf, float cx, float cy, float angle, const Light& L, int index) {
  const float ca = std::cos(angle), sa = std::sin(angle);
  const float bx = cx + ca * 12.0f, by = cy + sa * 12.0f;  // the stalk starts just off the middle
  const float L0 = leaf.length, W = leaf.width;
  // The box it can reach.
  float minX = bx, maxX = bx, minY = by, maxY = by;
  const float corners[4][2] = {{0, -W}, {0, W}, {L0, -W}, {L0, W}};
  for (const auto& c : corners) {
    const float x = bx + c[0] * ca - c[1] * sa, y = by + c[0] * sa + c[1] * ca;
    minX = std::fmin(minX, x), maxX = std::fmax(maxX, x), minY = std::fmin(minY, y), maxY = std::fmax(maxY, y);
  }
  const int x0 = std::max(0, static_cast<int>(minX) - 1), x1 = std::min(px.w - 1, static_cast<int>(maxX) + 1);
  const int y0 = std::max(0, static_cast<int>(minY) - 1), y1 = std::min(px.h - 1, static_cast<int>(maxY) + 1);
  const Rgb green{0.035f, 0.20f, 0.07f};
  const Rgb rib{0.42f, 0.50f, 0.20f};
  const Rgb shine{0.85f, 0.95f, 0.88f};
  // In 2 x 2 squares (update 54): every pixel was too slow on the watch.
  for (int y = y0 & ~1; y < y1; y += 2) {
    const float dy = y + 0.5f - by;
    for (int x = x0 & ~1; x < x1; x += 2) {
      const float dx = x + 0.5f - bx;
      const float u = dx * ca + dy * sa;
      if (u < 0.0f || u > L0) continue;
      float v = -dx * sa + dy * ca;
      if (std::fabs(v) > W * 1.2f) continue;
      const float t = u / L0;
      const int ti = static_cast<int>(t * (kTable - 1));
      v -= leaf.bend * W * std::sin(kPi * t);  // the midrib curves a little
      const float sp = t * leaf.spikes + 0.35f;
      const float s = sp - std::floor(sp);
      const float scallop = t < 0.08f ? 1.0f : 1.0f - 0.27f * std::sin(kPi * s);
      const float edge = W * gEnvelope[ti] * scallop;
      const float av = std::fabs(v);
      const float d = edge - av;
      if (d < -1.0f) continue;
      const float alpha = clamp01((d + 1.0f) * 0.5f);

      // Shape: folded up along the midrib, each stretch between two spines
      // bulging the other way, arched along its length.
      const float side = v >= 0.0f ? 1.0f : -1.0f;
      const float a = edge > 1.0f ? av / edge : 0.0f;
      const float par = (static_cast<int>(sp) + index) & 1 ? 1.0f : -1.0f;
      const float bulge = std::sin(kPi * s);
      const float slopeV = side * (0.45f + 1.1f * a * bulge * par);
      const float slopeU = 0.7f * std::cos(kPi * s) * par * a + 0.35f * std::cos(kPi * t);
      float nu = -slopeU, nv = -slopeV, nz = 1.0f;
      const float nl = 1.0f / std::sqrt(nu * nu + nv * nv + 1.0f);
      nu *= nl, nv *= nl, nz *= nl;
      const float nx = nu * ca - nv * sa, ny = nu * sa + nv * ca;
      const float diff = std::fmax(0.0f, nx * L.lx + ny * L.ly + nz * L.lz);
      const float sh = std::fmax(0.0f, nx * L.hx + ny * L.hy + nz * L.hz);
      const float s8 = pow8(sh), s32 = s8 * s8 * s8 * s8;
      Rgb c = scale(green, 0.22f + 1.05f * diff);
      // The pale midrib and a faint yellow edge.
      const float m = std::exp(-v * v / 5.0f) * (1.0f - 0.6f * t);
      c = plus(c, scale(rib, 0.5f * m));
      c = plus(c, scale(Rgb{0.20f, 0.22f, 0.05f}, 0.6f * smooth(edge - 2.5f, edge, av)));
      // A brown tip on each spine.
      if (s < 0.06f && a > 0.85f) c = mix(c, Rgb{0.30f, 0.24f, 0.08f}, 0.5f);
      // The waxy shine.
      c = plus(c, scale(shine, 1.05f * s32 + 0.06f * s8));
      px.blend(x, y, c, alpha), px.blend(x + 1, y, c, alpha);
      px.blend(x, y + 1, c, alpha), px.blend(x + 1, y + 1, c, alpha);
    }
  }
}

struct Berry {
  float x, y, r;  // from the middle of the sprig
};
constexpr Berry kBerries[] = {
    {-26.0f, 16.0f, 18.0f}, {24.0f, 13.0f, 18.0f}, {-15.0f, -8.0f, 22.0f}, {14.0f, -13.0f, 21.0f}, {1.0f, 14.0f, 23.0f},
};

void drawBerry(Pixels& px, float bx, float by, float r, const Light& L) {
  const int x0 = std::max(0, static_cast<int>(bx - r) - 1), x1 = std::min(px.w - 1, static_cast<int>(bx + r) + 1);
  const int y0 = std::max(0, static_cast<int>(by - r) - 1), y1 = std::min(px.h - 1, static_cast<int>(by + r) + 1);
  const Rgb red{0.58f, 0.012f, 0.03f};
  for (int y = y0; y <= y1; ++y) {
    for (int x = x0; x <= x1; ++x) {
      const float dx = (x - bx) / r, dy = (y - by) / r;
      const float q = dx * dx + dy * dy;
      const float dist = r - std::sqrt(q) * r;
      if (dist < -0.5f) continue;
      const float alpha = clamp01(dist + 0.5f);
      const float nz = std::sqrt(std::fmax(0.0f, 1.0f - q));
      const float diff = std::fmax(0.0f, dx * L.lx + dy * L.ly + nz * L.lz);
      const float sh = std::fmax(0.0f, dx * L.hx + dy * L.hy + nz * L.hz);
      const float s8 = pow8(sh), s64 = s8 * s8 * s8 * s8 * s8 * s8 * s8 * s8;
      const float rim = (1.0f - nz) * (1.0f - nz);
      Rgb c = scale(red, 0.12f + 1.0f * diff);
      c = plus(c, scale(Rgb{0.45f, 0.02f, 0.04f}, 0.55f * rim));       // light through the skin
      c = plus(c, scale(Rgb{0.02f, 0.07f, 0.03f}, std::fmax(0.0f, dy) * 0.5f));  // the leaves below
      c = plus(c, scale(Rgb{1.0f, 0.95f, 0.95f}, 1.3f * s64 + 0.12f * s8));
      // The little dark star where the flower was.
      const float ex = dx - 0.28f, ey = dy - 0.40f;
      if (ex * ex + ey * ey < 0.012f) c = Rgb{0.06f, 0.02f, 0.02f};
      px.blend(x, y, c, alpha);
    }
  }
}

}  // namespace

void HollyPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  makeEnvelope(envelope_);
  sway_.reset();
  time_ = 0.0f;
}

void HollyPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  const float lean = sway_.update(dt, frame.gravity.x, frame.gravity.y);
  canvas.fillScreen(TFT_BLACK);
  if (canvas.getBuffer() == nullptr) return;
  Pixels px{static_cast<uint16_t*>(canvas.getBuffer()), canvas.width(), canvas.height()};
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.52f;
  const Light L = lightAt(time_);

  int i = 0;
  for (const Leaf& leaf : kLeaves) {
    // Each leaf trembles a little on its own and lags the sprig's swing.
    const float own = 0.025f * std::sin(time_ * (0.8f + 0.13f * i) + i * 1.7f) - sway_.speed() * 0.03f * (i & 1 ? 1.0f : 0.6f);
    drawLeaf(px, envelope_, leaf, cx, cy, leaf.angle + lean + own, L, i);
    ++i;
  }
  // The berries, back to front, swinging a touch behind the sprig.
  const float cl = std::cos(lean), sl = std::sin(lean);
  int j = 0;
  float twinkleX = -1.0f, twinkleY = 0.0f;
  const int twinkleBerry = static_cast<int>(time_ / 6.0f) % 5;
  const float twinklePhase = std::fmod(time_, 6.0f);
  for (const Berry& b : kBerries) {
    const float jx = 1.2f * std::sin(time_ * 1.1f + j * 2.1f) - sway_.speed() * 3.0f;
    const float jy = 0.8f * std::sin(time_ * 0.9f + j * 1.3f);
    const float bx = cx + b.x * cl - b.y * sl + jx, by = cy + b.x * sl + b.y * cl + jy;
    drawBerry(px, bx, by, b.r, L);
    if (j == twinkleBerry) {
      twinkleX = bx + (L.hx * 0.75f) * b.r;
      twinkleY = by + (L.hy * 0.75f) * b.r;
    }
    ++j;
  }
  // Now and then the light catches a berry: a soft four-pointed sparkle.
  if (twinkleX >= 0.0f && twinklePhase < 1.4f) {
    const float k = std::sin(twinklePhase / 1.4f * kPi);
    const int arm = static_cast<int>(4.0f + 9.0f * k);
    for (int a = -arm; a <= arm; ++a) {
      const float f = (1.0f - std::fabs(static_cast<float>(a)) / (arm + 1)) * k;
      const int sx = static_cast<int>(twinkleX), sy = static_cast<int>(twinkleY);
      const Rgb c{0.9f * f, 0.9f * f, 0.95f * f};
      if (sx + a >= 0 && sx + a < px.w && sy >= 0 && sy < px.h) px.add(sx + a, sy, c);
      if (a != 0 && sy + a >= 0 && sy + a < px.h && sx >= 0 && sx < px.w) px.add(sx, sy + a, c);
    }
  }
}

// ------------------------------------------------------------ candle ---

namespace {
fx::SwayConfig flameSway() {
  fx::SwayConfig c;
  c.follow = -1.0f;  // a flame stands up against gravity
  c.stiffness = 14.0f;
  c.damping = 3.0f;
  c.jolt = 3.5f;
  c.idle = 0.02f;
  c.maxAngle = 0.9f;
  return c;
}
}  // namespace

CandlePattern::CandlePattern() : sway_(flameSway()) {}

uint32_t CandlePattern::rand() {
  seed_ ^= seed_ << 13;
  seed_ ^= seed_ >> 17;
  seed_ ^= seed_ << 5;
  return seed_;
}

void CandlePattern::newDrip(int slot, bool grown) {
  Drip& d = drips_[slot];
  d.u = ((rand() % 1000) / 1000.0f - 0.5f) * 1.5f;
  d.width = 8.0f + (rand() % 6);
  d.target = 35.0f + (rand() % 90);
  d.length = grown ? d.target : 0.0f;
}

void CandlePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  sway_.reset();
  time_ = 0.0f;
  nextDrip_ = 10.0f;
  gust_ = 0.0f;
  nextGust_ = 6.0f;
  for (int i = 0; i < kDrips - 1; ++i) newDrip(i, true);
  drips_[kDrips - 1] = Drip{};
  const float rx = width * 0.135f, ry = rx * 0.24f;
  bodyX0_ = std::max(0, static_cast<int>(width * 0.5f - rx) - 1);
  bodyW_ = std::min(kCacheW, std::min(width - 1, static_cast<int>(width * 0.5f + rx) + 1) - bodyX0_ + 1);
  bodyY0_ = std::max(0, static_cast<int>(height * 0.56f - ry) - 1);
  bodyH_ = std::min(kCacheH, height - bodyY0_);
  paintBodyRows(0, bodyH_, width, height);
  nextRow_ = 0;
}

void CandlePattern::paintBodyRows(int from, int to, int width, int height) {
  const float W = width, H = height;
  const float cx = W * 0.5f;
  const float top = H * 0.56f;
  const float rx = W * 0.135f, ry = rx * 0.24f;
  // The wax: the side, lit from the flame above and glowing through near the
  // top, then the top with its pool of melted wax.
  const Rgb wax{0.93f, 0.86f, 0.72f};
  const Rgb warm{1.0f, 0.55f, 0.20f};
  for (int j = from; j < to; ++j) {
    const int y = bodyY0_ + j;
    for (int i = 0; i < bodyW_; ++i) {
      const int x = bodyX0_ + i;
      uint16_t& out = body_[j * kCacheW + i];
      out = 0;
      const float u = (x - cx) / rx;
      const float edge = rx - std::fabs(x - cx);
      if (edge < 0.0f) continue;
      const float alpha = clamp01(edge + 0.5f);
      const float nz = std::sqrt(std::fmax(0.0f, 1.0f - u * u));
      const float frontY = top + ry * nz;  // the front of the top's rim
      const float ey = (y - top) / ry;
      const bool onTop = u * u + ey * ey < 1.0f;
      if (!onTop && y < top) continue;
      Rgb c;
      if (onTop) {
        // Lit strongly from just above; a glossy pool in the middle that
        // reflects the flame below the wick.
        const float r2 = u * u + ey * ey;
        const float pool = smooth(0.62f, 0.5f, r2);
        c = scale(wax, (0.55f + 0.25f * (1.0f - r2)));
        c = mix(c, scale(Rgb{1.0f, 0.78f, 0.45f}, 0.95f), pool * 0.7f);
        c = plus(c, scale(Rgb{0.15f, 0.12f, 0.08f}, smooth(0.8f, 1.0f, r2)));  // the rim's lip
      } else {
        const float down = y - frontY;
        const float lit = std::exp(-down / (H * 0.12f));
        const float glow = std::exp(-down / (H * 0.055f));
        const float streak = 1.0f + 0.035f * std::sin(x * 0.9f + std::sin(y * 0.045f) * 2.0f);
        c = scale(wax, (0.05f + (0.5f * lit) * (0.35f + 0.65f * nz)) * streak);
        c = plus(c, scale(warm, 0.5f * glow * (0.55f + 0.45f * nz)));
        // The drips: raised ribs of wax running down from the rim.
        for (const Drip& d : drips_) {
          if (d.length <= 0.5f) continue;
          const float startY = top + ry * std::sqrt(std::fmax(0.0f, 1.0f - d.u * d.u)) - 3.0f;
          if (y < startY - d.width) continue;
          const float along = std::fmax(0.0f, y - startY);
          // Drips wander a little and thin as they run.
          const float dxp = cx + d.u * rx + 1.0f * std::sin(along * 0.06f + d.u * 9.0f) * std::fmin(1.0f, along / 20.0f);
          const float half = d.width * 0.5f * (1.0f - 0.3f * std::fmin(1.0f, along / (d.length + 1.0f)));
          const float s = (x - dxp) / half;
          const float endY = startY + d.length;
          float k = -1.0f;
          if (y >= startY && y <= endY && std::fabs(s) < 1.0f) {
            k = std::sqrt(1.0f - s * s);
          } else {
            const float bxp = (x - dxp) / (half * 1.25f), byp = (y - endY) / (half * 1.25f);
            const float q = bxp * bxp + byp * byp;
            if (q < 1.0f) k = std::sqrt(1.0f - q);
          }
          if (k < 0.0f) continue;
          const float dl = std::exp(-(y - startY) / (H * 0.12f));
          c = scale(wax, (0.08f + 0.5f * dl) * (0.6f + 0.5f * k));
          c = plus(c, scale(warm, 0.35f * std::exp(-(y - startY) / (H * 0.07f))));
          c = plus(c, scale(Rgb{1.0f, 0.9f, 0.75f}, 0.35f * pow8(std::fmax(0.0f, 1.0f - std::fabs(s + 0.35f))) * dl));
          if (k < 0.3f) c = scale(c, 0.75f);
        }
      }
      c = scale(c, alpha);
      static constexpr uint8_t kBayer[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
      const float d = kBayer[(y & 3) * 4 + (x & 3)] / 16.0f;
      const int r = std::min(31, static_cast<int>(clamp01(c.r) * 31.0f + d)),
                g = std::min(63, static_cast<int>(clamp01(c.g) * 63.0f + d)),
                b = std::min(31, static_cast<int>(clamp01(c.b) * 31.0f + d));
      out = static_cast<uint16_t>(r << 11 | g << 5 | b);
      if (out == 0) out = 1 << 5;  // keep it apart from "nothing here"
    }
  }

}

void CandlePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  const float lean = sway_.update(dt, frame.gravity.x, frame.gravity.y);

  // Now and then a draught: the flame dances and dips for a moment.
  if (time_ > nextGust_) {
    gust_ = 1.0f;
    nextGust_ = time_ + 7.0f + (rand() % 900) / 100.0f;
  }
  gust_ = std::fmax(0.0f, gust_ - dt / 1.6f);
  // Now and then a new drip runs down; drips slow as they cool.
  if (time_ > nextDrip_) {
    int slot = 0;
    for (int i = 1; i < kDrips; ++i) {
      if (drips_[i].length < drips_[slot].length) slot = i;
    }
    newDrip(slot, false);
    nextDrip_ = time_ + 18.0f + (rand() % 1200) / 100.0f;
  }
  for (Drip& d : drips_) {
    if (d.length < d.target) d.length = std::fmin(d.target, d.length + (d.target - d.length) * dt * 0.35f + dt * 1.5f);
  }

  canvas.fillScreen(TFT_BLACK);
  if (canvas.getBuffer() == nullptr) return;
  Pixels px{static_cast<uint16_t*>(canvas.getBuffer()), canvas.width(), canvas.height()};
  const float W = canvas.width(), H = canvas.height();
  const float cx = W * 0.5f;
  const float top = H * 0.56f;  // the candle's top edge
  const float rx = W * 0.135f, ry = rx * 0.24f;
  const float wickX = cx + 2.0f, wickY = top - 11.0f;

  const float flick = 0.5f * std::sin(time_ * 7.3f) + 0.3f * std::sin(time_ * 13.1f + 1.0f) + 0.2f * std::sin(time_ * 23.7f + 2.0f);
  const float bright = 0.9f + 0.07f * flick - 0.15f * gust_;
  const float flameH = H * 0.2f * (1.0f + 0.05f * flick - 0.12f * gust_);
  const float flameW = W * 0.03f * (1.0f - 0.03f * flick);

  // The glow round the flame, in 2 x 2 squares.
  {
    const float gx = wickX + std::sin(lean) * flameH * 0.4f, gy = wickY - flameH * 0.45f;
    const float gr = W * 0.33f;
    const int x0 = std::max(0, static_cast<int>(gx - gr)) & ~1, x1 = std::min(px.w - 2, static_cast<int>(gx + gr));
    const int y0 = std::max(0, static_cast<int>(gy - gr)) & ~1, y1 = std::min(px.h - 2, static_cast<int>(gy + gr));
    for (int y = y0; y <= y1; y += 2) {
      for (int x = x0; x <= x1; x += 2) {
        const float d2 = ((x - gx) * (x - gx) + (y - gy) * (y - gy)) / (gr * gr);
        if (d2 >= 1.0f) continue;
        const float k = (1.0f - d2) * (1.0f - d2) * bright;
        const Rgb c{0.30f * k, 0.13f * k, 0.03f * k};
        px.set(x, y, c), px.set(x + 1, y, c), px.set(x, y + 1, c), px.set(x + 1, y + 1, c);
      }
    }
  }

  // The wax, from the kept painting: a few rows repainted each frame, the
  // rest copied with the flame's flicker.
  if (bodyH_ > 0) {
    const int step = (bodyH_ + 5) / 6;
    const int from = nextRow_, to = std::min(bodyH_, nextRow_ + step);
    paintBodyRows(from, to, px.w, px.h);
    nextRow_ = to >= bodyH_ ? 0 : to;
    const int k = static_cast<int>(clamp01(bright) * 256.0f);
    for (int j = 0; j < bodyH_; ++j) {
      const int y = bodyY0_ + j;
      if (y < 0 || y >= px.h) continue;
      const uint16_t* row = &body_[j * kCacheW];
      uint16_t* out = &px.buf[y * px.w + bodyX0_];
      for (int i = 0; i < bodyW_; ++i) {
        const uint16_t v = row[i];
        if (v == 0) continue;
        const int r = ((v >> 11) * k) >> 8, g = (((v >> 5) & 63) * k) >> 8, b = ((v & 31) * k) >> 8;
        out[i] = Pixels::swap16(static_cast<uint16_t>(r << 11 | g << 5 | b));
      }
    }
    // The flame's reflection in the pool moves with the lean, so it is
    // added here rather than kept.
    const float rcx = wickX + std::sin(lean) * 6.0f, rcy = top + ry * 0.35f, rsy = ry * 0.45f;
    for (int y = static_cast<int>(rcy - 3.0f * rsy); y <= static_cast<int>(rcy + 3.0f * rsy); ++y) {
      for (int x = static_cast<int>(rcx - 15.0f); x <= static_cast<int>(rcx + 15.0f); ++x) {
        if (x < 0 || y < 0 || x >= px.w || y >= px.h) continue;
        const float u = (x - cx) / rx, ey = (y - top) / ry, r2 = u * u + ey * ey;
        if (r2 >= 0.62f) continue;
        const float pool = smooth(0.62f, 0.5f, r2);
        const float rfx = (x - rcx) / 5.0f, rfy = (y - rcy) / rsy;
        const float refl = std::exp(-(rfx * rfx + rfy * rfy));
        if (refl > 0.01f) px.add(x, y, scale(Rgb{1.0f, 0.85f, 0.5f}, refl * pool * 0.8f * bright));
      }
    }
  }

  // The wick, with a glowing tip.
  for (int i = 0; i <= 12; ++i) {
    const float t = i / 12.0f;
    const int x = static_cast<int>(wickX - 2.0f + 3.0f * t * t + std::sin(lean) * 3.0f * t);
    const int y = static_cast<int>(top - 1.0f - 11.0f * t);
    const Rgb c = t > 0.8f ? Rgb{0.9f, 0.35f, 0.08f} : Rgb{0.07f, 0.05f, 0.04f};
    for (int w = -1; w <= 1; ++w) {
      if (x + w >= 0 && x + w < px.w && y >= 0 && y < px.h) px.set(x + w, y, c);
    }
  }

  // The flame, added as light: blue at the base, a white-yellow heart, an
  // orange edge, a deep orange tip; it bends with the lean and wavers.
  const float sinL = std::sin(lean), cosL = std::cos(lean);
  const float h = flameH * cosL;
  const int fy0 = std::max(0, static_cast<int>(wickY - h * 1.1f) - 2), fy1 = std::min(px.h - 1, static_cast<int>(wickY + 6.0f));
  for (int y = fy0; y <= fy1; ++y) {
    const float tt = (wickY - y) / h;
    if (tt < -0.08f || tt > 1.05f) continue;
    const float tp = std::fmax(0.0f, tt);
    const float bend = sinL * flameH * std::pow(tp, 1.4f) + 2.2f * std::sin(time_ * 9.0f - tp * 5.0f) * tp +
                       gust_ * 7.0f * std::sin(time_ * 17.0f - tp * 7.0f) * tp;
    const float mid = wickX + bend;
    const float wt = std::fmax(0.8f, flameW * 1.9f * std::sqrt(tp + 0.07f) * std::pow(std::fmax(0.0f, 1.0f - tp), 1.2f));
    const int x0 = std::max(0, static_cast<int>(mid - wt * 1.3f) - 1), x1 = std::min(px.w - 1, static_cast<int>(mid + wt * 1.3f) + 1);
    for (int x = x0; x <= x1; ++x) {
      const float r = std::fabs(x - mid) / wt;
      float a = clamp01((1.12f - r) / 0.45f);
      if (a <= 0.0f) continue;
      if (tt < 0.0f) a *= clamp01(1.0f + tt / 0.08f);
      a *= bright;
      const float m = clamp01(r * 0.8f + std::fmax(0.0f, tp - 0.55f) * 1.2f);
      Rgb c = mix(Rgb{1.0f, 0.93f, 0.72f}, Rgb{1.0f, 0.66f, 0.2f}, smooth(0.0f, 0.55f, m));
      c = mix(c, Rgb{0.85f, 0.28f, 0.05f}, smooth(0.5f, 1.0f, m));
      if (tp < 0.35f && r < 0.4f) c = scale(c, 0.72f + 0.28f * (tp / 0.35f));  // the darker heart round the wick
      const float blue = (1.0f - smooth(0.0f, 0.2f, tp)) * smooth(0.25f, 0.9f, r);
      c = mix(c, Rgb{0.15f, 0.22f, 0.85f}, blue * 0.8f);
      px.add(x, y, scale(c, a));
    }
  }
}
