#include "patterns/fire/FirePattern.h"

#include <algorithm>
#include <cmath>

#include "app/Sound.h"
#include "platform/Platform.h"

namespace {

constexpr float kPi = 3.14159265f;

struct Col {
  float r = 0.0f, g = 0.0f, b = 0.0f;
};
inline float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }
inline float sqr(float v) { return v * v; }
inline float smooth(float e0, float e1, float x) {
  const float t = clamp01((x - e0) / (e1 - e0));
  return t * t * (3.0f - 2.0f * t);
}
inline Col scale(Col a, float k) { return {a.r * k, a.g * k, a.b * k}; }
inline Col plus(Col a, Col b) { return {a.r + b.r, a.g + b.g, a.b + b.b}; }
inline Col mix(Col a, Col b, float t) { return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t}; }

inline float hash(int n) {  // 0 to 1, steady for a given n
  uint32_t h = static_cast<uint32_t>(n) * 2654435761u;
  h ^= h >> 15;
  h *= 2246822519u;
  h ^= h >> 13;
  return (h & 0xffff) / 65535.0f;
}

// Signed distance to a rounded rectangle centred at (cx, cy), half sizes hw x
// hh, corner radius r: negative inside, in pixels.
inline float sdRoundRect(float x, float y, float cx, float cy, float hw, float hh, float r) {
  const float qx = std::fabs(x - cx) - (hw - r), qy = std::fabs(y - cy) - (hh - r);
  const float ox = std::fmax(qx, 0.0f), oy = std::fmax(qy, 0.0f);
  return std::sqrt(ox * ox + oy * oy) + std::fmin(std::fmax(qx, qy), 0.0f) - r;
}

constexpr uint8_t kBayer[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};

inline uint16_t pack(int x, int y, Col c) {
  const float d = kBayer[(y & 3) * 4 + (x & 3)] / 16.0f;
  const int r = std::min(31, static_cast<int>(clamp01(c.r) * 31.0f + d));
  const int g = std::min(63, static_cast<int>(clamp01(c.g) * 63.0f + d));
  const int b = std::min(31, static_cast<int>(clamp01(c.b) * 31.0f + d));
  const uint16_t v = static_cast<uint16_t>(r << 11 | g << 5 | b);
  return static_cast<uint16_t>((v << 8) | (v >> 8));
}

// The lighter's lid opens this far round its hinge, clockwise.
constexpr float kLidOpen = 1.745f;  // 100 degrees

}  // namespace

// Straight into the canvas buffer: set, and add light to what is there.
struct FirePattern::Px {
  uint16_t* buf;
  int w, h;
  Col get(int x, int y) const {
    const uint16_t s = buf[y * w + x];
    const uint16_t v = static_cast<uint16_t>((s << 8) | (s >> 8));
    return {(v >> 11) / 31.0f, ((v >> 5) & 63) / 63.0f, (v & 31) / 31.0f};
  }
  void set(int x, int y, Col c) const { buf[y * w + x] = pack(x, y, c); }
  void add(int x, int y, Col c) const {
    if (x < 0 || y < 0 || x >= w || y >= h) return;
    set(x, y, plus(get(x, y), c));
  }
  void addSquare(int x, int y, Col c) const {  // 2 x 2
    add(x, y, c), add(x + 1, y, c), add(x, y + 1, c), add(x + 1, y + 1, c);
  }
};

float FirePattern::rnd() {
  seed_ ^= seed_ << 13;
  seed_ ^= seed_ >> 17;
  seed_ ^= seed_ << 5;
  return (seed_ & 0xffffff) / 16777215.0f;
}

void FirePattern::begin(int width, int height) {
  W_ = static_cast<float>(width), H_ = static_cast<float>(height);
  R_ = std::fmin(W_, H_) * 0.5f, cx_ = W_ * 0.5f, cy_ = H_ * 0.5f;
  const float R = R_;
  if (kind_ == Kind::Candle) {
    top_ = cy_ - 0.04f * R;
    baseX_ = cx_, baseY_ = top_ - 0.07f * R;
    flameH_ = 0.34f * R, flameW_ = 0.07f * R;
    boxX_ = static_cast<int>(cx_ - 0.55f * R), boxY_ = static_cast<int>(top_ - 0.11f * R);
    boxW_ = static_cast<int>(1.1f * R), boxH_ = static_cast<int>(cy_ + 0.88f * R) - boxY_;
  } else {
    top_ = cy_ - 0.27f * R;
    baseX_ = cx_ - 0.04f * R, baseY_ = cy_ - 0.215f * R;
    flameH_ = 0.44f * R, flameW_ = 0.085f * R;
    boxX_ = static_cast<int>(cx_ - 0.32f * R), boxY_ = static_cast<int>(cy_ - 0.6f * R);
    boxW_ = static_cast<int>(1.06f * R), boxH_ = static_cast<int>(cy_ + 0.83f * R) - boxY_;
  }
  boxW_ = std::min(boxW_, kBoxW), boxH_ = std::min(boxH_, kBoxH);
  if (painted_.load() == 0) {
    painted_.store(1);
    platform::runInBackground(paintJob, this);
  }
  bodyFade_ = painted_.load() == 2 ? 1.0f : 0.0f;
  for (int lv = 0; lv < kGlowLevels; ++lv) {
    const float f = lv / static_cast<float>(kGlowLevels - 1) * 1.25f;
    for (int i = 0; i < 16; ++i) glowLut_[lv][i] = pack(i & 3, i >> 2, Col{0.3f * f, 0.13f * f, 0.03f * f});
  }

  tilt_.reset(0.0f);
  beat_.reset();
  state_ = State::Lit;
  stateT_ = 1.0f, time_ = 0.0f;
  flame_ = 1.0f, ember_ = 0.0f, flare_ = 0.0f, gust_ = 0.0f, nextGust_ = 6.0f;
  wheel_ = 0.0f, sparked_ = true;
  for (Puff& p : puffs_) p.live = false;
  for (Spark& s : sparks_) s.live = false;
  wasDown_ = true;
}

// ------------------------------------------------------------ bodies ---

void FirePattern::paintJob(void* self) {
  auto* me = static_cast<FirePattern*>(self);
  me->paintBodies();
  me->painted_.store(2);
}

// The warm glow on the dark, in 4 x 4 blocks from the table: the same look
// as drawGlow's, a small share of the work.
void FirePattern::drawBigGlow(Px& px, float gx, float gy, float radius, float k) const {
  if (k <= 0.005f) return;
  const int x0 = std::max(0, static_cast<int>(gx - radius)) & ~3, x1 = std::min(px.w - 4, static_cast<int>(gx + radius));
  const int y0 = std::max(0, static_cast<int>(gy - radius)) & ~3, y1 = std::min(px.h - 4, static_cast<int>(gy + radius));
  const float inv = 1.0f / (radius * radius), scale = (kGlowLevels - 1) / 1.25f * k;
  for (int y = y0; y <= y1; y += 4) {
    const float dy2 = (y + 2 - gy) * (y + 2 - gy);
    for (int x = x0; x <= x1; x += 4) {
      const float d2 = ((x + 2 - gx) * (x + 2 - gx) + dy2) * inv;
      if (d2 >= 1.0f) continue;
      const int lv = std::min(kGlowLevels - 1, static_cast<int>((1.0f - d2) * (1.0f - d2) * scale + 0.5f));
      if (lv <= 0) continue;
      const uint16_t* lut = glowLut_[lv];
      for (int r = 0; r < 4; ++r) {
        uint16_t* row = &px.buf[(y + r) * px.w + x];
        row[0] = lut[r * 4], row[1] = lut[r * 4 + 1], row[2] = lut[r * 4 + 2], row[3] = lut[r * 4 + 3];
      }
    }
  }
}

void FirePattern::paintBodies() {
  for (int j = 0; j < boxH_; ++j) {
    for (int i = 0; i < boxW_; ++i) {
      const int x = boxX_ + i, y = boxY_ + j;
      uint16_t* lit = &bodyLit_[j * kBoxW + i];
      uint16_t* dark = &bodyDark_[j * kBoxW + i];
      *lit = *dark = 0;
      if (x < 0 || y < 0 || x >= static_cast<int>(W_) || y >= static_cast<int>(H_)) continue;
      for (int pass = 0; pass < 2; ++pass) {
        float r = 0, g = 0, b = 0, a = 0;
        if (kind_ == Kind::Candle) {
          paintCandle(x, y, pass == 0, &r, &g, &b, &a);
        } else {
          paintLighter(x, y, pass == 0, &r, &g, &b, &a);
        }
        if (a < 0.02f) continue;
        uint16_t v = pack(x, y, Col{r * a, g * a, b * a});
        if (v == 0) v = 0x2000;  // a whisper of green, kept apart from "nothing here"
        (pass == 0 ? *lit : *dark) = v;
      }
      if (*lit == 0) *lit = *dark;
      if (*dark == 0 && *lit != 0) *dark = 0x2000;
    }
  }
}

void FirePattern::paintCandle(int xi, int yi, bool lit, float* r, float* g, float* b, float* a) const {
  const float R = R_, cx = cx_;
  const float x = xi + 0.5f, y = yi + 0.5f;
  const float top = top_, rx = 0.27f * R, ry = 0.075f * R, bottom = cy_ + 0.62f * R;
  const Col wax{0.97f, 0.89f, 0.75f};
  const Col warm{1.0f, 0.52f, 0.17f};
  Col c;
  float cover = 0.0f;

  // The brass dish under it, drawn first so the candle can cover it.
  {
    const float dr = 0.53f * R, dry = 0.125f * R, yd = bottom + 0.035f * R, thick = 0.05f * R;
    const Col gold{0.95f, 0.68f, 0.28f};
    const float qx = (x - cx) / dr;
    const float qTop = qx * qx + sqr((y - yd) / dry);
    const float qLow = qx * qx + sqr((y - yd - thick) / dry);
    if (qTop < 1.0f) {
      const float rr = std::sqrt(qTop);
      const float edge = (1.0f - rr) * dry;
      float k;
      if (rr > 0.84f) {  // the rim, catching the light
        k = lit ? 0.75f + 0.25f * std::sin((rr - 0.84f) / 0.16f * kPi) : 0.24f;
      } else {  // the shallow bowl
        k = lit ? 0.32f + 0.28f * (1.0f - rr) : 0.1f + 0.06f * (1.0f - rr);
      }
      c = scale(gold, k);
      if (lit) c = plus(c, scale(warm, 0.25f * std::exp(-std::fabs(x - cx) / (0.3f * R)) * (y < yd ? 1.0f : 0.5f)));
      cover = clamp01(edge + 0.5f);
    } else if (qLow < 1.0f && y > yd) {  // its front edge
      const float v = clamp01((y - yd - dry * std::sqrt(std::fmax(0.0f, 1.0f - qx * qx))) / thick);
      float k = (lit ? 0.62f : 0.18f) * (1.0f - 0.55f * v);
      // A bright streak where it bends toward us on the left.
      k += (lit ? 0.45f : 0.12f) * std::exp(-sqr((qx + 0.35f) / 0.09f)) * (1.0f - v);
      c = scale(gold, k);
      cover = clamp01((1.0f - std::sqrt(qLow)) * dry + 0.5f);
    }
  }

  // The candle.
  const float edgeX = rx - std::fabs(x - cx);
  if (edgeX > -0.5f) {
    const float u = clamp01(std::fabs(x - cx) / rx);
    const float nz = std::sqrt(std::fmax(0.0f, 1.0f - u * u));
    const float ey = (y - top) / ry;
    const float r2 = u * u + ey * ey;
    const float topFront = top + ry * nz, bottomFront = bottom + ry * nz;
    const float side = clamp01(edgeX + 0.5f);
    Col w;
    float wc = 0.0f;
    if (r2 < 1.0f) {
      // The top: a pool of melted wax in a raised lip, lit hard from just above.
      const float pool = smooth(0.52f, 0.38f, r2);
      w = scale(wax, lit ? 0.80f + 0.16f * (1.0f - r2) : 0.2f + 0.08f * (1.0f - r2));
      w = mix(w, lit ? Col{0.98f, 0.7f, 0.36f} : scale(wax, 0.14f), pool * 0.85f);
      if (lit) {  // the flame's reflection in the pool
        const float refl = std::exp(-(u * u / 0.012f + sqr(ey + 0.05f) / 0.06f));
        w = plus(w, scale(Col{1.0f, 0.9f, 0.6f}, 0.75f * refl * pool));
      }
      if (r2 > 0.8f) w = scale(w, 1.08f);
      wc = side * clamp01((1.0f - r2) * ry * 0.6f + 0.5f);
    } else if (y >= top && y <= bottomFront + 0.5f) {
      const float down = std::fmax(0.0f, y - topFront);
      const float streak = 1.0f + 0.03f * std::sin(x * 0.9f + std::sin(y * 0.045f) * 2.0f);
      if (lit) {
        const float l = std::exp(-down / (0.75f * R));
        const float glow = std::exp(-down / (0.14f * R));
        const float glow2 = std::exp(-down / (0.3f * R));
        w = scale(wax, (0.12f + 0.62f * l * (0.3f + 0.7f * nz)) * streak);
        w = plus(w, scale(warm, (0.55f * glow + 0.22f * glow2) * (0.45f + 0.55f * nz)));
      } else {
        w = scale(wax, (0.08f + 0.24f * std::pow(nz, 1.5f)) * streak);
      }
      // A little darker where it stands on the dish.
      w = scale(w, 1.0f - 0.35f * smooth(bottomFront - 8.0f, bottomFront, y));
      // The drips: raised ribs of wax running down from the rim.
      static constexpr float kDrip[3][3] = {{-0.55f, 11.0f, 70.0f}, {0.18f, 9.0f, 112.0f}, {0.7f, 10.0f, 46.0f}};
      for (const auto& d : kDrip) {
        const float startY = top + ry * std::sqrt(std::fmax(0.0f, 1.0f - d[0] * d[0])) - 3.0f;
        if (y < startY) continue;
        const float along = y - startY;
        const float dxp = cx + d[0] * rx + std::sin(along * 0.06f + d[0] * 9.0f) * std::fmin(1.0f, along / 20.0f);
        const float half = d[1] * 0.5f * (1.0f - 0.3f * std::fmin(1.0f, along / (d[2] + 1.0f)));
        const float s = (x - dxp) / half;
        const float endY = startY + d[2];
        float k = -1.0f;
        if (y <= endY && std::fabs(s) < 1.0f) {
          k = std::sqrt(1.0f - s * s);
        } else {
          const float q = sqr((x - dxp) / (half * 1.25f)) + sqr((y - endY) / (half * 1.25f));
          if (q < 1.0f) k = std::sqrt(1.0f - q);
        }
        if (k < 0.0f) continue;
        w = scale(w, 0.96f + 0.1f * k);
        w = plus(w, scale(Col{1.0f, 0.95f, 0.85f}, (lit ? 0.14f : 0.04f) * std::pow(clamp01(1.0f - std::fabs(s + 0.35f)), 8.0f)));
      }
      wc = side * clamp01(bottomFront + 0.5f - y);
    }
    if (wc > 0.0f) {
      c = mix(scale(c, cover), w, wc);
      cover = cover + (1.0f - cover) * wc;
      if (cover > 0.0f) c = scale(c, 1.0f / cover);
    }
  }
  *r = c.r, *g = c.g, *b = c.b, *a = cover;
}

void FirePattern::paintLighter(int xi, int yi, bool lit, float* r, float* g, float* b, float* a) const {
  const float R = R_, cx = cx_;
  const float x = xi + 0.5f, y = yi + 0.5f;
  const float bt = cy_ + 0.04f * R, bb = cy_ + 0.8f * R, bhw = 0.3f * R;
  const float cl = cx - 0.26f * R, cr = cx + 0.2f * R, ct = top_, cb = bt;
  const float lx = baseX_, ly = baseY_ - 0.2f * R;  // where the flame's light comes from
  const float dist = std::sqrt(sqr(x - lx) + sqr(y - ly));
  const Col warm{1.0f, 0.58f, 0.22f};
  auto chrome = [&](float u, float glowK) {
    const float prof = 0.2f + 0.55f * std::exp(-sqr((u + 0.4f) / 0.28f)) + 0.32f * std::exp(-sqr((u - 0.52f) / 0.15f)) -
                       0.12f * smooth(0.82f, 1.0f, std::fabs(u));
    const float brushed = 1.0f + 0.07f * (hash(xi) - 0.5f) + 0.05f * (hash(xi / 3 + 977) - 0.5f);
    if (!lit) return scale(Col{0.78f, 0.82f, 0.9f}, prof * 0.36f * brushed);
    Col c = scale(Col{0.88f, 0.87f, 0.86f}, prof * 0.82f * brushed);
    return plus(c, scale(warm, glowK * std::exp(-dist / (0.33f * R))));
  };
  Col c;
  float cover = 0.0f;
  auto over = [&](Col top, float k) {
    if (k <= 0.0f) return;
    c = mix(scale(c, cover), top, k);
    cover = cover + (1.0f - cover) * k;
    if (cover > 0.0f) c = scale(c, 1.0f / cover);
  };

  // The lid, open round its hinge at the body's top right corner.
  {
    const float hx = cx + bhw, hy = bt;
    const float rx = x - hx, ry = y - hy;
    const float cs = std::cos(kLidOpen), sn = std::sin(kLidOpen);
    const float lxx = rx * cs + ry * sn, lyy = -rx * sn + ry * cs;  // in the closed lid's frame
    const float lhh = 0.135f * R;
    const float sd = sdRoundRect(lxx, lyy, -bhw, -lhh, bhw, lhh, 0.06f * R);
    if (sd < 0.5f) {
      const float u = (lxx + bhw) / bhw;
      Col k = chrome(u, 0.55f);
      const float in = -sd;
      if (in < 2.0f) k = scale(k, 1.25f);
      else if (in < 3.5f) k = scale(k, 0.6f);
      // Its open mouth, where the inside shows.
      if (lyy > -0.035f * R) k = lit ? mix(scale(warm, 0.55f), scale(k, 0.5f), 0.3f) : scale(k, 0.35f);
      over(k, clamp01(0.5f - sd));
    }
  }

  // The body: brushed chrome round a red enamel panel with a gold flame.
  {
    const float sd = sdRoundRect(x, y, cx, (bt + bb) * 0.5f, bhw, (bb - bt) * 0.5f, 0.07f * R);
    if (sd < 0.5f) {
      Col k = chrome((x - cx) / bhw, 0.35f);
      const float in = -sd;
      if (in < 2.0f) k = scale(k, 1.3f);
      else if (in < 3.5f) k = scale(k, 0.55f);
      const float pcy = (bt + bb) * 0.5f + 0.01f * R, phw = bhw - 0.075f * R, phh = (bb - bt) * 0.5f - 0.09f * R;
      const float psd = sdRoundRect(x, y, cx, pcy, phw, phh, 0.045f * R);
      if (psd < 0.5f) {
        const float v = (y - (pcy - phh)) / (2.0f * phh);
        const float gloss = 1.15f - 0.5f * v;
        const float d = (x - cx) + (y - pcy) * 0.55f + 0.08f * R;
        const float spec = std::exp(-sqr(d / (0.05f * R)));
        const Col red{0.72f, 0.05f, 0.04f};
        Col e = lit ? plus(plus(scale(red, 0.82f * gloss), scale(Col{1, 1, 1}, 0.32f * spec)),
                           scale(warm, 0.12f * std::exp(-dist / (0.45f * R))))
                    : plus(scale(red, 0.26f * gloss), scale(Col{1, 1, 1}, 0.07f * spec));
        // The flame on it, in gold, with a pale heart.
        const float ecx = cx, ecy = pcy + 0.03f * R;
        auto drop = [&](float tipY, float ballY, float br, float sway) {
          const float db = std::sqrt(sqr(x - ecx) + sqr(y - ballY)) - br;
          float best = db;
          const float t = (y - tipY) / (ballY - tipY);
          if (t >= 0.0f && t <= 1.0f) {
            const float off = sway * std::sin(t * 3.6f + 0.5f) * (1.0f - t);
            best = std::fmin(best, std::fabs(x - ecx - off) - br * std::pow(t, 0.75f));
          }
          return best;
        };
        const float outer = drop(ecy - 0.18f * R, ecy + 0.06f * R, 0.085f * R, 0.035f * R);
        const float inner = drop(ecy - 0.06f * R, ecy + 0.08f * R, 0.042f * R, 0.02f * R);
        const Col gold{0.98f, 0.74f, 0.28f}, pale{1.0f, 0.93f, 0.62f};
        const float lk = lit ? 0.95f : 0.3f;
        e = mix(e, scale(gold, lk * (0.85f + 0.3f * (1.0f - v))), clamp01(0.5f - outer));
        e = mix(e, scale(pale, lk), clamp01(0.5f - inner));
        if (psd > -2.2f) e = scale(Col{0.95f, 0.72f, 0.3f}, lit ? 0.9f : 0.3f);  // a gold pinstripe round it
        k = mix(k, e, clamp01(0.5f - psd));
      }
      over(k, clamp01(0.5f - sd));
    }
  }

  // The chimney, with its two rows of holes; the flame's light shows through.
  {
    const float sd = sdRoundRect(x, y, (cl + cr) * 0.5f, (ct + cb) * 0.5f, (cr - cl) * 0.5f, (cb - ct) * 0.5f, 0.02f * R);
    if (sd < 0.5f && y < cb + 1.0f) {
      Col k = chrome((x - (cl + cr) * 0.5f) / ((cr - cl) * 0.5f), 0.9f);
      if (y < ct + 2.5f) k = scale(k, 1.3f);
      const float hr = 0.032f * R;
      for (int row = 0; row < 2; ++row) {
        const float hy = ct + (0.1f + 0.105f * row) * R;
        for (int col = 0; col < 4; ++col) {
          const float hx = cl + (col + 0.5f) * (cr - cl) / 4.0f;
          const float hd = std::sqrt(sqr(x - hx) + sqr(y - hy)) - hr;
          if (hd > 0.5f) continue;
          const float v = (y - hy) / hr;  // -1 top to 1 bottom
          Col inside = lit ? scale(Col{1.0f, 0.55f, 0.15f}, (row == 0 ? 0.95f : 0.7f) * (0.55f + 0.45f * (0.5f + 0.5f * v)))
                           : Col{0.02f, 0.02f, 0.025f};
          if (hd > -1.6f) inside = scale(k, v < 0.0f ? 0.4f : 1.3f);  // the hole's edge
          k = mix(k, inside, clamp01(0.5f - hd));
        }
      }
      over(k, clamp01(0.5f - sd));
    }
  }

  // The hinge.
  {
    const float hx = cx + bhw, hy = bt;
    const float d = std::sqrt(sqr(x - hx) + sqr(y - hy)), hr = 0.036f * R;
    if (d < hr + 0.5f) {
      const float u = (x - hx) / hr;
      Col k = chrome(u * 0.9f - 0.2f, 0.4f);
      if (d < hr * 0.35f) k = scale(k, 0.45f);
      over(k, clamp01(hr + 0.5f - d));
    }
  }
  *r = c.r, *g = c.g, *b = c.b, *a = cover;
}

bool FirePattern::inChimney(float x, float y) const {
  if (kind_ != Kind::Lighter) return false;
  return x > cx_ - 0.26f * R_ && x < cx_ + 0.2f * R_ && y > top_ && y < cy_ + 0.04f * R_;
}

// ------------------------------------------------------------- flame ---

// The flame as light, in its own frame: along it from the wick and across
// it. It leans by tilt_, wavers, trails a quick swing, and bends away from a
// blow. The candle's is small and bright with a blue foot; the lighter's
// bigger, more orange, with a wider blue base.
void FirePattern::drawFlame(Px& px, float bx, float by, float H, float Wd, float bright, bool lighterStyle,
                            float blow) const {
  if (H < 1.0f || bright <= 0.01f) return;
  const float ang = tilt_.angle();
  const float s = std::sin(ang), c = std::cos(ang);
  const float trail = std::fmax(-1.2f, std::fmin(1.2f, -tilt_.speed() * 0.08f));
  const float reach = H * (0.12f + 0.9f * blow + 0.25f * std::fabs(trail) + 0.1f * gust_) + Wd * 1.6f;
  // The bounding box of the flame's rectangle, turned.
  float minX = 1e9f, maxX = -1e9f, minY = 1e9f, maxY = -1e9f;
  for (int k = 0; k < 4; ++k) {
    const float al = (k & 1) ? 1.2f * H : -0.15f * H;
    const float ac = (k & 2) ? reach : -reach;
    const float px0 = bx + al * s + ac * c, py0 = by - al * c + ac * s;
    minX = std::fmin(minX, px0), maxX = std::fmax(maxX, px0), minY = std::fmin(minY, py0), maxY = std::fmax(maxY, py0);
  }
  const int x0 = std::max(0, static_cast<int>(minX)), x1 = std::min(px.w - 1, static_cast<int>(maxX) + 1);
  const int y0 = std::max(0, static_cast<int>(minY)), y1 = std::min(px.h - 1, static_cast<int>(maxY) + 1);
  const float t9 = time_ * 9.0f, t17 = time_ * 17.0f;
  // Update 41: the bend and width along the flame, worked out once a frame
  // in steps (not per pixel: sines and roots are slow on the puck).
  constexpr int kSteps = 96;
  float bendAt[kSteps + 1], widthAt[kSteps + 1];
  for (int i = 0; i <= kSteps; ++i) {
    const float tp = std::fmax(0.0f, -0.12f + 1.24f * i / kSteps);
    const float tp15 = tp * std::sqrt(tp);
    bendAt[i] = H * ((0.028f * std::sin(t9 - tp * 5.0f) + gust_ * 0.07f * std::sin(t17 - tp * 7.0f)) * tp +
                     blowDir_ * blow * 0.9f * tp15 + trail * tp15);
    const float q = std::fmax(0.0f, 1.0f - tp);
    widthAt[i] = lighterStyle ? std::fmax(0.8f, Wd * 1.7f * std::sqrt(tp + 0.12f) * q * (1.0f - 0.15f * tp))
                              : std::fmax(0.8f, Wd * 1.9f * std::sqrt(tp + 0.07f) * q * (1.0f - 0.2f * tp));
  }
  for (int y = y0; y <= y1; ++y) {
    for (int x = x0; x <= x1; ++x) {
      const float dx = x + 0.5f - bx, dy = y + 0.5f - by;
      const float along = dx * s - dy * c, across = dx * c + dy * s;
      const float tt = along / H;
      if (tt < -0.12f || tt > 1.12f) continue;
      const float tp = std::fmax(0.0f, tt);
      const float fi = (tt + 0.12f) * (kSteps / 1.24f);
      const int i0 = std::min(kSteps - 1, static_cast<int>(fi));
      const float fr = fi - i0;
      const float local = across - (bendAt[i0] + (bendAt[i0 + 1] - bendAt[i0]) * fr);
      const float wt = widthAt[i0] + (widthAt[i0 + 1] - widthAt[i0]) * fr;
      const float rr = std::fabs(local) / wt;
      float al = clamp01((1.12f - rr) / 0.45f);
      if (al <= 0.0f) continue;
      if (tt < 0.0f) al *= clamp01(1.0f + tt / 0.1f);
      al *= bright;
      const float m = clamp01(rr * 0.8f + std::fmax(0.0f, tp - 0.5f) * 1.2f);
      Col col;
      if (lighterStyle) {
        col = mix(Col{1.0f, 0.9f, 0.6f}, Col{1.0f, 0.6f, 0.16f}, smooth(0.0f, 0.5f, m));
        col = mix(col, Col{0.88f, 0.26f, 0.04f}, smooth(0.45f, 1.0f, m));
        const float blue = (1.0f - smooth(0.05f, 0.3f, tp)) * smooth(0.1f, 0.8f, rr);
        col = mix(col, Col{0.2f, 0.35f, 1.0f}, blue * 0.85f);
        if (tp < 0.12f && rr < 0.5f) col = scale(col, 0.55f + 0.45f * tp / 0.12f);
      } else {
        col = mix(Col{1.0f, 0.95f, 0.76f}, Col{1.0f, 0.68f, 0.2f}, smooth(0.0f, 0.55f, m));
        col = mix(col, Col{0.86f, 0.28f, 0.05f}, smooth(0.5f, 1.0f, m));
        if (tp < 0.35f && rr < 0.4f) col = scale(col, 0.72f + 0.28f * (tp / 0.35f));  // the darker heart round the wick
        const float blue = (1.0f - smooth(0.0f, 0.2f, tp)) * smooth(0.25f, 0.9f, rr);
        col = mix(col, Col{0.15f, 0.22f, 0.85f}, blue * 0.8f);
      }
      if (inChimney(x, y)) al *= 0.22f;  // behind the chimney's front
      px.add(x, y, scale(col, al));
    }
  }
}

void FirePattern::drawGlow(Px& px, float gx, float gy, float radius, float k, bool add) const {
  if (k <= 0.005f) return;
  const int x0 = std::max(0, static_cast<int>(gx - radius)) & ~1, x1 = std::min(px.w - 2, static_cast<int>(gx + radius));
  const int y0 = std::max(0, static_cast<int>(gy - radius)) & ~1, y1 = std::min(px.h - 2, static_cast<int>(gy + radius));
  const float inv = 1.0f / (radius * radius);
  for (int y = y0; y <= y1; y += 2) {
    for (int x = x0; x <= x1; x += 2) {
      const float d2 = ((x - gx) * (x - gx) + (y - gy) * (y - gy)) * inv;
      if (d2 >= 1.0f) continue;
      const float f = (1.0f - d2) * (1.0f - d2) * k;
      const Col c = add ? Col{0.36f * f, 0.2f * f, 0.07f * f} : Col{0.3f * f, 0.13f * f, 0.03f * f};
      if (add) {
        px.addSquare(x, y, c);
      } else {
        px.set(x, y, c), px.set(x + 1, y, c), px.set(x, y + 1, c), px.set(x + 1, y + 1, c);
      }
    }
  }
}

// ------------------------------------------------------ smoke, sparks ---

void FirePattern::puff(float x, float y, float strength) {
  for (Puff& p : puffs_) {
    if (p.live) continue;
    const float a = tilt_.angle();
    const float sp = 18.0f + 14.0f * rnd();
    p = Puff{};
    p.x = x, p.y = y;
    p.vx = std::sin(a) * sp + (rnd() - 0.5f) * 8.0f, p.vy = -std::cos(a) * sp + (rnd() - 0.5f) * 8.0f;
    p.life = 2.8f + 1.6f * rnd(), p.strength = strength, p.seed = rnd() * 10.0f;
    p.live = true;
    return;
  }
}

void FirePattern::spark(float x, float y, float vx, float vy, float life, bool ember) {
  for (Spark& s : sparks_) {
    if (s.live) continue;
    s = Spark{};
    s.x = x, s.y = y, s.vx = vx, s.vy = vy, s.life = life, s.ember = ember, s.live = true;
    return;
  }
}

void FirePattern::drawSmoke(Px& px) const {
  for (const Puff& p : puffs_) {
    if (!p.live) continue;
    const float f = p.age / p.life;
    const float rad = 3.0f + 26.0f * f;
    const float k = 0.42f * p.strength * (1.0f - f) * (1.0f - f) * clamp01(p.age / 0.15f) * (6.0f / (rad + 3.0f));
    if (k < 0.004f) continue;
    const int step = rad > 7.0f ? 2 : 1;
    const int x0 = std::max(0, static_cast<int>(p.x - rad)), x1 = std::min(px.w - 2, static_cast<int>(p.x + rad));
    const int y0 = std::max(0, static_cast<int>(p.y - rad)), y1 = std::min(px.h - 2, static_cast<int>(p.y + rad));
    const float inv = 1.0f / (rad * rad);
    for (int y = y0; y <= y1; y += step) {
      for (int x = x0; x <= x1; x += step) {
        const float d2 = ((x - p.x) * (x - p.x) + (y - p.y) * (y - p.y)) * inv;
        if (d2 >= 1.0f) continue;
        const float v = (1.0f - d2) * k;
        const Col c{0.62f * v, 0.62f * v, 0.68f * v};
        if (step == 2) px.addSquare(x, y, c);
        else px.add(x, y, c);
      }
    }
  }
}

void FirePattern::drawSparks(Px& px) const {
  for (const Spark& s : sparks_) {
    if (!s.live) continue;
    const float f = s.age / s.life;
    const float k = (1.0f - f);
    const Col hot = s.ember ? mix(Col{1.0f, 0.6f, 0.2f}, Col{0.8f, 0.18f, 0.03f}, f) : mix(Col{1.0f, 0.95f, 0.7f}, Col{1.0f, 0.45f, 0.1f}, f);
    // A short streak behind it.
    const int n = s.ember ? 2 : 5;
    for (int i = 0; i < n; ++i) {
      const float t = i * 0.006f;
      const int x = static_cast<int>(s.x - s.vx * t), y = static_cast<int>(s.y - s.vy * t);
      const float w = k * (1.0f - i / static_cast<float>(n));
      px.add(x, y, scale(hot, w));
      if (i == 0) {
        px.add(x + 1, y, scale(hot, w * 0.5f)), px.add(x, y + 1, scale(hot, w * 0.5f));
        px.add(x - 1, y, scale(hot, w * 0.35f)), px.add(x, y - 1, scale(hot, w * 0.35f));
      }
    }
  }
}

// ----------------------------------------------------- candle extras ---

void FirePattern::drawCandleWick(Px& px) const {
  const float a = tilt_.angle();
  const float lean = std::fmax(-0.6f, std::fmin(0.6f, std::sin(a))) * (flame_ > 0.1f ? 1.0f : 0.3f);
  const float h = top_ - baseY_;
  for (int i = 0; i <= 16; ++i) {
    const float t = i / 16.0f;
    const float x = baseX_ - 1.5f + 2.5f * t * t + lean * 5.0f * t * t;
    const float y = top_ - 1.0f - h * t;
    Col c{0.08f, 0.06f, 0.05f};
    const float glow = std::fmax(flame_ > 0.05f ? 1.0f : 0.0f, ember_);
    if (t > 0.72f) c = mix(c, Col{1.0f, 0.38f, 0.08f}, glow * (t - 0.72f) / 0.28f);
    for (int w = -1; w <= 1; ++w) {
      const int xi = static_cast<int>(x) + w, yi = static_cast<int>(y);
      if (xi >= 0 && xi < px.w && yi >= 0 && yi < px.h) px.set(xi, yi, w == 0 ? c : scale(c, 0.7f));
    }
  }
  if (ember_ > 0.02f && flame_ < 0.05f) {  // the glowing tip after blowing out
    const float ex = baseX_ + 1.0f + lean * 5.0f, ey = baseY_ + 1.0f;
    const float flick = 0.8f + 0.2f * std::sin(time_ * 23.0f);
    for (int y = -4; y <= 4; ++y) {
      for (int x = -4; x <= 4; ++x) {
        const float d2 = (x * x + y * y) / 16.0f;
        if (d2 < 1.0f) px.add(static_cast<int>(ex) + x, static_cast<int>(ey) + y, scale(Col{1.0f, 0.3f, 0.05f}, ember_ * flick * (1.0f - d2) * 0.9f));
      }
    }
  }
}

// A match coming in to light the candle (t seconds since the tap): it
// slides in already burning, holds at the wick, then backs away and goes out.
void FirePattern::drawMatch(Px& px, float t) const {
  if (t > 1.3f) return;
  const float R = R_;
  const float fromX = baseX_ + 0.55f * R, fromY = baseY_ + 0.4f * R;
  const float atX = baseX_ + 0.07f * R, atY = baseY_ + 0.03f * R;
  float k;
  if (t < 0.4f) {
    const float e = t / 0.4f;
    k = 1.0f - (1.0f - e) * (1.0f - e);
  } else if (t < 0.7f) {
    k = 1.0f;
  } else {
    k = 1.0f - smooth(0.7f, 1.3f, t);
  }
  const float hx = fromX + (atX - fromX) * k, hy = fromY + (atY - fromY) * k;
  // The stick, down and to the right of the head.
  const float dx = 0.58f, dy = 0.81f, len = 0.5f * R;
  for (int i = 0; i < static_cast<int>(len); ++i) {
    const float x = hx + dx * (i + 6.0f), y = hy + dy * (i + 6.0f);
    const float shade = 0.5f + 0.5f * std::exp(-i / 40.0f);
    for (int w = -2; w <= 2; ++w) {
      const int xi = static_cast<int>(x + w * dy), yi = static_cast<int>(y - w * dx);
      if (xi < 0 || yi < 0 || xi >= px.w || yi >= px.h) continue;
      const float across = 1.0f - std::fabs(w) * 0.18f + (w == -1 ? 0.15f : 0.0f);
      px.set(xi, yi, scale(Col{0.88f, 0.68f, 0.42f}, 0.75f * shade * across));
    }
  }
  // The head, charring as it burns.
  const float burnt = smooth(0.0f, 0.8f, t);
  for (int y = -7; y <= 7; ++y) {
    for (int x = -7; x <= 7; ++x) {
      const float u = (x * dy - y * dx) / 4.5f, v = (x * dx + y * dy) / 6.5f;
      const float d2 = u * u + v * v;
      if (d2 >= 1.0f) continue;
      const Col head = mix(Col{0.62f, 0.1f, 0.06f}, Col{0.12f, 0.08f, 0.07f}, burnt);
      const int xi = static_cast<int>(hx + dx * 3.0f) + x, yi = static_cast<int>(hy + dy * 3.0f) + y;
      if (xi >= 0 && yi >= 0 && xi < px.w && yi < px.h) px.set(xi, yi, scale(head, 0.6f + 0.4f * (1.0f - d2)));
    }
  }
  // Its flame: full while it comes in, shaken out as it backs away.
  const float size = t < 0.75f ? smooth(0.0f, 0.12f, t) : 1.0f - smooth(0.75f, 1.05f, t);
  if (size > 0.02f) {
    drawGlow(px, hx, hy - 0.06f * R, 0.25f * R, 0.5f * size, true);
    drawFlame(px, hx + dx * 2.0f, hy + dy * 2.0f, 0.15f * R * size, 0.04f * R * (0.5f + 0.5f * size), size, false, 0.0f);
  }
}

// ---------------------------------------------------- lighter extras ---

// The flint wheel on the chimney's top right, seen face on: a knurled rim
// that spins when it is struck, and its rivet.
void FirePattern::drawWheel(Px& px) const {
  const float R = R_;
  const float wx = cx_ + 0.13f * R, wy = top_ + 0.005f * R, wr = 0.075f * R;
  const float L = clamp01(flame_);
  const int x0 = static_cast<int>(wx - wr * 1.1f), x1 = static_cast<int>(wx + wr * 1.1f);
  const int y0 = static_cast<int>(wy - wr * 1.1f), y1 = static_cast<int>(wy + wr * 1.1f);
  for (int y = y0; y <= y1; ++y) {
    for (int x = x0; x <= x1; ++x) {
      if (x < 0 || y < 0 || x >= px.w || y >= px.h) continue;
      const float dx = x + 0.5f - wx, dy = y + 0.5f - wy;
      const float rr = std::sqrt(dx * dx + dy * dy) / wr;
      const float phi = std::atan2(dy, dx);
      const float tooth = std::sin(phi * 22.0f + wheel_);
      const float edge = 1.0f + (tooth > 0.0f ? 0.07f : 0.0f);
      if (rr > edge) continue;
      float v;
      if (rr > 0.86f) {
        v = tooth > 0.0f ? 0.95f : 0.45f;  // the knurled rim
      } else if (rr < 0.24f) {
        v = 1.0f - rr * 1.5f;  // the rivet's dome
      } else {
        v = 0.5f + 0.12f * std::sin(rr * 28.0f) + 0.15f * (-dx - dy) / wr;
      }
      Col c = scale(Col{0.72f, 0.74f, 0.78f}, v * (0.3f + 0.6f * L));
      c = plus(c, scale(Col{1.0f, 0.55f, 0.2f}, 0.25f * L * clamp01(1.0f - dy / wr)));
      px.set(x, y, c);
    }
  }
}

// ------------------------------------------------------------ render ---

void FirePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = std::fmin(frame.dt, 0.1f);
  time_ += dt;
  stateT_ += dt;
  tilt_.update(dt, frame.gravity.x, frame.gravity.y);
  beat_.update(frame.dt, frame.audio);
  flare_ = std::fmax(0.0f, flare_ - dt * 3.0f);
  const float ang = tilt_.angle();
  const float upX = std::sin(ang), upY = -std::cos(ang);

  // Now and then a draught makes the flame dance.
  if (time_ > nextGust_) {
    gust_ = 1.0f;
    nextGust_ = time_ + 7.0f + 9.0f * rnd();
  }
  gust_ = std::fmax(0.0f, gust_ - dt / 1.6f);

  // A tap blows it out, or lights it.
  const bool tap = frame.touch.down && !wasDown_;
  wasDown_ = frame.touch.down;
  if (tap && stateT_ > 0.35f) {
    if (state_ == State::Lit) {
      state_ = State::Blowing, stateT_ = 0.0f;
      // Bend away from the finger.
      const float across = (frame.touch.x - baseX_) * std::cos(ang) + (frame.touch.y - baseY_) * std::sin(ang);
      blowDir_ = across < 0.0f ? 1.0f : -1.0f;
      sound::play(fx::Sound::Puff, 1.0f);
    } else if (state_ == State::Out) {
      state_ = State::Lighting, stateT_ = 0.0f, sparked_ = false;
      sound::play(fx::Sound::Flick, kind_ == Kind::Candle ? 1.15f : 1.0f);
    }
  }

  float blow = 0.0f;
  const bool candle = kind_ == Kind::Candle;
  switch (state_) {
    case State::Lit:
      flame_ += (1.0f - flame_) * std::fmin(1.0f, dt * 6.0f);
      break;
    case State::Blowing:
      blow = smooth(0.0f, 0.16f, stateT_);
      flame_ = std::fmax(0.0f, 1.0f - stateT_ / 0.26f);
      if (stateT_ >= 0.26f) {
        state_ = State::Out, stateT_ = 0.0f, flame_ = 0.0f, ember_ = 1.0f;
        for (int i = 0; i < 4; ++i) puff(baseX_, baseY_ - 3.0f, 1.2f);
      }
      break;
    case State::Out:
      ember_ = std::fmax(0.0f, ember_ - dt / (candle ? 2.6f : 0.9f));
      break;
    case State::Lighting:
      if (candle) {
        const float t = stateT_ - 0.4f;  // the match reaches the wick at 0.4 s
        if (t > 0.0f) {
          const float g = clamp01(t / 0.5f);
          flame_ = g * (1.0f + 0.25f * std::sin(g * kPi));
          ember_ = 0.0f;
        }
        if (stateT_ > 1.3f) state_ = State::Lit, stateT_ = 0.0f;
      } else {
        wheel_ += dt * (stateT_ < 0.2f ? 60.0f : 60.0f * std::exp(-(stateT_ - 0.2f) * 8.0f));
        if (!sparked_ && stateT_ > 0.04f) {
          sparked_ = true;
          const float sx = cx_ + 0.07f * R_, sy = top_ - 0.01f * R_;
          for (int i = 0; i < 16; ++i) {
            const float a = -kPi * (0.2f + 0.75f * rnd());
            const float sp = 120.0f + 220.0f * rnd();
            spark(sx, sy, std::cos(a) * sp - 60.0f, std::sin(a) * sp, 0.25f + 0.35f * rnd(), false);
          }
        }
        const float t = stateT_ - 0.1f;
        if (t > 0.0f) {
          const float g = clamp01(t / 0.12f);
          flame_ = g * (1.0f + 0.35f * std::exp(-std::fmax(0.0f, t - 0.12f) * 5.0f));
          ember_ = 0.0f;
        }
        if (stateT_ > 0.9f) state_ = State::Lit, stateT_ = 0.0f;
      }
      break;
  }

  // The beat: a flare, and an ember floats up off the tip.
  const bool burning = flame_ > 0.3f;
  if (beat_.beat() && burning) {
    flare_ = 1.0f;
    const float tipX = baseX_ + upX * flameH_ * 0.9f, tipY = baseY_ + upY * flameH_ * 0.9f;
    const int n = 1 + static_cast<int>(rnd() * 2.0f);
    for (int i = 0; i < n; ++i) {
      const float sp = 40.0f + 40.0f * rnd(), side = (rnd() - 0.5f) * 30.0f;
      spark(tipX, tipY, upX * sp - upY * side, upY * sp + upX * side, 0.9f + 0.6f * rnd(), true);
    }
  }

  // Smoke while the wick still glows.
  puffIn_ -= dt;
  if (state_ == State::Out && ember_ > 0.08f && puffIn_ <= 0.0f) {
    puffIn_ = candle ? 0.035f : 0.06f;
    puff(baseX_ + upX * 2.0f, baseY_ + upY * 2.0f, ember_ * (candle ? 1.0f : 0.6f));
  }
  for (Puff& p : puffs_) {
    if (!p.live) continue;
    p.age += dt;
    if (p.age >= p.life) {
      p.live = false;
      continue;
    }
    // Smoke rises (against gravity, the way the flame points), speeding up a
    // little, and curls.
    p.vx += upX * 22.0f * dt, p.vy += upY * 22.0f * dt;
    const float curl = std::sin(p.age * 2.3f + p.seed) * 26.0f;
    p.x += (p.vx - upY * curl) * dt, p.y += (p.vy + upX * curl) * dt;
  }
  // Sparks fall with the puck's gravity; embers rise and drift.
  for (Spark& s : sparks_) {
    if (!s.live) continue;
    s.age += dt;
    if (s.age >= s.life) {
      s.live = false;
      continue;
    }
    if (s.ember) {
      s.vx += std::sin(s.age * 6.0f + s.x) * 30.0f * dt;
    } else {
      s.vx += frame.gravity.x * 700.0f * dt, s.vy += frame.gravity.y * 700.0f * dt;
    }
    s.x += s.vx * dt, s.y += s.vy * dt;
  }

  // ---- drawing ----
  canvas.fillScreen(TFT_BLACK);
  if (canvas.getBuffer() == nullptr) return;
  Px px{static_cast<uint16_t*>(canvas.getBuffer()), canvas.width(), canvas.height()};
  const float flick = 0.5f * std::sin(time_ * 7.3f) + 0.3f * std::sin(time_ * 13.1f + 1.0f) + 0.2f * std::sin(time_ * 23.7f + 2.0f);
  const float bright = clamp01(0.9f + 0.07f * flick - 0.15f * gust_ + 0.1f * flare_);
  const float size = flame_ * (1.0f + 0.05f * flick - 0.1f * gust_ + 0.12f * flare_);
  const float light = clamp01(flame_) * bright;
  const float H = flameH_ * size;
  const float midX = baseX_ + upX * H * 0.45f, midY = baseY_ + upY * H * 0.45f;

  // The warm glow on the dark round it.
  drawBigGlow(px, midX, midY, R_ * (candle ? 0.62f : 0.78f) * (0.75f + 0.25f * light), light * (1.0f + 0.25f * flare_));

  // The body, mixed between its lit and dark paintings (update 41: two
  // colours mixed in one multiply each, and only once it is painted).
  if (painted_.load() == 2) {
    bodyFade_ = std::fmin(1.0f, bodyFade_ + dt * 4.0f);
    const uint32_t k = static_cast<uint32_t>(clamp01(light) * 32.0f + 0.5f);
    const uint32_t fade = static_cast<uint32_t>(bodyFade_ * 32.0f + 0.5f);
    auto spread = [](uint16_t v) { return (v | (static_cast<uint32_t>(v) << 16)) & 0x07E0F81Fu; };
    for (int j = 0; j < boxH_; ++j) {
      const int y = boxY_ + j;
      if (y < 0 || y >= px.h) continue;
      const uint16_t* lit = &bodyLit_[j * kBoxW];
      const uint16_t* dark = &bodyDark_[j * kBoxW];
      uint16_t* out = &px.buf[y * px.w + boxX_];
      for (int i = 0; i < boxW_; ++i) {
        const uint16_t d = dark[i];
        if (d == 0) continue;
        const uint16_t l = lit[i];
        uint16_t v;
        if (k >= 32) {
          v = __builtin_bswap16(l);
        } else if (k == 0 || l == d) {
          v = __builtin_bswap16(d);
        } else {
          const uint32_t m = ((spread(__builtin_bswap16(d)) * (32 - k) + spread(__builtin_bswap16(l)) * k) >> 5) & 0x07E0F81Fu;
          v = static_cast<uint16_t>(m | (m >> 16));
        }
        if (fade < 32) {
          const uint32_t m = ((spread(__builtin_bswap16(out[i])) * (32 - fade) + spread(v) * fade) >> 5) & 0x07E0F81Fu;
          v = static_cast<uint16_t>(m | (m >> 16));
        }
        out[i] = __builtin_bswap16(v);
      }
    }
  }

  if (candle) {
    drawCandleWick(px);
  } else {
    drawWheel(px);
  }
  // A brighter halo close round the flame, over the body.
  drawGlow(px, midX, midY, R_ * (candle ? 0.2f : 0.26f) * (0.8f + 0.2f * light), light * 0.55f, true);
  drawFlame(px, baseX_, baseY_, H, flameW_ * (0.45f + 0.55f * clamp01(flame_)), bright * clamp01(flame_ * 1.5f), !candle, blow);
  if (candle && state_ == State::Lighting) drawMatch(px, stateT_);
  drawSparks(px);
  drawSmoke(px);
}
