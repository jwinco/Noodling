#include "patterns/RadiancePattern.h"

#include <cmath>

#include "patterns/fastdraw.h"
#include "patterns/rampage/xmas.h"

using namespace xmas;

namespace {
constexpr int kGrooves = 100;
constexpr int kSteps = 14;
constexpr float kTravel = 1.4f;  // seconds for a wave to go from the rim to the centre

// Her three colours: gold, rose and teal, and where a groove sits between
// them as `palette` turns (every 16 kicks).
float grooveHue(float angle, float palette) {
  static constexpr float kHue[3] = {0.075f, 0.93f, 0.49f};  // warm gold, rose, teal
  const float t = palette + 0.5f + 0.5f * std::sin(angle * 2.0f);
  const int a = static_cast<int>(std::floor(t)) % 3, b = (a + 1) % 3;
  const float f = t - std::floor(t);
  float d = kHue[b] - kHue[a];
  d -= std::round(d);
  float h = kHue[a] + d * f;
  return h - std::floor(h);
}
}  // namespace

void RadiancePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  time_ = 0.0f;
  sinceBeat_ = 10.0f;
  sinceTick_ = 0.0f;
  ticks_ = 0;
  for (float& t : waveAt_) t = -10.0f;
  nextWave_ = 0;
  palette_ = paletteTarget_ = 0.0f;
}

void RadiancePattern::render(M5Canvas& c, const FrameInfo& frame) {
  const float dt = frame.dt;
  beat_.update(dt, frame.audio);
  time_ += dt;
  sinceBeat_ += dt;
  sinceTick_ += dt;
  bool tick = false;
  if (beat_.beat()) {
    sinceBeat_ = 0.0f;
    tick = true;
  } else if (sinceBeat_ > 2.0f && sinceTick_ > 1.2f) {
    tick = true;  // in quiet, a slow breath of its own
  }
  if (tick) {
    ++ticks_;
    sinceTick_ = 0.0f;
    waveAt_[nextWave_] = time_;
    nextWave_ = (nextWave_ + 1) % kWaves;
    if (ticks_ % 16 == 0) paletteTarget_ += 1.0f;
  }
  palette_ += (paletteTarget_ - palette_) * (1.0f - std::exp(-dt / 1.5f));
  const float quiet = sinceBeat_ < 2.0f ? 1.0f : 0.6f;

  c.fillScreen(TFT_BLACK);
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  // The oval, wider than tall, breathing very slightly.
  const float breathe = 1.0f + 0.015f * std::sin(time_ * 0.8f);
  const float ax = R * 0.9f * breathe, ay = R * 0.66f * breathe;
  // The centre: a soft upright seam the grooves gather into.
  const float seam = R * 0.07f;

  // How bright each wave is where it has got to: u is 1 at the rim, 0 at the
  // centre.
  float waveU[kWaves], waveK[kWaves];
  float bloom = 0.0f;
  for (int i = 0; i < kWaves; ++i) {
    const float age = time_ - waveAt_[i];
    waveU[i] = 1.0f - age / kTravel;
    waveK[i] = age < 0.0f || age > kTravel + 0.6f ? 0.0f : quiet;
    const float arrive = age - kTravel;
    bloom += waveK[i] * std::exp(-arrive * arrive / 0.03f);
  }

  for (int g = 0; g < kGrooves; ++g) {
    const float a = kTwoPi * g / kGrooves + 0.015f * std::sin(g * 7.3f);
    const float sa = std::sin(a);
    const float hue = grooveHue(a, palette_);
    const float len = 0.94f + 0.06f * rnd(g);
    // Each groove's own shimmer: a glint that runs in along it at a steady
    // pace, at its own offset.
    const float glint = std::fmod(time_ * 0.35f + rnd(g * 3 + 1), 1.0f);
    float lx = 0.0f, ly = 0.0f;
    for (int s = 0; s <= kSteps; ++s) {
      const float u = len * (1.0f - static_cast<float>(s) / kSteps);  // rim to centre
      // A gentle twist as the grooves run in, like a whorl.
      const float twist = 0.35f * (1.0f - u) * (1.0f - u) * (g % 2 ? 1.0f : 0.85f);
      const float ta = a + twist;
      // Toward the centre the grooves gather onto the seam, not a point.
      const float ex = ax * u * std::cos(ta), ey = ay * u * std::sin(ta);
      const float gather = 1.0f - u;
      const float x = cx + ex * (1.0f - gather * gather * 0.9f);
      const float yy = cy + ey + (gather * gather) * (sa * seam * 2.0f - ey * 0.5f);
      if (s > 0) {
        float light = 0.3f + 0.1f * std::sin(a * 3.0f + time_ * 0.4f);
        const float mid = 1.0f - (s - 0.5f) / kSteps;  // where along the groove this piece is
        const float dg = mid - (1.0f - glint);
        light += 0.45f * std::exp(-dg * dg / 0.004f);
        for (int w = 0; w < kWaves; ++w) {
          const float dw = (mid * len) - waveU[w];
          light += 0.7f * waveK[w] * std::exp(-dw * dw / 0.006f);
        }
        light *= 0.55f + 0.45f * mid;  // the rim catches more light
        const float v = light > 1.0f ? 1.0f : light;
        const float width = 1.4f + 1.6f * mid;
        if (v > 0.45f) fastdraw::wideLine(c, lx, ly, x, yy, width + 3.0f, hsv(hue, 0.9f, (v - 0.35f) * 0.45f));
        fastdraw::wideLine(c, lx, ly, x, yy, width, hsv(hue, 0.75f - 0.45f * v, 0.25f + 0.75f * v));
      }
      lx = x, ly = yy;
    }
  }
  // The centre blooms when a wave arrives, and glows softly between.
  const float b = bloom > 1.0f ? 1.0f : bloom;
  const float glowR = R * (0.06f + 0.06f * b);
  const float hue = grooveHue(0.0f, palette_);
  for (int i = 10; i >= 1; --i) {
    const float k = i / 10.0f;
    c.fillCircle(fastdraw::px(cx), fastdraw::px(cy), fastdraw::px(glowR * (0.3f + 0.9f * k)),
                 hsv(hue, 0.25f + 0.5f * k, (0.2f + 0.8f * b) * (1.0f - k * k) + 0.04f));
  }
  // A few sparkles that ride in on the newest wave.
  for (int i = 0; i < 10; ++i) {
    const float age = time_ - waveAt_[(nextWave_ + kWaves - 1) % kWaves];
    const float u = 1.0f - age / kTravel;
    if (u < 0.05f || u > 1.0f) break;
    const float a = kTwoPi * rnd(i * 13 + ticks_) ;
    const float sx = cx + ax * u * std::cos(a), sy = cy + ay * u * std::sin(a);
    c.fillCircle(fastdraw::px(sx), fastdraw::px(sy), 2, white(0.9f * quiet * u));
  }
}
