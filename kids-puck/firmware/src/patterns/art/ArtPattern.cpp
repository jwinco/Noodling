#include "patterns/art/ArtPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr float kWaveTime = 1.3f;  // seconds for a beat's light to cross the painting

// The open painting and, for each of its pixels, which kind of pixel it is
// (brightness class in the top two bits, position 0 to 63 in the rest).
// Shared by every Living Art show: only one shows at a time, and each
// opens its own painting in begin(). Both live in PSRAM on the watch.
M5Canvas& paintingCanvas() {
  static M5Canvas canvas;
  return canvas;
}
M5Canvas& kindCanvas() {
  static M5Canvas canvas;
  return canvas;
}
const ArtRecipe* openRecipe = nullptr;

inline uint16_t swap16(uint16_t v) { return static_cast<uint16_t>((v << 8) | (v >> 8)); }

inline float wrap01(float v) { return v - std::floor(v); }

float randomIn(uint32_t& seed, float lo, float hi) {
  seed = seed * 1664525u + 1013904223u;
  return lo + (hi - lo) * static_cast<float>(seed >> 8) * (1.0f / 16777216.0f);
}

// The angle round the middle as a share of a turn, 0 at the top, clockwise.
// A fast arctangent (within about 0.3 degrees): the place in a 64-step table
// needs no more.
float turnOf(float dx, float dy) {
  const float ax = std::fabs(dx), ay = std::fabs(dy);
  const float hi = ax > ay ? ax : ay, lo = ax > ay ? ay : ax;
  if (hi <= 0.0f) return 0.25f;
  const float t = lo / hi, t2 = t * t;
  float a = t * (0.99997726f + t2 * (-0.33262347f + t2 * (0.19354346f + t2 * (-0.11643287f + t2 * (0.05265332f - t2 * 0.01172120f)))));
  if (ay > ax) a = 1.57079633f - a;
  if (dx < 0.0f) a = 3.14159265f - a;
  if (dy < 0.0f) a = -a;
  return wrap01(a / kTwoPi + 0.25f);
}

}  // namespace

ArtPattern::Spark ArtPattern::sparks_[ArtPattern::kSparks];
uint8_t ArtPattern::light_[256][3];
float ArtPattern::radial_[ArtPattern::kRadial];
float ArtPattern::twistCos_[ArtPattern::kTwist];
float ArtPattern::twistSin_[ArtPattern::kTwist];

bool ArtPattern::open(int width, int height) {
  M5Canvas& art = paintingCanvas();
  M5Canvas& kinds = kindCanvas();
  if (art.getBuffer() == nullptr || art.width() != width || art.height() != height) {
    art.deleteSprite();
    kinds.deleteSprite();
    art.setPsram(true);
    art.setColorDepth(16);
    kinds.setPsram(true);
    kinds.setColorDepth(8);
    if (art.createSprite(width, height) == nullptr || kinds.createSprite(width, height) == nullptr) {
      art.deleteSprite();
      kinds.deleteSprite();
      openRecipe = nullptr;
      return false;
    }
    openRecipe = nullptr;
  }
  if (openRecipe == &recipe_) return true;

  art.fillSprite(TFT_BLACK);
  art.drawJpg(recipe_.jpeg, recipe_.jpegSize, 0, 0);
  auto* pixels = static_cast<uint16_t*>(art.getBuffer());
  auto* kind = static_cast<uint8_t*>(kinds.getBuffer());
  const float cx = width * 0.5f, cy = height * 0.5f;
  const float r = cx < cy ? cx : cy;
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const int i = y * width + x;
      const uint16_t c = swap16(pixels[i]);
      const int red = (c >> 11) << 3, green = ((c >> 5) & 63) << 2, blue = (c & 31) << 3;
      int lum = red > green ? red : green;
      lum = lum > blue ? lum : blue;
      if (lum < 14) {
        pixels[i] = 0;  // pure black, so the round screen's edge vanishes
        kind[i] = 0;
        continue;
      }
      int cls = lum < 45 ? 0 : lum < 110 ? 1 : lum < 190 ? 2 : 3;
      // Skin (warm, not too saturated) stays in the middle class, so faces
      // don't flash white on the beat while the bright light around them does.
      if (recipe_.calmSkin && cls > 1 && red > green && green > blue) {
        const int sat = (red - blue) * 100 / red;
        if (sat > 15 && sat < 62 && green * 100 > red * 55) cls = 1;
      }
      // Only the maths the flow needs (update 54: a square root and an
      // arctangent for every pixel made opening a painting slow on the watch).
      const float dx = x - cx, dy = y - cy;
      float place = 0.0f;
      switch (recipe_.flow) {
        case ArtRecipe::Flow::Outward: place = std::sqrt(dx * dx + dy * dy) / r; break;
        case ArtRecipe::Flow::Around: place = turnOf(dx, dy); break;
        case ArtRecipe::Flow::Upward: place = 1.0f - static_cast<float>(y) / height; break;
        case ArtRecipe::Flow::Downward: place = static_cast<float>(y) / height; break;
        case ArtRecipe::Flow::Eye: {
          const float dist = std::sqrt(dx * dx + dy * dy) / r;
          place = dist < recipe_.innerRadius ? 0.5f * dist / recipe_.innerRadius : 0.5f + 0.5f * turnOf(dx, dy);
          break;
        }
      }
      int p = static_cast<int>(place * 63.0f + 0.5f);
      p = p < 0 ? 0 : (p > 63 ? 63 : p);
      kind[i] = static_cast<uint8_t>(cls << 6 | p);
    }
  }
  openRecipe = &recipe_;
  return true;
}

void ArtPattern::begin(int width, int height) {
  beat_.reset();
  width_ = width;
  height_ = height;
  time_ = 0.0f;
  drift_ = 0.0f;
  for (float& w : waves_) w = 9.0f;
  calmPhase_ = 0.0f;
  calmCount_ = 0;
  for (int c = 0; c < 3; ++c) tint_[c] = recipe_.tints[0][c];
  for (Spark& s : sparks_) s.life = 0.0f;
  seed_ = 2246822519u;
  ready_ = open(width, height);
}

// How lit each kind of pixel is this frame.
void ArtPattern::buildLight(float pulse, float energy) {
  // How strongly each brightness class takes part: dark parts barely
  // change, the brightest parts swell and carry the waves.
  static constexpr float kBase[4] = {0.9f, 0.82f, 0.74f, 0.7f};
  static constexpr float kBeat[4] = {0.04f, 0.2f, 0.4f, 0.55f};
  static constexpr float kWave[4] = {0.04f, 0.3f, 0.65f, 0.85f};
  const bool around = recipe_.flow == ArtRecipe::Flow::Around;
  const bool eye = recipe_.flow == ArtRecipe::Flow::Eye;
  const float breath = 0.05f * std::sin(time_ * 0.9f) + 0.06f * energy;

  for (int p = 0; p < 64; ++p) {
    const float place = p / 63.0f;
    float wave = 0.0f;
    // Each recent beat sends light across; a slow one keeps going in quiet.
    const auto band = [&](float front, float width, bool loop) {
      float d = place - front;
      if (loop) d -= std::round(d);
      d /= width;
      return std::exp(-d * d);
    };
    for (float w : waves_) {
      if (w > kWaveTime * 1.5f) continue;
      const float fade = 1.0f - w / (kWaveTime * 1.5f);
      const float front = w / kWaveTime;
      if (eye) {
        // The eye: light out through the iris, then round the ring.
        wave += fade * (place < 0.5f ? band(front * 0.5f, 0.06f, false)
                                     : band(0.5f + 0.5f * wrap01(front * 0.8f), 0.07f, false));
      } else {
        wave += fade * band(around ? front : front * 1.15f - 0.05f, around ? 0.1f : 0.1f, around);
      }
    }
    if (eye) {
      wave += 0.35f * (place < 0.5f ? band(wrap01(drift_) * 0.5f, 0.06f, false)
                                    : band(0.5f + 0.5f * wrap01(drift_), 0.06f, false));
    } else {
      wave += 0.35f * band(wrap01(drift_), 0.08f, around);
    }
    if (wave > 1.0f) wave = 1.0f;
    // A fire flickers.
    const float flicker = recipe_.flicker * std::sin(p * 0.3f + time_ * 7.0f) * std::sin(p * 0.11f - time_ * 4.3f);

    for (int cls = 0; cls < 4; ++cls) {
      float g = kBase[cls] + breath + kBeat[cls] * pulse + kWave[cls] * wave + (cls >= 2 ? flicker : 0.0f);
      for (int c = 0; c < 3; ++c) {
        float v = g * (cls == 0 ? 1.0f : tint_[c]) * 16.0f * recipe_.gain;
        v = v < 0.0f ? 0.0f : (v > 40.0f ? 40.0f : v);
        light_[cls << 6 | p][c] = static_cast<uint8_t>(v + 0.5f);
      }
    }
  }
}

// This frame's bends for the recipe's warp.
void ArtPattern::buildWarp(float pulse) {
  const float R = (width_ < height_ ? width_ : height_) * 0.5f;
  switch (recipe_.warp) {
    case ArtRecipe::Warp::Eye: {
      // The pupil widens: near the centre of the iris the screen looks
      // closer in, so the dark pupil fills more of it.
      const float iris = R * 0.27f;
      radialMax2_ = iris * iris;
      // The ring of skulls rocks slowly to and fro; between it and the
      // still eye the turn eases in, so nothing tears.
      const float turn = 0.15f * std::sin(time_ * kTwoPi / 16.0f);
      for (int i = 0; i < kTwist; ++i) {
        const float t = static_cast<float>(i) / (kTwist - 1);
        const float a = turn * t * t * (3.0f - 2.0f * t);
        twistCos_[i] = std::cos(a);
        twistSin_[i] = std::sin(a);
      }
      const float d = 0.12f + 0.04f * std::sin(time_ * 0.7f) + 0.38f * pulse;
      for (int i = 0; i < kRadial; ++i) {
        const float e = std::sqrt(static_cast<float>(i) / (kRadial - 1));  // distance as a share of the iris
        radial_[i] = 1.0f - d * (1.0f - e) * (1.0f - e);
      }
      break;
    }
    case ArtRecipe::Warp::Ripple: {
      radialMax2_ = 2.0f * R * R;
      const float front = waves_[0] / kWaveTime;  // the latest beat's ripple, 0 at the centre
      const float fade = waves_[0] < kWaveTime * 1.5f ? 1.0f - waves_[0] / (kWaveTime * 1.5f) : 0.0f;
      for (int i = 0; i < kRadial; ++i) {
        const float rn = std::sqrt(2.0f * i / (kRadial - 1));  // distance as a share of the screen's radius
        float k = 1.0f - recipe_.warpAmount * pulse * (rn < 1.0f ? 1.0f - rn : 0.0f);
        const float d = (rn - front) / 0.07f;
        k += 0.018f * fade * std::exp(-d * d);
        k += 0.005f * std::sin(rn * 18.0f - time_ * 1.5f);
        radial_[i] = k;
      }
      break;
    }
    default: break;
  }
}

namespace {
constexpr int kBlock = 2;  // 1 for every pixel: sharper, about 4 times the work (ArtRecipe::sharp)

// Fills the block at x on this row and the one below (one pixel when sharp).
inline void put(uint16_t* row, uint16_t* below, int x, int w, uint16_t c, int block) {
  row[x] = c;
  if (block == 1) return;
  if (x + 1 < w) row[x + 1] = c;
  if (below != nullptr) {
    below[x] = c;
    if (x + 1 < w) below[x + 1] = c;
  }
}
}  // namespace

// The painting, lit, bent, breathing, floating or turning as the recipe
// says. Each pixel of the screen looks up where it comes from in the painting.
void ArtPattern::drawPainting(M5Canvas& canvas, float pulse) {
  auto* out = static_cast<uint16_t*>(canvas.getBuffer());
  const auto* pixels = static_cast<const uint16_t*>(paintingCanvas().getBuffer());
  const auto* kind = static_cast<const uint8_t*>(kindCanvas().getBuffer());
  if (out == nullptr || pixels == nullptr || kind == nullptr) return;
  const int w = width_, h = height_;
  const float cx = w * 0.5f, cy = h * 0.5f;
  const float R = cx < cy ? cx : cy;
  using Warp = ArtRecipe::Warp;
  const Warp warp = recipe_.warp;

  const float angle = recipe_.turn * time_;
  const float zoom = 1.0f + recipe_.swell * pulse;
  const float zx = zoom * (1.0f + 0.5f * recipe_.squash * pulse);
  const float zy = zoom * (1.0f - recipe_.squash * pulse);
  const float bob = recipe_.bob * std::sin(time_ * kTwoPi / 7.0f);
  const float ca = std::cos(angle), sa = std::sin(angle);
  const float stepX = ca / zx, stepY = -sa / zy;  // one step right on screen, in the painting

  // Bends that need the same numbers for every pixel.
  const float wcx = cx, wcy = recipe_.centerY > 0.0f ? recipe_.centerY * h : cy;
  const float radialStep = (kRadial - 1) / radialMax2_;
  const float twist0 = (R * 0.42f) * (R * 0.42f), twist1 = (R * 0.58f) * (R * 0.58f), iris2 = radialMax2_;
  const float twistStep = (kTwist - 1) / (twist1 - twist0);
  const float irisTurn = -0.12f * time_;
  const float ic = std::cos(irisTurn), is = std::sin(irisTurn);
  // Swinging from the string at the top.
  const float swing = recipe_.warpAmount * std::sin(time_ * 1.1f);
  const float wc = std::cos(swing), ws = std::sin(swing), pivotY = h * 0.03f;

  // Each look-up fills a kBlock x kBlock square: on the watch, working out
  // all 217,000 pixels one by one every frame is too slow to stay smooth
  // (update 31). Justin's Plasma does the same with bigger squares.
  const int block = recipe_.sharp ? 1 : kBlock;
  for (int y = 0; y < h; y += block) {
    const float dy0 = y - cy - bob, dx0 = -cx;
    float sx = cx + (dx0 * ca + dy0 * sa) / zx;
    float sy = cy + (-dx0 * sa + dy0 * ca) / zy;
    // Sideways sways, by height in the painting.
    float shift = 0.0f;
    const float yn = sy / h;
    switch (warp) {
      case Warp::Tentacles:
        if (yn > 0.4f) {
          const float depth = (yn - 0.4f) / 0.6f;
          shift = recipe_.warpAmount * (1.0f + 0.3f * pulse) * depth * std::sin(sy * 0.035f - time_ * 2.2f);
        }
        break;
      case Warp::Roots:
        if (yn > 0.58f) shift = recipe_.warpAmount * (yn - 0.58f) / 0.42f * std::sin(sy * 0.05f - time_ * 1.5f);
        break;
      case Warp::Slither: shift = recipe_.warpAmount * std::sin(sy * 0.028f - time_ * 1.6f); break;
      case Warp::Flame: {
        const float up = 1.0f - yn;
        shift = recipe_.warpAmount * up * up * (std::sin(sy * 0.07f + time_ * 7.0f) + 0.5f * std::sin(sy * 0.13f - time_ * 11.0f));
        break;
      }
      default: break;
    }
    uint16_t* row = out + y * w;
    uint16_t* below = y + 1 < h ? row + w : nullptr;
    const float blockX = stepX * block, blockY = stepY * block;
    for (int x = 0; x < w; x += block, sx += blockX, sy += blockY) {
      float fx = sx + shift, fy = sy;
      switch (warp) {
        case Warp::Eye: {
          const float dx = fx - cx, dy = fy - cy, r2 = dx * dx + dy * dy;
          if (r2 > twist0) {
            const int t = r2 >= twist1 ? kTwist - 1 : static_cast<int>((r2 - twist0) * twistStep);
            const float c = twistCos_[t], s = twistSin_[t];
            fx = cx + dx * c - dy * s;
            fy = cy + dx * s + dy * c;
          } else {
            const float ex = fx - wcx, ey = fy - wcy, e2 = ex * ex + ey * ey;
            if (e2 < iris2) {
              const float k = radial_[static_cast<int>(e2 * radialStep)];
              fx = wcx + k * (ex * ic - ey * is);
              fy = wcy + k * (ex * is + ey * ic);
            }
          }
          break;
        }
        case Warp::Ripple: {
          const float dx = fx - cx, dy = fy - cy, r2 = dx * dx + dy * dy;
          if (r2 < radialMax2_) {
            const float k = radial_[static_cast<int>(r2 * radialStep)];
            fx = cx + dx * k;
            fy = cy + dy * k;
          }
          break;
        }
        case Warp::Swing: {
          const float dx = fx - cx, dy = fy - pivotY;
          fx = cx + dx * wc + dy * ws;
          fy = pivotY - dx * ws + dy * wc;
          break;
        }
        default: break;
      }
      const int px = static_cast<int>(fx), py = static_cast<int>(fy);
      if (static_cast<unsigned>(px) >= static_cast<unsigned>(w) ||
          static_cast<unsigned>(py) >= static_cast<unsigned>(h)) {
        put(row, below, x, w, 0, block);
        continue;
      }
      const int i = py * w + px;
      const uint16_t src = pixels[i];
      if (src == 0) {
        put(row, below, x, w, 0, block);
        continue;
      }
      const uint8_t* g = light_[kind[i]];
      const uint16_t c = swap16(src);
      uint32_t r = ((c >> 11) * g[0]) >> 4, gr = (((c >> 5) & 63) * g[1]) >> 4, b = ((c & 31) * g[2]) >> 4;
      r = r > 31 ? 31 : r;
      gr = gr > 63 ? 63 : gr;
      b = b > 31 ? 31 : b;
      put(row, below, x, w, swap16(static_cast<uint16_t>(r << 11 | gr << 5 | b)), block);
    }
  }
}

void ArtPattern::moveSparks(float dt, float pulse, float energy) {
  if (recipe_.sparks == ArtRecipe::Sparks::None) return;
  const float cx = width_ * 0.5f, cy = height_ * 0.5f;
  const float R = cx < cy ? cx : cy;
  // New sparks: a few in quiet, more with the music, a burst on the beat.
  float want = dt * (5.0f + 28.0f * energy) + (beat_.beat() ? 10.0f : 0.0f);
  for (Spark& s : sparks_) {
    if (s.life > 0.0f) continue;
    if (want < 1.0f && randomIn(seed_, 0.0f, 1.0f) > want) break;
    want -= 1.0f;
    const float a = randomIn(seed_, 0.0f, kTwoPi);
    const float d = R * std::sqrt(randomIn(seed_, 0.0f, 1.0f)) * 0.85f;
    s.x = cx + d * std::cos(a);
    s.y = cy + d * std::sin(a);
    s.size = randomIn(seed_, 0.6f, 2.2f);
    s.life = randomIn(seed_, 1.5f, 3.5f);
    s.vx = s.vy = 0.0f;
    switch (recipe_.sparks) {
      case ArtRecipe::Sparks::Rise:
        s.y = cy + R * randomIn(seed_, 0.0f, 0.8f);
        s.vx = randomIn(seed_, -6.0f, 6.0f);
        s.vy = -randomIn(seed_, 18.0f, 45.0f);
        break;
      case ArtRecipe::Sparks::Drift:
        s.vx = randomIn(seed_, -8.0f, 8.0f);
        s.vy = randomIn(seed_, -8.0f, 8.0f);
        break;
      case ArtRecipe::Sparks::Radiate: {
        const float sp = randomIn(seed_, 25.0f, 55.0f);
        s.x = cx + R * 0.2f * std::cos(a);
        s.y = cy + R * 0.2f * std::sin(a);
        s.vx = sp * std::cos(a);
        s.vy = sp * std::sin(a);
        break;
      }
      case ArtRecipe::Sparks::Twinkle:
        s.life = randomIn(seed_, 0.3f, 0.7f);
        s.size = randomIn(seed_, 1.0f, 3.0f);
        break;
      case ArtRecipe::Sparks::None: break;
    }
  }
  for (Spark& s : sparks_) {
    if (s.life <= 0.0f) continue;
    s.life -= dt;
    s.x += s.vx * dt;
    s.y += s.vy * dt;
    const float ex = s.x - cx, ey = s.y - cy;
    if (ex * ex + ey * ey > R * R * 0.94f) s.life = 0.0f;
  }
  (void)pulse;
}

// Sparks only ever add light, so they glow over the painting.
void ArtPattern::drawSparks(M5Canvas& canvas, float pulse) {
  if (recipe_.sparks == ArtRecipe::Sparks::None) return;
  auto* out = static_cast<uint16_t*>(canvas.getBuffer());
  if (out == nullptr) return;
  const int w = width_, h = height_;
  const auto add = [&](int x, int y, float r, float g, float b) {
    if (static_cast<unsigned>(x) >= static_cast<unsigned>(w) || static_cast<unsigned>(y) >= static_cast<unsigned>(h)) {
      return;
    }
    uint16_t& p = out[y * w + x];
    const uint16_t c = swap16(p);
    int rr = (c >> 11) + static_cast<int>(r * 31.0f), gg = ((c >> 5) & 63) + static_cast<int>(g * 63.0f),
        bb = (c & 31) + static_cast<int>(b * 31.0f);
    rr = rr > 31 ? 31 : rr;
    gg = gg > 63 ? 63 : gg;
    bb = bb > 31 ? 31 : bb;
    p = swap16(static_cast<uint16_t>(rr << 11 | gg << 5 | bb));
  };
  const bool twinkle = recipe_.sparks == ArtRecipe::Sparks::Twinkle;
  for (int i = 0; i < kSparks; ++i) {
    const Spark& s = sparks_[i];
    if (s.life <= 0.0f) continue;
    const float fade = s.life < 0.6f ? s.life / 0.6f : 1.0f;
    const float v = (0.6f + 0.4f * pulse) * fade * recipe_.gain;
    // The spark's colour, as red, green and blue from 0 to 1.
    const uint16_t c = fx::hsv565(recipe_.sparkHue + 0.04f * std::sin(i * 2.3f), 0.55f, 1.0f);
    const float r = (c >> 11) / 31.0f * v, g = ((c >> 5) & 63) / 63.0f * v, b = (c & 31) / 31.0f * v;
    const int x = static_cast<int>(s.x), y = static_cast<int>(s.y);
    const float size = s.size * (1.0f + 0.4f * pulse);
    add(x, y, r + 0.3f * v, g + 0.3f * v, b + 0.3f * v);  // a white-hot heart
    if (twinkle) {
      // A star glint: a cross of light fading along its arms.
      const int arm = static_cast<int>(size * 3.0f);
      for (int k = 1; k <= arm; ++k) {
        const float f = 1.0f - static_cast<float>(k) / (arm + 1);
        add(x + k, y, r * f, g * f, b * f);
        add(x - k, y, r * f, g * f, b * f);
        add(x, y + k, r * f, g * f, b * f);
        add(x, y - k, r * f, g * f, b * f);
      }
    } else if (size >= 1.2f) {
      const float f = size >= 2.0f ? 0.7f : 0.45f;
      add(x + 1, y, r * f, g * f, b * f);
      add(x - 1, y, r * f, g * f, b * f);
      add(x, y + 1, r * f, g * f, b * f);
      add(x, y - 1, r * f, g * f, b * f);
      if (size >= 2.0f) {
        add(x + 1, y + 1, r * 0.3f, g * 0.3f, b * 0.3f);
        add(x - 1, y - 1, r * 0.3f, g * 0.3f, b * 0.3f);
        add(x + 1, y - 1, r * 0.3f, g * 0.3f, b * 0.3f);
        add(x - 1, y + 1, r * 0.3f, g * 0.3f, b * 0.3f);
      }
    }
  }
}

void ArtPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  time_ += dt;
  drift_ += dt / (recipe_.calm ? 11.0f : 7.0f);  // the slow wave
  for (float& w : waves_) w += dt;
  bool beat = false;
  float pulse = 0.0f, energy = 0.0f;
  int count = 0;
  if (recipe_.calm) {
    calmPhase_ += dt;
    if (recipe_.pulseEvery > 0.0f && calmPhase_ >= recipe_.pulseEvery) {
      calmPhase_ -= recipe_.pulseEvery;
      beat = true;
      ++calmCount_;
    }
    if (recipe_.pulseEvery > 0.0f) {
      // A breath of light: up quickly, fading over most of the second.
      const float k = calmPhase_ / recipe_.pulseEvery;
      pulse = 0.55f * (k < 0.12f ? k / 0.12f : std::exp(-(k - 0.12f) * 3.5f));
    }
    energy = 0.15f;
    count = static_cast<int>(time_ / 20.0f) * 16;  // a new tint every 20 s
  } else {
    beat_.update(frame.dt, frame.audio);
    beat = beat_.beat();
    pulse = beat_.pulse();
    energy = beat_.energy();
    count = static_cast<int>(beat_.count());
  }
  if (beat) {
    for (int i = kWaves - 1; i > 0; --i) waves_[i] = waves_[i - 1];
    waves_[0] = 0.0f;
  }
  const float* target = recipe_.tints[(count / 16) % 4];
  for (int c = 0; c < 3; ++c) easing::toward(tint_[c], target[c], dt, 1.5f);

  if (!ready_) {
    canvas.fillScreen(TFT_BLACK);
    return;
  }
  buildLight(pulse, energy);
  buildWarp(pulse);
  drawPainting(canvas, pulse);
  moveSparks(dt, pulse, energy);
  drawSparks(canvas, pulse);
}
