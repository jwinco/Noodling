// The Santa Rampage show added in update 20: "Ho Ho Ho's".
#include <cmath>

#include "patterns/easing.h"
#include "patterns/rampage/RampageShows.h"
#include "patterns/rampage/xmas.h"

using namespace xmas;

namespace {
constexpr int kBeatsPerCard = 4;
}  // namespace

void HoHoPattern::start() {
  flip_ = 1.0f;
  card_ = 0;
  arms_ = 0.0f;
  sway_ = 0.0f;
  flop_ = 0.0f;
}

void HoHoPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const int card = static_cast<int>((ticks_ / kBeatsPerCard) % 2);
  if (card != card_) {
    card_ = card;
    flip_ = 0.0f;
  }
  flip_ += frame.dt / 0.25f;
  if (flip_ > 1.0f) flip_ = 1.0f;

  c.fillScreen(TFT_BLACK);
  // A few flakes drifting down, brighter on the beat.
  snow(c, 26, time_, 0.35f, 0.35f + 0.45f * p, 0.8f);

  if (card_ == 0) {
    drawWords(c, p);
  } else {
    drawSanta(c, p, frame.dt);
  }

  // The flip: a burst of gold stars out from the middle.
  if (flip_ < 1.0f) {
    const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
    for (int i = 0; i < 14; ++i) {
      const float a = kTwoPi * i / 14 + rnd(i + ticks_);
      const float r = R * (0.15f + 0.75f * flip_);
      snowflake(c, cx + r * std::cos(a), cy + r * std::sin(a), R * 0.05f * (1.0f - flip_) + 2.0f, a, gold(1.0f - flip_));
    }
  }
}

// The words, the three HOs taking turns to jump, all three on the fourth beat.
void HoHoPattern::drawWords(M5Canvas& c, float p) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const float in = flip_ * flip_ * (3.0f - 2.0f * flip_);
  const float grow = 0.6f + 0.4f * in;

  word(c, "I DO IT", cx, cy - R * 0.5f, grow * R / 233.0f, white(0.9f), &fonts::FreeSansBold18pt7b);
  word(c, "FOR MY", cx, cy - R * 0.28f, grow * R / 233.0f, white(0.9f), &fonts::FreeSansBold18pt7b);

  const char* hos[3] = {"HO", "HO", "HO'S"};
  const uint16_t colours[3] = {red(1.0f), green(1.0f), red(1.0f)};
  const int beat = static_cast<int>(ticks_ % kBeatsPerCard);  // 0, 1, 2, then 3: all of them
  const float scale = grow * 1.3f * R / 233.0f;
  c.setFont(&fonts::FreeSansBold24pt7b);
  c.setTextSize(scale);
  const float gap = R * 0.07f;
  float widths[3];
  float total = 2 * gap;
  for (int i = 0; i < 3; ++i) {
    widths[i] = static_cast<float>(c.textWidth(hos[i]));
    total += widths[i];
  }
  c.setTextSize(1);
  float x = cx - total * 0.5f;
  for (int i = 0; i < 3; ++i) {
    const bool jumping = beat == 3 || beat == i;
    const float hop = jumping ? p : 0.0f;
    const float swell = beat == 3 ? 0.08f : 0.25f;  // all three at once grow less, so they don't touch
    const float y = cy + R * 0.08f - R * 0.14f * hop;
    const float mid = x + widths[i] * 0.5f;
    loudWord(c, hos[i], mid, y, scale * (1.0f + swell * hop), jumping ? white() : colours[i],
             jumping ? colours[i] : TFT_BLACK);
    x += widths[i] + gap;
  }
  // A heart and a wink underneath, pulsing.
  heart(c, cx, cy + R * 0.52f, R * (0.16f + 0.06f * p), hsv(0.97f, 0.8f, 0.6f + 0.4f * p));
}

// Santa in shades, dancing. The arms swap between raise-the-roof and down on
// alternate beats, a knee comes up on each beat, and the hips sway in time.
void HoHoPattern::drawSanta(M5Canvas& c, float p, float dt) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const float in = flip_ * flip_ * (3.0f - 2.0f * flip_);
  const float k = R * (0.6f + 0.4f * in);  // his size, popping in after a flip

  // Sway one way per beat, following the music's phase; in silence, on time.
  const bool music = sinceBeat_ < 2.0f;
  const float phase = music ? (static_cast<float>(ticks_ % 2) + beat_.phase()) * 0.5f : time_ * 0.8f;
  const float target = std::sin(kTwoPi * phase);
  sway_ += (target - sway_) * (1.0f - std::exp(-dt / 0.06f));
  flop_ += (sway_ - flop_) * (1.0f - std::exp(-dt / 0.2f));
  easing::toward(arms_, ticks_ % 2 == 0 ? 1.0f : 0.0f, dt, 0.06f);
  const bool leftKnee = ticks_ % 2 == 0;

  const float bounce = -k * 0.05f * p;
  const float hipX = cx + k * 0.1f * sway_;
  const float bodyY = cy + k * 0.12f + bounce;
  const float headX = cx - k * 0.04f * sway_;
  const float headY = cy - k * 0.36f + bounce;

  // A glow on the floor under him, in the beat's colour.
  const float hue = 0.72f + 0.04f * static_cast<float>(ticks_ % 8);  // violet to pink
  c.fillEllipse(px(cx), px(cy + k * 0.86f), px(k * (0.45f + 0.1f * p)), px(k * 0.07f), hsv(hue, 0.8f, 0.25f + 0.35f * p));

  // Legs and boots.
  for (int side = -1; side <= 1; side += 2) {
    const bool lifted = (side < 0) == leftKnee;
    const float hx = hipX + side * k * 0.14f, hy = bodyY + k * 0.22f;
    const float lift = lifted ? p : 0.0f;
    const float kx = hx + side * k * (0.06f + 0.1f * lift), ky = hy + k * (0.24f - 0.14f * lift);
    const float fx = hx + side * k * 0.08f, fy = hy + k * (0.5f - 0.2f * lift);
    c.drawWideLine(hx, hy, kx, ky, k * 0.13f, red(0.85f));
    c.drawWideLine(kx, ky, fx, fy, k * 0.12f, red(0.85f));
    c.fillRoundRect(px(fx - k * 0.09f + side * k * 0.03f), px(fy - k * 0.04f), px(k * 0.2f), px(k * 0.1f), px(k * 0.04f),
                    white(0.12f));
    c.drawFastHLine(px(fx - k * 0.08f + side * k * 0.03f), px(fy - k * 0.04f), px(k * 0.16f), white(0.4f));
  }

  // Arms, behind the belly: shoulders to hands, raised or down and out.
  for (int side = -1; side <= 1; side += 2) {
    const float sx = hipX + side * k * 0.27f, sy = bodyY - k * 0.2f;
    const float up = arms_;
    const float ex = sx + side * k * (0.2f - 0.05f * up), ey = sy + k * (0.12f - 0.28f * up);
    const float hx = sx + side * k * (0.34f - 0.12f * up), hy = sy + k * (0.3f - 0.62f * up) + bounce;
    c.drawWideLine(sx, sy, ex, ey, k * 0.12f, red(0.95f));
    c.drawWideLine(ex, ey, hx, hy, k * 0.11f, red(0.95f));
    c.fillCircle(px(hx), px(hy), px(k * 0.075f), white(0.95f));  // gloves
  }

  // The belly, its fur trim, belt and buckle.
  c.fillEllipse(px(hipX), px(bodyY), px(k * 0.33f), px(k * 0.3f), red(1.0f));
  c.fillRect(px(hipX - k * 0.04f), px(bodyY - k * 0.3f), px(k * 0.08f), px(k * 0.56f), white(0.9f));
  c.fillRect(px(hipX - k * 0.32f), px(bodyY + k * 0.02f), px(k * 0.64f), px(k * 0.09f), white(0.08f));
  c.drawRect(px(hipX - k * 0.07f), px(bodyY + k * 0.01f), px(k * 0.14f), px(k * 0.11f), gold(0.6f + 0.4f * p));
  c.drawRect(px(hipX - k * 0.06f), px(bodyY + k * 0.02f), px(k * 0.12f), px(k * 0.09f), gold(0.6f + 0.4f * p));

  // Head: face, beard, moustache, and shades that catch the light on the beat.
  c.fillCircle(px(headX), px(headY), px(k * 0.15f), hsv(0.06f, 0.4f, 0.95f));
  c.fillEllipse(px(headX), px(headY + k * 0.13f), px(k * 0.19f), px(k * 0.15f), white(0.95f));
  c.fillCircle(px(headX - k * 0.12f), px(headY + k * 0.04f), px(k * 0.08f), white(0.95f));
  c.fillCircle(px(headX + k * 0.12f), px(headY + k * 0.04f), px(k * 0.08f), white(0.95f));
  c.fillEllipse(px(headX), px(headY + k * 0.055f), px(k * 0.1f), px(k * 0.035f), white(1.0f));
  c.fillCircle(px(headX), px(headY + k * 0.02f), px(k * 0.03f), hsv(0.99f, 0.7f, 0.9f));  // nose
  const uint16_t lens = p > 0.4f ? hsv(hue + 0.5f, 0.7f, 0.9f * p) : white(0.05f);
  c.fillRoundRect(px(headX - k * 0.14f), px(headY - k * 0.05f), px(k * 0.12f), px(k * 0.07f), px(k * 0.02f), lens);
  c.fillRoundRect(px(headX + k * 0.02f), px(headY - k * 0.05f), px(k * 0.12f), px(k * 0.07f), px(k * 0.02f), lens);
  c.drawFastHLine(px(headX - k * 0.03f), px(headY - k * 0.035f), px(k * 0.06f), white(0.2f));

  // Hat: a red cone whose tip flops after the sway, white band, bobble.
  const float brimY = headY - k * 0.1f;
  const float tipX = headX + k * (0.2f + 0.18f * flop_), tipY = brimY - k * (0.3f - 0.05f * flop_ * flop_);
  c.fillTriangle(px(headX - k * 0.16f), px(brimY), px(headX + k * 0.16f), px(brimY), px(tipX), px(tipY), red(1.0f));
  c.fillRoundRect(px(headX - k * 0.19f), px(brimY - k * 0.05f), px(k * 0.38f), px(k * 0.09f), px(k * 0.04f), white(0.95f));
  c.fillCircle(px(tipX), px(tipY), px(k * (0.06f + 0.02f * p)), white(1.0f));

  // "HO!" popping out beside him on each beat.
  if (p > 0.3f) {
    const float side = leftKnee ? -1.0f : 1.0f;
    loudWord(c, "HO!", cx + side * R * 0.58f, cy - R * 0.45f, (0.5f + 0.35f * p) * R / 233.0f, gold(), TFT_BLACK);
  }
}
