#include "patterns/BananaPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/fastdraw.h"
#include "patterns/shapes.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

// The routine, in beats.
constexpr int kIntro = 8;          // drooping, a boing on every kick
constexpr int kTall = 40;          // the slow rise and peel, with coy slips back
constexpr int kBurst = kTall + 16;  // standing tall, swelling on every kick, vibrating more and more
constexpr int kEnd = kBurst + 6;    // confetti falling, then a fresh one
constexpr float kQuietBeat = 0.75f;  // seconds a step when no beat is heard

constexpr float kPeel[] = {0.14f, 0.95f, 1.0f};
constexpr float kPeelEdge[] = {0.11f, 1.0f, 0.80f};
constexpr float kFruit[] = {0.13f, 0.20f, 1.0f};

uint16_t colour(const float* c) { return fx::hsv565(c[0], c[1], c[2]); }
int px(float v) { return static_cast<int>(std::lround(v)); }

}  // namespace

void BananaPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  count_ = 0;
  sinceStep_ = 0.0f;
  peel_ = peelTarget_ = 0.0f;
  rise_ = riseTarget_ = 0.0f;
  boing_ = quiver_ = 0.0f;
  burst_ = -1.0f;
  fresh_ = 0.0f;
}

void BananaPattern::step() {
  sinceStep_ = 0.0f;
  ++count_;
  boing_ = 1.0f;
  if (count_ > kIntro && count_ <= kTall) {
    const int b = count_ - kIntro;
    float share = static_cast<float>(b) / (kTall - kIntro);
    if (b % 6 == 0) share -= 0.15f;  // coy: it slips back a little now and then
    if (share < 0.0f) share = 0.0f;
    riseTarget_ = share;
    peelTarget_ = share;
  }
  if (count_ > kTall && count_ < kBurst) quiver_ = static_cast<float>(count_ - kTall) / (kBurst - kTall);  // 0 to 1
  if (count_ == kBurst) {
    burst_ = 0.0f;
    quiver_ = 0.0f;
  }
  if (count_ >= kEnd) begin(0, 0);
}

void BananaPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  const float t = frame.timeMs * 0.001f;
  const float dt = frame.dt;
  sinceStep_ += dt;
  if (beat_.beat() || sinceStep_ > kQuietBeat * 1.6f) step();

  easing::toward(peel_, peelTarget_, dt, 0.6f);
  easing::toward(rise_, riseTarget_, dt, 0.5f);
  boing_ *= std::exp(-dt * 4.0f);
  fresh_ += dt;

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;

  // The stage: black, a warm spotlight pool that brightens on the beat.
  canvas.fillScreen(TFT_BLACK);
  for (int i = 6; i >= 1; --i) {
    fastdraw::circle(canvas, cx, cy, R * (0.32f + 0.09f * i), fx::hsv565(0.93f, 0.75f, (0.05f + 0.03f * pulse) * (7 - i)));
  }

  // The banana stands on its stalk end. Drooping, it leans well over; tall,
  // it stands nearly upright. Each kick gives it a boing, and before the
  // burst it trembles.
  const float grow = 0.6f + 0.4f * easing::fade(fresh_, 0.4f);
  // It swells on the kick all along, and much more once it's standing tall.
  const float swell = (0.06f + 0.30f * quiver_) * pulse;
  const float L = R * (0.88f + 0.10f * rise_) * grow * (1.0f + 0.25f * swell);
  const float W = R * 0.15f * grow * (1.0f + swell);
  const float shake = R * 0.012f * quiver_ * quiver_;  // the vibrating builds up
  const float baseX = cx - R * 0.10f + shake * std::sin(t * 83.0f), baseY = cy + R * 0.55f + shake * std::cos(t * 71.0f);
  float lean = 1.15f * (1.0f - rise_) + 0.10f;
  lean += 0.10f * boing_ * std::sin(t * 22.0f);
  lean += 0.05f * quiver_ * quiver_ * std::sin(t * 70.0f);  // vibrating harder and harder
  const float ux = std::sin(lean), uy = -std::cos(lean);  // along it
  const float nx = -uy, ny = ux;                          // across it, toward its outer curve
  const float curve = R * (0.24f - 0.12f * rise_) * grow;  // straighter as it stands up
  constexpr int kSeg = 36;
  float ex[kSeg + 1], ey[kSeg + 1], hw[kSeg + 1];
  for (int i = 0; i <= kSeg; ++i) {
    const float s = static_cast<float>(i) / kSeg;
    const float bow = curve * s * (1.0f - s) * 2.0f;
    ex[i] = baseX + L * s * ux + bow * nx;
    ey[i] = baseY + L * s * uy + bow * ny;
    const float sn = std::sin(kPi * (0.08f + 0.92f * s));
    const float body = sn > 0.0f ? std::pow(sn, 0.55f) : 0.0f;  // sin(pi) can come out a hair below 0
    hw[i] = W * (s < 0.08f ? 0.35f : body);  // narrow stalk end
  }
  // Below the peel line it's peel, above it the bare fruit. Once it has
  // exploded there's no banana, only confetti.
  if (burst_ < 0.0f) {
  const float line = 1.0f - 0.78f * peel_;
  auto band = [&](int i, float scale, uint16_t c) {
    const float dx0 = ex[i + 1] - ex[i], dy0 = ey[i + 1] - ey[i];
    const float d = std::sqrt(dx0 * dx0 + dy0 * dy0) + 1e-3f;
    const float px0 = -dy0 / d, py0 = dx0 / d;
    const float a = hw[i] * scale, b = hw[i + 1] * scale;
    const int x0 = px(ex[i] + px0 * a), y0 = px(ey[i] + py0 * a), x1 = px(ex[i] - px0 * a), y1 = px(ey[i] - py0 * a);
    const int x2 = px(ex[i + 1] + px0 * b), y2 = px(ey[i + 1] + py0 * b), x3 = px(ex[i + 1] - px0 * b), y3 = px(ey[i + 1] - py0 * b);
    canvas.fillTriangle(x0, y0, x1, y1, x2, y2, c);
    canvas.fillTriangle(x1, y1, x2, y2, x3, y3, c);
  };
  for (int i = 0; i < kSeg; ++i) {
    const float s = (i + 0.5f) / kSeg;
    if (s < line) {
      band(i, 1.08f, colour(kPeelEdge));
      band(i, 1.0f, s < 0.08f ? fx::hsv565(0.08f, 0.85f, 0.45f) : colour(kPeel));
    } else {
      band(i, 0.84f, colour(kFruit));
    }
  }
  // A highlight along it, and a rounded tip.
  for (int i = 4; i < kSeg - 2; i += 2) {
    const float s = static_cast<float>(i) / kSeg;
    fastdraw::circle(canvas, ex[i] - nx * hw[i] * 0.45f, ey[i] - ny * hw[i] * 0.45f, hw[i] * 0.16f,
                     s < line ? fx::hsv565(0.15f, 0.45f, 1.0f) : fx::hsv565(0.13f, 0.05f, 1.0f));
  }
  // A rounded end, no wider than the fruit there, so the contour stays smooth.
  if (peel_ > 0.05f) fastdraw::circle(canvas, ex[kSeg - 2], ey[kSeg - 2], hw[kSeg - 2] * 0.84f, colour(kFruit));
  else fastdraw::circle(canvas, ex[kSeg], ey[kSeg], W * 0.18f, fx::hsv565(0.08f, 0.8f, 0.35f));  // the dark tip

  // The peel's strips hang from the peel line, flopping lower as it goes.
  if (peel_ > 0.03f) {
    const int li = static_cast<int>(line * kSeg) < kSeg ? static_cast<int>(line * kSeg) : kSeg - 1;
    const float lx = ex[li], ly = ey[li], lw = hw[li];
    const float len = L * (0.10f + 0.70f * peel_);
    const float down = std::atan2(-uy, -ux);  // pointing back down it
    const float flop = 1.2f - 0.9f * peel_ + 0.12f * boing_ * std::sin(t * 18.0f);
    for (int k = -1; k <= 1; ++k) {
      const float a = down + k * flop;
      const float sx = lx + nx * lw * 0.7f * k, sy = ly + ny * lw * 0.7f * k;
      shapes::fillPetal(canvas, sx, sy, a, len, lw * 1.3f, colour(kPeelEdge), 1.2f, 0.6f);
      shapes::fillPetal(canvas, sx, sy, a, len * 0.94f, lw * 1.0f, colour(kPeel), 1.2f, 0.6f);
    }
  }

  }  // the banana

  // The burst: the whole banana goes up in confetti, dots and little hearts.
  if (burst_ >= 0.0f) {
    if (burst_ == 0.0f) {
      for (int i = 0; i < kBits; ++i) {
        const float a = kTwoPi * std::fmod(i * 0.618f, 1.0f);  // every way out of the whole banana
        const float v = R * (0.5f + 0.8f * std::fmod(i * 0.381f, 1.0f));
        const int at = (i * kSeg) / kBits;
        bitX_[i] = ex[at], bitY_[i] = ey[at];
        bitVx_[i] = std::cos(a) * v, bitVy_[i] = std::sin(a) * v;
        bitHue_[i] = std::fmod(i * 0.137f, 1.0f);
      }
    }
    burst_ += dt;
    const float fadeOut = 1.0f - easing::fade(burst_ - 1.2f, 1.5f);  // bright, then fading
    if (burst_ < 0.2f) fastdraw::circle(canvas, ex[kSeg / 2], ey[kSeg / 2], R * 0.5f * (1.0f - burst_ * 5.0f), TFT_WHITE);
    for (int i = 0; i < kBits && fadeOut > 0.0f; ++i) {
      bitVy_[i] += R * 1.4f * dt;  // falls
      bitX_[i] += bitVx_[i] * dt, bitY_[i] += bitVy_[i] * dt;
      const uint16_t c = fx::hsv565(bitHue_[i], 0.6f, fadeOut);
      if (i % 3 == 0) {  // a little heart
        const float r = R * 0.025f;
        fastdraw::circle(canvas, bitX_[i] - r * 0.5f, bitY_[i], r * 0.6f, c);
        fastdraw::circle(canvas, bitX_[i] + r * 0.5f, bitY_[i], r * 0.6f, c);
        canvas.fillTriangle(px(bitX_[i] - r * 1.1f), px(bitY_[i] + r * 0.1f), px(bitX_[i] + r * 1.1f),
                            px(bitY_[i] + r * 0.1f), px(bitX_[i]), px(bitY_[i] + r * 1.1f), c);
      } else {
        fastdraw::circle(canvas, bitX_[i], bitY_[i], R * 0.02f, c);
      }
    }
  }

  // Sparkles with the highs.
  const int sparkles = static_cast<int>(beat_.high() * 8.0f);
  for (int i = 0; i < sparkles; ++i) {
    const float a = kTwoPi * i / 8.0f + t * 0.4f;
    const float d = R * (0.68f + 0.08f * std::sin(t * 3.0f + i));
    fastdraw::circle(canvas, cx + d * std::cos(a), cy + d * std::sin(a), 2.0f, TFT_WHITE);
  }
}
