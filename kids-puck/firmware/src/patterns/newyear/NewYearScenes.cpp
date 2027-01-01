#include "patterns/newyear/NewYearScenes.h"

#include <cmath>
#include <cstring>

#include "patterns/newyear/NewYearArt.h"

// See the header. Three PSRAM sheets, each made the first time it's needed
// and kept: the cork parts (about 0.5 MB), one still picture (0.4 MB, the
// one showing) and one animation's 16 frames (1.7 MB, the one showing).
// Changing still or animation reopens its sheet (a short pause, at a change
// of scene).

namespace nyscene {

namespace {

constexpr int kSize = 466;
// Update 45: the pictures are 466 across, but on a real puck the canvas is
// the panel's 480 x 480 (the simulator's is 466). Everything is drawn in
// the picture's own 466 square, set in the middle of the canvas: `gW` is
// the canvas's row length and `at()` the square's top left corner in it.
// Before this the rows were read as 466 long on a 480 canvas, so every
// picture came out slanted and squashed on the puck.
int gW = kSize;
inline uint16_t* at(M5Canvas& c) {
  gW = c.width();
  const int ox = (c.width() - kSize) / 2, oy = (c.height() - kSize) / 2;
  auto* b = static_cast<uint16_t*>(c.getBuffer());
  return b + (oy > 0 ? oy : 0) * gW + (ox > 0 ? ox : 0);
}
constexpr int kF = nyart::kFrameSize;
// The parts sheet, stacked: bottle, cork, foam, spray.
constexpr int kPartsW = 280;
constexpr int kCorkTop = nyart::kBottleH;
constexpr int kFoamTop = kCorkTop + nyart::kCorkH;
constexpr int kSprayTop = kFoamTop + nyart::kFoamH;
constexpr int kPartsH = kSprayTop + nyart::kSprayH;
static_assert(nyart::kBottleW <= kPartsW && nyart::kFoamW <= kPartsW && nyart::kSprayW <= kPartsW, "parts sheet");

M5Canvas& parts() {
  static M5Canvas c;
  return c;
}
M5Canvas& still() {
  static M5Canvas c;
  return c;
}
M5Canvas& frames() {
  static M5Canvas c;
  return c;
}
int stillShown = -1;
float stillGain = 1.0f;
int gridShown = -1;
bool partsFailed = false;

// Glints: the brightest spot in each of a 6 x 6 grid over the still.
constexpr int kGlints = 36;
int glintX[kGlints], glintY[kGlints], glints = 0;

// The canvas keeps RGB565 with its bytes swapped.
inline uint16_t swap16(uint16_t v) { return static_cast<uint16_t>((v >> 8) | (v << 8)); }
inline int lum(uint16_t v) { return ((v >> 11) << 3) + (((v >> 5) & 63) << 2) + ((v & 31) << 3); }

inline void addLight(uint16_t* px, int r, int g, int b) {
  const uint16_t c = swap16(*px);
  int cr = ((c >> 11) << 3) + r, cg = (((c >> 5) & 63) << 2) + g, cb = ((c & 31) << 3) + b;
  cr = cr > 255 ? 255 : cr;
  cg = cg > 255 ? 255 : cg;
  cb = cb > 255 ? 255 : cb;
  *px = swap16(static_cast<uint16_t>(((cr >> 3) << 11) | ((cg >> 2) << 5) | (cb >> 3)));
}

// Adds a swapped pixel to another, scaled by `k` (0 to 256).
inline void addPixel(uint16_t* px, uint16_t src, int k) {
  if (src == 0) return;
  const uint16_t s = swap16(src);
  addLight(px, (((s >> 11) << 3) * k) >> 8, ((((s >> 5) & 63) << 2) * k) >> 8, (((s & 31) << 3) * k) >> 8);
}

inline uint16_t scaled(uint16_t src, int k) {  // k 0 to 512, 256 the same
  if (src == 0) return 0;
  const uint16_t s = swap16(src);
  int r = (((s >> 11) << 3) * k) >> 8, g = ((((s >> 5) & 63) << 2) * k) >> 8, b = (((s & 31) << 3) * k) >> 8;
  r = r > 255 ? 255 : r;
  g = g > 255 ? 255 : g;
  b = b > 255 ? 255 : b;
  return swap16(static_cast<uint16_t>(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)));
}

// Near-black to pure black: keys the parts and lets the round edge vanish.
void blacken(M5Canvas& c, int w, int h) {
  auto* px = static_cast<uint16_t*>(c.getBuffer());
  for (int i = 0; i < w * h; ++i) {
    if (lum(swap16(px[i])) < 54) px[i] = 0;
  }
}

bool sheet(M5Canvas& c, int w, int h) {
  if (c.getBuffer() != nullptr) return true;
  c.setPsram(true);
  c.setColorDepth(16);
  return c.createSprite(w, h) != nullptr;
}

uint32_t hash(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352du;
  x ^= x >> 15;
  x *= 0x846ca68bu;
  x ^= x >> 16;
  return x;
}
float rnd(uint32_t x) { return (hash(x) & 0xffffff) / 16777216.0f; }

// Copies a part's pixels that aren't black, turned by `a` radians about the
// point (px0, its middle row), that point landing on (x, y). Small parts
// only (the cork, turned about its shaft's middle).
void drawTurned(uint16_t* dst, const uint16_t* src, int sw, int sh, int top, float px0, float x, float y, float a) {
  const float ca = std::cos(a), sa = std::sin(a);
  const float reach = std::sqrt(static_cast<float>(sw * sw + sh * sh)) + 1.0f;
  const int x0 = static_cast<int>(x - reach), x1 = static_cast<int>(x + reach);
  const int y0 = static_cast<int>(y - reach), y1 = static_cast<int>(y + reach);
  for (int py = y0 < 0 ? 0 : y0; py <= y1 && py < kSize; ++py) {
    for (int px = x0 < 0 ? 0 : x0; px <= x1 && px < kSize; ++px) {
      const float dx = px - x, dy = py - y;
      const int u = static_cast<int>(ca * dx + sa * dy + px0);
      const int v = static_cast<int>(-sa * dx + ca * dy + sh * 0.5f);
      if (u < 0 || v < 0 || u >= sw || v >= sh) continue;
      const uint16_t s = src[(top + v) * kPartsW + u];
      if (s != 0) dst[py * gW + px] = s;
    }
  }
}

// Adds a part's light, scaled by `g` about its anchor (ax, ay), the anchor
// landing on (x, y), at brightness k (0 to 256).
void addScaled(uint16_t* dst, const uint16_t* src, int sw, int sh, int top, float ax, float ay, float x, float y,
               float g, int k) {
  if (g < 0.02f || k <= 0) return;
  const int x0 = static_cast<int>(x - ax * g), y0 = static_cast<int>(y - ay * g);
  const int x1 = static_cast<int>(x + (sw - ax) * g), y1 = static_cast<int>(y + (sh - ay) * g);
  const float inv = 1.0f / g;
  for (int py = y0 < 0 ? 0 : y0; py < y1 && py < kSize; ++py) {
    const int v = static_cast<int>(ay + (py - y) * inv);
    if (v < 0 || v >= sh) continue;
    const uint16_t* row = src + (top + v) * kPartsW;
    uint16_t* out = dst + py * gW;
    for (int px = x0 < 0 ? 0 : x0; px < x1 && px < kSize; ++px) {
      const int u = static_cast<int>(ax + (px - x) * inv);
      if (u < 0 || u >= sw) continue;
      addPixel(out + px, row[u], k);
    }
  }
}

void glint(uint16_t* buf, float cx, float cy, float size, float amount) {
  if (amount <= 0.02f) return;
  const int reach = static_cast<int>(size * 3.0f) + 1;
  const int x0 = static_cast<int>(cx), y0 = static_cast<int>(cy);
  for (int dy = -reach; dy <= reach; ++dy) {
    const int y = y0 + dy;
    if (y < 0 || y >= kSize) continue;
    for (int dx = -reach; dx <= reach; ++dx) {
      const int x = x0 + dx;
      if (x < 0 || x >= kSize) continue;
      const float fx = x - cx, fy = y - cy;
      float l = std::exp(-(fx * fx + fy * fy) / (size * size * 0.5f));
      const float ax = std::fabs(fx), ay = std::fabs(fy);
      if (ay < 1.0f) l += 0.8f * (1.0f - ax / reach);
      if (ax < 1.0f) l += 0.8f * (1.0f - ay / reach);
      l *= amount;
      if (l < 0.03f) continue;
      addLight(buf + y * gW + x, static_cast<int>(255 * l), static_cast<int>(235 * l), static_cast<int>(190 * l));
    }
  }
}

}  // namespace

bool load() {
  if (partsFailed) return false;
  M5Canvas& c = parts();
  if (c.getBuffer() != nullptr) return true;
  if (!sheet(c, kPartsW, kPartsH)) {
    partsFailed = true;
    return false;
  }
  c.fillSprite(TFT_BLACK);
  c.drawJpg(nyart::kBottle, sizeof(nyart::kBottle), 0, 0);
  c.drawJpg(nyart::kCork, sizeof(nyart::kCork), 0, kCorkTop);
  c.drawJpg(nyart::kFoam, sizeof(nyart::kFoam), 0, kFoamTop);
  c.drawJpg(nyart::kSpray, sizeof(nyart::kSpray), 0, kSprayTop);
  blacken(c, kPartsW, kPartsH);
  return true;
}

void drawBottle(M5Canvas& c, float t, float shake, float lift) {
  if (!load()) return;
  auto* dst = at(c);
  const auto* src = static_cast<const uint16_t*>(parts().getBuffer());
  const float jx = 2.5f * shake * shake * std::sin(t * 61.0f), jy = 2.0f * shake * shake * std::cos(t * 47.0f);
  const int bx = static_cast<int>(nyart::kBottleX + jx), by = static_cast<int>(nyart::kBottleY + jy);
  // The cork first, its shaft down in the neck, easing up as midnight
  // comes; the bottle goes over it, so only its top shows (the owner).
  const float ux = std::sin(nyart::kTilt), uy = -std::cos(nyart::kTilt);
  const float seat = nyart::kCorkH * (0.24f + 0.22f * lift);
  const float wob = 0.06f * shake * std::sin(t * 37.0f);
  drawTurned(dst, src, nyart::kCorkW, nyart::kCorkH, kCorkTop, nyart::kCorkAxisX, nyart::kMouthX + jx + ux * seat,
             nyart::kMouthY + jy + uy * seat, nyart::kTilt + wob);
  for (int y = 0; y < nyart::kBottleH; ++y) {
    const int py = by + y;
    if (py < 0 || py >= kSize) continue;
    const uint16_t* row = src + y * kPartsW;
    uint16_t* out = dst + py * gW;
    for (int x = 0; x < nyart::kBottleW; ++x) {
      const int px = bx + x;
      if (px >= 0 && px < kSize && row[x] != 0) out[px] = row[x];
    }
  }
}

void drawPop(M5Canvas& c, float t, float pulse, float leave) {
  if (!load()) return;
  auto* dst = at(c);
  const auto* src = static_cast<const uint16_t*>(parts().getBuffer());
  const float ux = std::sin(nyart::kTilt), uy = -std::cos(nyart::kTilt);
  // After `leave` the bottle sinks down and away.
  const float sink = t > leave ? (t - leave) * (t - leave) * 260.0f : 0.0f;
  const float mx = nyart::kMouthX, my = nyart::kMouthY + sink;
  // The spray: droplets flying out along the bottle and falling, fading.
  if (t < 3.2f) {
    const float g = 0.35f + 0.9f * (1.0f - std::exp(-t * 2.2f));
    const float fly = 150.0f * (1.0f - std::exp(-t * 1.8f));
    const float fall = 40.0f * t * t;
    const int k = static_cast<int>(256.0f * (t < 2.2f ? 1.0f : 1.0f - (t - 2.2f)));
    addScaled(dst, src, nyart::kSprayW, nyart::kSprayH, kSprayTop, nyart::kSprayW * 0.5f, nyart::kSprayH * 0.5f,
              mx + ux * (60.0f + fly), my + uy * (60.0f + fly) + fall, g, k);
  }
  // The cork flies off up and to the right, spinning, under gravity (drawn
  // before the bottle, so it comes out from behind the lip).
  if (t < 1.6f) {
    const float v = 420.0f;
    const float x = nyart::kMouthX + ux * v * t + 60.0f * t;
    const float y = nyart::kMouthY + uy * v * t + 300.0f * t * t;
    drawTurned(dst, src, nyart::kCorkW, nyart::kCorkH, kCorkTop, nyart::kCorkAxisX, x, y, nyart::kTilt + t * 14.0f);
  }
  // The bottle, kicked back a little by the pop.
  if (sink < 400.0f) {
    const float kick = t < 0.3f ? 6.0f * std::sin(t / 0.3f * 3.14159f) : 0.0f;
    const int bx = static_cast<int>(nyart::kBottleX - ux * kick), by = static_cast<int>(nyart::kBottleY - uy * kick + sink);
    for (int y = 0; y < nyart::kBottleH; ++y) {
      const int py = by + y;
      if (py < 0 || py >= kSize) continue;
      const uint16_t* row = src + y * kPartsW;
      uint16_t* out = dst + py * gW;
      for (int x = 0; x < nyart::kBottleW; ++x) {
        const int px = bx + x;
        if (px >= 0 && px < kSize && row[x] != 0) out[px] = row[x];
      }
    }
  }
  // The foam bursts from the mouth, grows, then dies down.
  {
    const float g = t < 0.35f ? t / 0.35f : 1.0f + 0.06f * pulse;
    const int k = static_cast<int>(256.0f * (t < 2.0f ? 1.0f : std::fmax(0.0f, 1.0f - (t - 2.0f) * 0.6f)));
    addScaled(dst, src, nyart::kFoamW, nyart::kFoamH, kFoamTop, nyart::kFoamTipX, nyart::kFoamTipY, mx, my, g, k);
  }
  // The flash at the mouth.
  if (t < 0.25f) glint(dst, mx, my, 9.0f, 1.0f - t * 4.0f);
}

bool drawGrid(M5Canvas& c, Grid g, float t, float pulse) {
  if (nyart::kGridSize[g][0] == 0) return false;  // left out of the Kids Puck (the toast)
  M5Canvas& f = frames();
  if (!sheet(f, kF, kF * nyart::kFrames)) return false;
  if (gridShown != g) {
    f.fillSprite(TFT_BLACK);
    for (int i = 0; i < nyart::kFrames; ++i) f.drawJpg(nyart::kGrid[g][i], nyart::kGridSize[g][i], 0, i * kF);
    blacken(f, kF, kF * nyart::kFrames);
    gridShown = g;
  }
  // About 9 frames a second, a little quicker on the beat.
  const int frame = static_cast<int>(t * (9.0f + 3.0f * pulse)) % nyart::kFrames;
  const int k = static_cast<int>(256.0f * (1.0f + 0.28f * pulse));
  const auto* src = static_cast<const uint16_t*>(f.getBuffer()) + frame * kF * kF;
  auto* dst = at(c);
  for (int y = 0; y < kF; ++y) {
    uint16_t* a = dst + (2 * y) * gW;
    uint16_t* b = a + gW;
    const uint16_t* row = src + y * kF;
    for (int x = 0; x < kF; ++x) {
      const uint16_t v = scaled(row[x], k);
      a[2 * x] = a[2 * x + 1] = b[2 * x] = b[2 * x + 1] = v;
    }
  }
  return true;
}

bool drawStill(M5Canvas& c, Still s, float t, float pulse, float gain) {
  if (nyart::kStillSize[s] == 0) return false;  // left out of the Kids Puck (the toast)
  M5Canvas& p = still();
  if (!sheet(p, kSize, kSize)) return false;
  if (stillShown != s || stillGain != gain) {
    p.fillSprite(TFT_BLACK);
    p.drawJpg(nyart::kStill[s], nyart::kStillSize[s], 0, 0);
    auto* px = static_cast<uint16_t*>(p.getBuffer());
    blacken(p, kSize, kSize);
    if (gain < 0.999f) {
      const int k = static_cast<int>(gain * 256.0f);
      for (int i = 0; i < kSize * kSize; ++i) px[i] = scaled(px[i], k);
    }
    // The brightest spot in each cell of a 6 x 6 grid: where glints go.
    glints = 0;
    const int cell = kSize / 6;
    for (int gy = 0; gy < 6; ++gy) {
      for (int gx = 0; gx < 6; ++gx) {
        int best = 0, bx = 0, by = 0;
        for (int y = gy * cell; y < (gy + 1) * cell; y += 3) {
          for (int x = gx * cell; x < (gx + 1) * cell; x += 3) {
            const int l = lum(swap16(px[y * kSize + x]));
            if (l > best) best = l, bx = x, by = y;
          }
        }
        if (best > 560 && glints < kGlints) glintX[glints] = bx, glintY[glints] = by, ++glints;
      }
    }
    stillShown = s;
    stillGain = gain;
  }
  auto* dst = at(c);
  {
    const auto* src = static_cast<const uint16_t*>(p.getBuffer());
    for (int y = 0; y < kSize; ++y) std::memcpy(dst + y * gW, src + y * kSize, sizeof(uint16_t) * kSize);
  }
  // Glints twinkle in turn, a few at a time, and flash on the beat.
  for (int i = 0; i < glints; ++i) {
    const float phase = std::fmod(t * 0.7f + rnd(i * 13 + s), 1.0f);
    const float tw = phase < 0.18f ? std::sin(phase / 0.18f * 3.14159f) : 0.0f;
    const float amount = gain * (0.9f * tw + (rnd(i * 7 + s) > 0.6f ? 0.6f * pulse : 0.0f));
    glint(dst, glintX[i], glintY[i], 2.2f, amount);
  }
  return true;
}

void sparkles(M5Canvas& c, float t, float pulse, float amount) {
  auto* dst = at(c);
  const int n = static_cast<int>(18 * amount);
  for (int i = 0; i < n; ++i) {
    const float speed = 0.10f + 0.10f * rnd(i * 3);
    const float u = std::fmod(t * speed + rnd(i * 3 + 1), 1.0f);
    const float x = 50.0f + 366.0f * rnd(i * 3 + 2) + 8.0f * std::sin(t * 1.7f + i);
    const float y = 420.0f - 380.0f * u;
    const float life = std::sin(u * 3.14159f);
    glint(dst, x, y, 1.4f + 1.2f * pulse, amount * life * (0.5f + 0.5f * pulse));
  }
}

}  // namespace nyscene
