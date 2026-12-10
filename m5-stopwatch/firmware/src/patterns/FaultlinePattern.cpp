#include "patterns/FaultlinePattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/fastdraw.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
constexpr int kDots = 5200;
constexpr float kWaveTime = 1.1f;  // seconds for a beat's light to reach the far ends
// The light's colours, every eight beats: rose gold, violet, teal, rose.
constexpr float kHues[] = {0.03f, 0.8f, 0.5f, 0.93f};

inline int px(float v) { return static_cast<int>(std::lround(v)); }

inline float hash01(uint32_t i) {
  i = (i ^ 61u) ^ (i >> 16);
  i *= 9u;
  i ^= i >> 4;
  i *= 0x27d4eb2du;
  i ^= i >> 15;
  return (i & 0xFFFFFF) / 16777216.0f;
}

float segDistance(float px0, float py0, float x0, float y0, float x1, float y1) {
  const float dx = x1 - x0, dy = y1 - y0;
  const float len2 = dx * dx + dy * dy;
  float t = len2 > 0.0f ? ((px0 - x0) * dx + (py0 - y0) * dy) / len2 : 0.0f;
  t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
  const float ex = x0 + t * dx - px0, ey = y0 + t * dy - py0;
  return std::sqrt(ex * ex + ey * ey);
}

}  // namespace

FaultlinePattern::Seg FaultlinePattern::segs_[FaultlinePattern::kMaxSegs];
uint8_t FaultlinePattern::near_[FaultlinePattern::kGrid * FaultlinePattern::kGrid];
uint8_t FaultlinePattern::nearAlong_[FaultlinePattern::kGrid * FaultlinePattern::kGrid];

float FaultlinePattern::random01() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return static_cast<float>(seed_ >> 8) * (1.0f / 16777216.0f);
}

// One wandering path of the crack, and the branches off it.
void FaultlinePattern::addPath(float x, float y, float angle, float length, int steps, float width, float along,
                               int depth) {
  const float step = length / steps;
  for (int i = 0; i < steps && segCount_ < kMaxSegs; ++i) {
    angle += (random01() - 0.5f) * 0.7f;
    // The main crack keeps heading down and stays near the middle.
    if (depth == 0) angle += 0.25f * (kTwoPi / 4.0f - angle) - 0.4f * (x - cx_) / r_;
    float nx = x + step * std::cos(angle), ny = y + step * std::sin(angle);
    // Living, a branch stops when it reaches the rim.
    if (living_ && depth > 0) {
      const float ex = nx - cx_, ey = ny - cy_;
      if (ex * ex + ey * ey > r_ * r_ * 0.88f) break;
    }
    const float w = width * (1.0f - 0.6f * i / steps);
    const float a = along + 0.5f * (static_cast<float>(i) / steps) * (length / r_);
    segs_[segCount_++] = {static_cast<int16_t>(px(x)), static_cast<int16_t>(px(y)), static_cast<int16_t>(px(nx)),
                          static_cast<int16_t>(px(ny)), static_cast<uint8_t>(w < 1.0f ? 1 : w),
                          static_cast<uint8_t>(a > 1.0f ? 255 : a * 255.0f)};
    // Branches: many off the main crack, fewer off the branches.
    if (living_) {
      // Living: wide laterals that reach out across the stone, and branches off those.
      if (depth < 3 && random01() < (depth == 0 ? 0.5f : depth == 1 ? 0.3f : 0.2f)) {
        // Alternate sides off the main crack so it spreads both ways.
        const float side = depth == 0 ? (++sideFlip_ % 2 ? 1.0f : -1.0f) : (random01() < 0.5f ? -1.0f : 1.0f);
        const float branchAngle = angle + side * (0.8f + 0.6f * random01());
        const float branchLen = r_ * (depth == 0 ? 0.45f + 0.45f * random01()
                                                 : depth == 1 ? 0.18f + 0.25f * random01() : 0.08f + 0.12f * random01());
        const Fork fork{nx, ny, branchAngle, branchLen, w * 0.6f, a};
        if (depth == 0) {
          // The main crack is laid first, so its laterals can't use up the room for it.
          if (forkCount_ < kMaxForks) forks_[forkCount_++] = fork;
        } else {
          addPath(nx, ny, branchAngle, branchLen, depth == 1 ? 8 : 5, fork.width, a, depth + 1);
        }
      }
    } else if (depth < 2 && random01() < (depth == 0 ? 0.42f : 0.22f)) {
      const float side = random01() < 0.5f ? -1.0f : 1.0f;
      const float branchAngle = angle + side * (0.9f + 0.6f * random01());
      const float branchLen = r_ * (depth == 0 ? 0.2f + 0.4f * random01() : 0.08f + 0.15f * random01());
      addPath(nx, ny, branchAngle, branchLen, depth == 0 ? 9 : 5, w * 0.45f, a, depth + 1);
    }
    x = nx, y = ny;
  }
}

void FaultlinePattern::begin(int width, int height) {
  beat_.reset();
  cx_ = width * 0.5f;
  cy_ = height * 0.5f;
  r_ = cx_ < cy_ ? cx_ : cy_;
  time_ = 0.0f;
  hue_ = kHues[0];
  for (float& w : waves_) w = 9.0f;
  life_ = Life::Growing;
  grow_ = growTarget_ = 0.0f;
  buildCrack();
}

void FaultlinePattern::buildCrack() {
  seed_ = 977u + 7919u * ++round_ + (living_ ? 104729u : 0u);  // a new crack each time

  // The main crack, from the top of the disc to the bottom.
  segCount_ = 0;
  forkCount_ = 0;
  addPath(cx_ + r_ * 0.08f * (random01() - 0.5f), cy_ - r_ * 0.86f, kTwoPi / 4.0f, r_ * 1.75f, 34, r_ * 0.07f, 0.0f,
          0);
  for (int i = 0; i < forkCount_; ++i) {
    const Fork& f = forks_[i];
    addPath(f.x, f.y, f.angle, f.length, 14, f.width, f.along, 1);
  }

  // How near each cell of a coarse grid is to the crack, and to which part.
  const float cell = 2.0f * r_ / kGrid;
  const float reach = r_ * 0.22f;
  for (int gy = 0; gy < kGrid; ++gy) {
    for (int gx = 0; gx < kGrid; ++gx) {
      const float x = cx_ - r_ + (gx + 0.5f) * cell, y = cy_ - r_ + (gy + 0.5f) * cell;
      float best = 1e9f;
      uint8_t along = 0;
      for (int i = 0; i < segCount_; ++i) {
        const Seg& s = segs_[i];
        const float d = segDistance(x, y, s.x0, s.y0, s.x1, s.y1) - s.width * 0.5f;
        if (d < best) best = d, along = s.along;
      }
      const float n = best <= 0.0f ? 1.0f : std::fmax(0.0f, 1.0f - best / reach);
      near_[gy * kGrid + gx] = static_cast<uint8_t>(n * 255.0f);
      nearAlong_[gy * kGrid + gx] = along;
    }
  }
  maxAlong_ = 0.0f;
  for (int i = 0; i < segCount_; ++i) maxAlong_ = std::fmax(maxAlong_, segs_[i].along / 255.0f);
  if (maxAlong_ < 0.1f) maxAlong_ = 0.1f;
}

void FaultlinePattern::render(M5Canvas& c, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  time_ += dt;
  for (float& w : waves_) w += dt;
  // A beat sends light down the crack; in a quiet room a slow one every few seconds.
  const bool quiet = waves_[0] > 3.5f;
  if (beat_.beat() || quiet) {
    for (int i = kWaves - 1; i > 0; --i) waves_[i] = waves_[i - 1];
    waves_[0] = 0.0f;
  }
  const float pulse = beat_.pulse();
  easing::towardHue(hue_, kHues[(beat_.count() / 8) % 4], dt, 0.8f);

  // Living: the crack grows a step on each beat (and creeps on in quiet),
  // rests a while at full length, heals back to the top, and starts anew.
  if (living_) {
    const float step = maxAlong_ / 14.0f;
    const float creep = maxAlong_ * 0.025f * dt;
    switch (life_) {
      case Life::Growing:
        growTarget_ += creep + (beat_.beat() ? step : 0.0f);
        if (growTarget_ >= maxAlong_ + 0.02f) {
          growTarget_ = maxAlong_ + 0.02f;
          if (grow_ >= maxAlong_) life_ = Life::Resting, restBeats_ = 0, restTime_ = 0.0f;
        }
        break;
      case Life::Resting:
        restTime_ += dt;
        if (beat_.beat()) ++restBeats_;
        if (restBeats_ >= 16 || restTime_ > 12.0f) life_ = Life::Healing;
        break;
      case Life::Healing:
        growTarget_ -= creep * 1.5f + (beat_.beat() ? step * 1.5f : 0.0f);
        if (growTarget_ <= 0.0f) growTarget_ = 0.0f;
        if (grow_ <= 0.01f) {
          // Nothing left on screen: a good moment for the slow job of drawing a new crack.
          grow_ = growTarget_ = 0.0f;
          buildCrack();
          life_ = Life::Growing;
        }
        break;
    }
    easing::toward(grow_, growTarget_, dt, 0.25f);
  }
  const float grown = living_ ? grow_ : 2.0f;  // `along` beyond this hasn't cracked yet

  // How lit a part of the crack is, `along` 0 at the top to 1 at the ends.
  const auto light = [&](float along) {
    float v = living_ ? 0.3f + 0.25f * beat_.energy() + 0.3f * pulse : 0.04f * beat_.energy();
    // The growing tips burn brightest.
    if (living_) {
      const float t = (grown - along) / 0.06f;
      if (t >= 0.0f && t < 1.0f) v += 0.6f * (1.0f - t);
    }
    for (float w : waves_) {
      if (w > kWaveTime * 1.6f) continue;
      const float front = w / kWaveTime;
      const float d = (along - front) / 0.12f;
      v += std::exp(-d * d) * (1.0f - w / (kWaveTime * 1.6f));
    }
    return v > 1.0f ? 1.0f : v;
  };

  c.fillScreen(TFT_BLACK);

  // The stone: dots everywhere in the disc, thicker near the crack, fading
  // at the rim so the disc floats. Near the crack they catch its light.
  const float cell = 2.0f * r_ / kGrid;
  for (int i = 0; i < kDots; ++i) {
    const float a = kTwoPi * hash01(i * 3 + 1), d = r_ * 0.95f * std::sqrt(hash01(i * 3 + 2));
    const float x = cx_ + d * std::cos(a), y = cy_ + d * std::sin(a);
    int gx = static_cast<int>((x - cx_ + r_) / cell), gy = static_cast<int>((y - cy_ + r_) / cell);
    gx = gx < 0 ? 0 : (gx >= kGrid ? kGrid - 1 : gx);
    gy = gy < 0 ? 0 : (gy >= kGrid ? kGrid - 1 : gy);
    float n = near_[gy * kGrid + gx] / 255.0f;
    const float nearPart = nearAlong_[gy * kGrid + gx] / 255.0f;
    if (nearPart > grown) n *= 0.35f;  // stone the crack hasn't reached yet
    if (hash01(i * 3 + 3) > 0.4f + 0.6f * n) continue;  // sparser away from the crack
    const float rim = d > r_ * 0.75f ? 1.0f - (d - r_ * 0.75f) / (r_ * 0.2f) : 1.0f;
    const float lit = nearPart > grown ? 0.0f : n * n * light(nearPart);
    const float v = (0.4f + 0.35f * hash01(i)) * rim + 0.5f * lit;
    // Pale moonstone, or the light's colour where the crack's light catches it.
    const uint16_t col = lit > 0.2f ? fx::hsv565(hue_, 0.25f + 0.5f * lit, v > 1.0f ? 1.0f : v)
                                    : fx::hsv565(0.72f, 0.1f, v > 1.0f ? 1.0f : v);
    if (n > 0.6f || lit > 0.3f) {
      c.fillRect(px(x), px(y), 2, 2, col);
    } else {
      c.drawPixel(px(x), px(y), col);
    }
  }

  // The crack itself: dark, then the light running in it.
  // Living, it opens wider on the beat and narrows again between.
  const float breath = living_ ? 0.75f + 0.08f * std::sin(time_ * 0.8f) + 0.7f * pulse
                               : 1.0f + 0.08f * std::sin(time_ * 0.8f) + 0.15f * pulse;
  for (int i = 0; i < segCount_; ++i) {
    const Seg& s = segs_[i];
    if (s.along / 255.0f > grown) continue;
    fastdraw::wideLine(c, s.x0, s.y0, s.x1, s.y1, s.width * breath + 1.0f, TFT_BLACK);
  }
  for (int i = 0; i < segCount_; ++i) {
    const Seg& s = segs_[i];
    if (s.along / 255.0f > grown) continue;
    const float l = light(s.along / 255.0f);
    if (l < 0.05f) continue;
    const float w = (s.width * 0.3f + 0.5f) * (0.6f + 0.4f * l) * (living_ ? breath : 1.0f);
    fastdraw::wideLine(c, s.x0, s.y0, s.x1, s.y1, w, fx::hsv565(hue_, 0.75f - 0.35f * l * l, 0.25f + 0.75f * l));
  }
}
