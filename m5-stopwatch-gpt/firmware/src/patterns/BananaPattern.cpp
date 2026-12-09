#include "patterns/BananaPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/shapes.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr int kRays = 16;
// Beats to peel a banana, then a few to admire it before the next one.
constexpr int kPeelBeats = 24;
constexpr int kAdmireBeats = 6;

// Banana colours (hue, saturation, value). The yellow is kept bright: dim
// yellow turns muddy.
constexpr float kPeel[] = {0.14f, 0.95f, 1.0f};
constexpr float kPeelEdge[] = {0.11f, 1.0f, 0.85f};
constexpr float kFruit[] = {0.13f, 0.22f, 1.0f};

uint16_t colour(const float* c, float lift = 0.0f) {
  const float v = c[2] + lift;
  return fx::hsv565(c[0], c[1], v > 1.0f ? 1.0f : v);
}

}  // namespace

void BananaPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  turn_ = 0.0f;
  peel_ = peelTarget_ = 0.0f;
  beatsPeeled_ = 0;
  sincePop_ = 10.0f;
}

void BananaPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;

  // Each beat peels it a little more; once peeled and admired, a new one.
  if (beat_.beat()) {
    ++beatsPeeled_;
    if (beatsPeeled_ <= kPeelBeats) peelTarget_ = static_cast<float>(beatsPeeled_) / kPeelBeats;
    if (beatsPeeled_ >= kPeelBeats + kAdmireBeats) {
      beatsPeeled_ = 0;
      peel_ = peelTarget_ = 0.0f;
      sincePop_ = 0.0f;
    }
  }
  easing::toward(peel_, peelTarget_, frame.dt, 0.25f);
  sincePop_ += frame.dt;
  turn_ += frame.dt * 0.25f;  // steady

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;

  // The sunburst: hot pink and violet rays, flashing brighter on the beat.
  canvas.fillScreen(TFT_BLACK);
  if (!enhanced) {
    canvas.fillScreen(fx::hsv565(0.80f, 0.8f, 0.18f));
    for (int i = 0; i < kRays; ++i) {
      const float a0 = turn_ + kTwoPi * i / kRays;
      const float a1 = a0 + kTwoPi / kRays;
      const bool pink = (i % 2) == 0;
      const uint16_t c = pink ? fx::hsv565(0.92f, 0.85f, 0.50f + 0.25f * pulse) : fx::hsv565(0.78f, 0.8f, 0.32f + 0.12f * pulse);
      canvas.fillTriangle(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(cx + 1.5f * R * std::cos(a0)),
                          static_cast<int>(cy + 1.5f * R * std::sin(a0)), static_cast<int>(cx + 1.5f * R * std::cos(a1)),
                          static_cast<int>(cy + 1.5f * R * std::sin(a1)), c);
    }
    canvas.fillSmoothCircle(cx, cy, R * 0.55f, fx::hsv565(0.85f, 0.6f, 0.30f + 0.1f * pulse));

  }

  // The banana: it sways on its own, and squashes and bounces on the beat.
  // A fresh one pops in from small.
  const float pop = 0.55f + 0.45f * easing::fade(sincePop_, 0.35f);
  const float sway = R * 0.05f * std::sin(t * 2.2f);
  const float halfH = R * 0.58f * pop * (1.0f - 0.06f * pulse);
  const float halfW = R * 0.17f * pop * (1.0f + 0.10f * pulse);
  const float bend = R * 0.20f * pop;
  const float midY = cy + R * 0.04f - R * 0.04f * pulse;
  const float peelLine = -1.0f + 0.95f * peel_;  // in units of halfH from the middle; above it is bare fruit

  // Drawn a row at a time: a crescent with both ends curving right.
  int top = static_cast<int>(midY - halfH);
  int bottom = static_cast<int>(midY + halfH);
  float peelX = cx, peelY = midY + peelLine * halfH, peelHalf = halfW;
  for (int row = top; row <= bottom; ++row) {
    const float v = (row + 0.5f - midY) / halfH;
    const float k = 1.0f - v * v;
    if (k <= 0.0f) continue;
    const float half = halfW * std::pow(k, 0.6f);
    const float x = cx + sway + bend * (v * v - 0.35f);
    if (v < peelLine) {
      const float h = half * 0.8f;  // the fruit, narrower than its peel
      canvas.drawFastHLine(static_cast<int>(x - h), row, static_cast<int>(2.0f * h) + 1, colour(kFruit));
      continue;
    }
    if (std::fabs(v - peelLine) < 0.02f) {
      peelX = x;
      peelHalf = half;
    }
    const uint16_t body = v > 0.9f ? fx::hsv565(0.08f, 0.85f, 0.45f) : colour(kPeel, 0.0f);
    canvas.drawFastHLine(static_cast<int>(x - half - 2.0f), row, static_cast<int>(2.0f * half) + 4, colour(kPeelEdge));
    canvas.drawFastHLine(static_cast<int>(x - half), row, static_cast<int>(2.0f * half) + 1, body);
    if (enhanced) {
      for (int panel = 0; panel < 12; ++panel) {
        const float p = panel / 12.f;
        const float brightness = .62f + .36f * std::sin(shapes::kPi * p);
        const float shine = (.65f + .35f * std::sin(v * 8.f + 1.f)) * .045f;
        canvas.drawFastHLine(static_cast<int>(x - half + 2.f * half * p), row,
                             static_cast<int>(half / 6.f) + 1,
                             fx::hsv565(.10f + .046f * brightness, .95f - .15f * shine,
                                        (brightness + shine) * (v > .91f ? .49f : 1.f)));
      }
    }
    // A soft highlight down its left side.
    canvas.drawFastHLine(static_cast<int>(x - half * 0.65f), row, static_cast<int>(half * 0.3f) + 1,
                         fx::hsv565(0.15f, 0.45f, 1.0f));
  }
  // The stem, until the peeling starts.
  if (peel_ < 0.03f) {
    const float x = cx + sway + bend * (1.0f - 0.35f);
    canvas.fillRoundRect(static_cast<int>(x - halfW * 0.22f), static_cast<int>(midY - halfH - R * 0.07f),
                         static_cast<int>(halfW * 0.44f), static_cast<int>(R * 0.10f), 3, fx::hsv565(0.08f, 0.8f, 0.45f));
  }
  // The peel's strips flop open from the peel line: two to the sides behind,
  // one hanging in front.
  if (peel_ > 0.02f) {
    const float len = halfH * 0.95f * peel_;  // as long as the part peeled
    const float wide = peelHalf * 1.1f;
    // Just started, the strips stand up; as the peeling goes on they flop
    // outward and hang down.
    const float flop = 0.5f + 2.1f * peel_;
    for (int side = -1; side <= 1; side += 2) {
      const float a = -kPi * 0.5f + side * flop;
      shapes::fillPetal(canvas, peelX + side * peelHalf * 0.6f, peelY, a, len, wide, colour(kPeelEdge), 1.2f, 0.6f);
      shapes::fillPetal(canvas, peelX + side * peelHalf * 0.6f, peelY, a, len * 0.94f, wide * 0.78f, colour(kPeel), 1.2f,
                        0.6f);
    }
    const float front = -kPi * 0.5f + 0.25f + 2.6f * peel_;  // the front strip flops forward and down
    if (peel_ > 0.25f) {
      shapes::fillPetal(canvas, peelX, peelY, front, len * 0.85f, wide * 0.9f, colour(kPeelEdge), 1.2f, 0.6f);
      shapes::fillPetal(canvas, peelX, peelY, front, len * 0.8f, wide * 0.7f, colour(kPeel), 1.2f, 0.6f);
    }
  }

  if (enhanced) {
    const float faceX = cx + sway - .35f * bend;
    const float faceY = midY + .18f * halfH;
    const bool blink = std::fmod(t, 4.37f) < .15f;
    for (int side : {-1, 1}) {
      const float x = faceX + side * halfW * .36f;
      canvas.fillEllipse(x, faceY, 4.f * pop, blink ? 1.f : 6.f * pop, fx::hsv565(.10f, .80f, .20f));
      if (!blink) canvas.fillSmoothCircle(x - 1.f, faceY - 2.f, 1.35f * pop, TFT_WHITE);
    }
    canvas.drawWideLine(faceX - 5.f, faceY + 12.f, faceX, faceY + 14.f + 2.f * pulse, 1.7f,
                        fx::hsv565(.11f, .82f, .21f));
    canvas.drawWideLine(faceX, faceY + 14.f + 2.f * pulse, faceX + 5.f, faceY + 12.f, 1.7f,
                        fx::hsv565(.11f, .82f, .21f));
  }

  // Sparkles round it with the highs.
  const int sparkles = static_cast<int>(beat_.high() * 10.0f);
  for (int i = 0; i < sparkles; ++i) {
    const float a = kTwoPi * i / 10.0f + t * 0.4f;
    const float d = R * (0.62f + 0.1f * std::sin(t * 3.0f + i));
    canvas.fillSmoothCircle(cx + d * std::cos(a), cy + d * std::sin(a), 2.0f, TFT_WHITE);
  }
}
