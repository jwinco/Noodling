// The Santa Rampage show added in update 20: "Ho Ho Ho's".
#include <cmath>

#include "patterns/easing.h"
#include "patterns/rampage/RampageShows.h"
#include "patterns/rampage/xmas.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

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
    drawSanta(c, p, frame.dt, frame.galleryVariant);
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
void HoHoPattern::drawSanta(M5Canvas& c, float p, float dt, bool enhanced) {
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

#ifndef TOTEM_VISUALIZERS_ONLY
  if (enhanced) {
    gpt::art::draw(c, gpt::art::santaHead, {headX, headY - k * .036f}, {k * .63f, k * .68f},
                   .13f * flop_, hsv(hue, .47f, .74f), .05f + .08f * p);
  } else
#else
  (void)enhanced;
#endif
  {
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

  }

  // "HO!" popping out beside him on each beat.
  if (p > 0.3f) {
    const float side = leftKnee ? -1.0f : 1.0f;
    loudWord(c, "HO!", cx + side * R * 0.58f, cy - R * 0.45f, (0.5f + 0.35f * p) * R / 233.0f, gold(), TFT_BLACK);
  }
}

// ------------------------------------------------------------ leg lamp ---

namespace {

constexpr float kLampTwoPi = 6.28318531f;

// The leg's half-width along its length, 0 at the top of the thigh to 1 at
// the ankle, in leg lengths.
constexpr int kProfile = 9;
const float kProfileV[kProfile] = {0.0f, 0.15f, 0.3f, 0.45f, 0.52f, 0.62f, 0.75f, 0.88f, 0.97f};
const float kProfileW[kProfile] = {0.115f, 0.105f, 0.09f, 0.058f, 0.06f, 0.068f, 0.055f, 0.035f, 0.03f};

float halfWidth(float v) {
  if (v <= 0.0f) return kProfileW[0];
  for (int i = 1; i < kProfile; ++i) {
    if (v <= kProfileV[i]) {
      const float f = (v - kProfileV[i - 1]) / (kProfileV[i] - kProfileV[i - 1]);
      return kProfileW[i - 1] + f * (kProfileW[i] - kProfileW[i - 1]);
    }
  }
  return kProfileW[kProfile - 1];
}

// A point on the leg: `u` across and `v` along, in leg lengths, from the top
// of the thigh at (x, y), the leg pointing `angle` radians round from
// straight down (positive swings its foot to the left).
struct LegFrame {
  float x, y, L, dx, dy, nx, ny;
  LegFrame(float x0, float y0, float len, float angle)
      : x(x0), y(y0), L(len), dx(-std::sin(angle)), dy(std::cos(angle)), nx(std::cos(angle)), ny(std::sin(angle)) {}
  float px_(float u, float v) const { return x + L * (u * nx + v * dx); }
  float py_(float u, float v) const { return y + L * (u * ny + v * dy); }
};

void drawLeg(M5Canvas& c, const LegFrame& f, float glow, bool net) {
  const uint16_t skin = hsv(0.06f, 0.42f, 0.75f + 0.25f * glow);
  for (int i = 1; i < kProfile; ++i) {
    const float v0 = kProfileV[i - 1], v1 = kProfileV[i], w0 = kProfileW[i - 1], w1 = kProfileW[i];
    const int ax = px(f.px_(-w0, v0)), ay = px(f.py_(-w0, v0)), bx = px(f.px_(w0, v0)), by = px(f.py_(w0, v0));
    const int cx = px(f.px_(w1, v1)), cy = px(f.py_(w1, v1)), dx = px(f.px_(-w1, v1)), dy = px(f.py_(-w1, v1));
    c.fillTriangle(ax, ay, bx, by, cx, cy, skin);
    c.fillTriangle(ax, ay, cx, cy, dx, dy, skin);
  }
  c.fillCircle(px(f.px_(0.0f, 0.0f)), px(f.py_(0.0f, 0.0f)), px(f.L * 0.115f), skin);  // the hip under the shade
  if (net) {
    // Fishnet: two families of diagonal threads, drawn where they lie on the leg.
    const uint16_t thread = hsv(0.0f, 0.0f, 0.12f);
    constexpr float kStep = 0.045f, kSeg = 0.06f;
    for (int family = -1; family <= 1; family += 2) {
      for (float k = -1.2f; k < 1.2f; k += kStep) {
        for (float v = 0.0f; v < 0.97f; v += kSeg) {
          const float v2 = v + kSeg;
          const float u1 = family * (v - k), u2 = family * (v2 - k);
          if (std::fabs(u1) < halfWidth(v) && std::fabs(u2) < halfWidth(v2)) {
            c.drawLine(px(f.px_(u1, v)), px(f.py_(u1, v)), px(f.px_(u2, v2)), px(f.py_(u2, v2)), thread);
          }
        }
      }
    }
  }
  // A black patent heel, with a shine so it shows on black.
  const uint16_t shoe = hsv(0.0f, 0.0f, 0.16f);
  const float pts[5][2] = {{-0.036f, 0.94f}, {0.036f, 0.94f}, {0.2f, 1.06f}, {0.17f, 1.095f}, {-0.045f, 1.03f}};
  for (int i = 1; i < 4; ++i) {
    c.fillTriangle(px(f.px_(pts[0][0], pts[0][1])), px(f.py_(pts[0][0], pts[0][1])), px(f.px_(pts[i][0], pts[i][1])),
                   px(f.py_(pts[i][0], pts[i][1])), px(f.px_(pts[i + 1][0], pts[i + 1][1])),
                   px(f.py_(pts[i + 1][0], pts[i + 1][1])), shoe);
  }
  c.drawWideLine(f.px_(-0.035f, 1.02f), f.py_(-0.035f, 1.02f), f.px_(-0.03f, 1.13f), f.py_(-0.03f, 1.13f),
                 f.L * 0.016f + 1.0f, shoe);
  c.drawWideLine(f.px_(0.02f, 0.97f), f.py_(0.02f, 0.97f), f.px_(0.16f, 1.055f), f.py_(0.16f, 1.055f), 1.5f,
                 white(0.55f + 0.4f * glow));
}

// The shade: a cream trapezoid lit from inside, its fringe swinging.
void drawShade(M5Canvas& c, float x, float y, float s, float glow, float swing) {
  const float top = s * 0.18f, bottom = s * 0.36f, h = s * 0.3f;
  // The bulb's light spilling out above.
  for (int i = 4; i >= 1; --i) {
    c.fillEllipse(px(x), px(y), px(top * (1.0f + 0.5f * i * (0.6f + 0.4f * glow))), px(s * 0.05f * i),
                  hsv(0.1f, 0.7f, (0.1f + 0.15f * glow) * (5 - i) / 4.0f));
  }
  const uint16_t cream = hsv(0.11f, 0.45f + 0.15f * glow, 0.8f + 0.2f * glow);
  c.fillTriangle(px(x - top), px(y), px(x + top), px(y), px(x + bottom), px(y + h), cream);
  c.fillTriangle(px(x - top), px(y), px(x + bottom), px(y + h), px(x - bottom), px(y + h), cream);
  c.drawWideLine(x - top, y, x + top, y, 2.0f, gold(0.8f));
  c.drawWideLine(x - bottom, y + h, x + bottom, y + h, 2.5f, gold(0.8f));
  // Fringe.
  const int strands = 22;
  for (int i = 0; i <= strands; ++i) {
    const float fx = x - bottom + 2.0f * bottom * i / strands;
    const float len = s * (0.09f + 0.015f * std::sin(i * 1.7f));
    c.drawWideLine(fx, y + h, fx + swing * s * 0.06f, y + h + len, 1.5f, hsv(0.08f, 0.85f, 0.55f + 0.3f * glow));
  }
}

}  // namespace

void LegLampPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  c.fillScreen(TFT_BLACK);
  const bool line = ticks_ % 16 >= 8;  // the kickline, half of every sixteen beats
  const float sway = std::sin(kLampTwoPi * (sinceBeat_ < 2.0f ? (ticks_ % 2 + beat_.phase()) * 0.5f : time_ * 0.4f));

  if (!line) {
    // One lamp, standing on its heel on a little gold base, the shade swaying.
    const float baseX = cx, baseY = cy + R * 0.78f;
    const float shadeX = cx + R * 0.06f * sway, shadeY = cy - R * 0.72f;
    const float hipY = shadeY + R * 0.26f;
    const float angle = std::atan2(baseX - shadeX, baseY - hipY) * -1.0f;
    const float len = std::hypot(baseX - shadeX, baseY - hipY) / 1.13f;
    // Light on the floor, warm, bigger on the kick.
    c.fillEllipse(px(baseX), px(baseY + R * 0.04f), px(R * (0.3f + 0.12f * p)), px(R * 0.05f), hsv(0.1f, 0.8f, 0.15f + 0.25f * p));
    c.fillEllipse(px(baseX), px(baseY + R * 0.02f), px(R * 0.16f), px(R * 0.035f), gold(0.6f));
    if (frame.galleryVariant) {
      for (int i = 0; i < 3; ++i) {
        const float y = baseY + R * (.039f + .018f * i);
        c.drawWideLine(baseX - R * (.22f - .04f * i), y, baseX + R * (.22f - .04f * i), y,
                       1.2f, gold(.23f + .19f * p));
      }
    }
    drawLeg(c, LegFrame(shadeX, hipY, len, angle), p, true);
    drawShade(c, shadeX, shadeY, R * 1.1f, p, -sway);
    if (ticks_ % 16 >= 4) {
      loudWord(c, "MAJOR", cx - R * 0.5f, cy + R * 0.2f, (0.45f + 0.1f * p) * R / 233.0f, gold(), TFT_BLACK);
      loudWord(c, "AWARD", cx + R * 0.5f, cy + R * 0.2f, (0.45f + 0.1f * p) * R / 233.0f, gold(), TFT_BLACK);
    }
    return;
  }

  // The kickline: four lamps in a row, shades for skirts, each standing on
  // one leg and kicking the other on alternate beats, left then right.
  if (tick_) {
    for (int d = 0; d < 4; ++d) {
      if ((ticks_ + d) % 2 == 0) kick_[d] = 1.0f;
    }
  }
  for (float& k : kick_) k *= std::exp(-frame.dt / 0.22f);
  const float s = R * 0.5f;
  for (int d = 0; d < 4; ++d) {
    const float x = cx + (d - 1.5f) * R * 0.44f;
    const float shadeY = cy - R * 0.45f + R * 0.03f * std::sin(time_ * 2.0f + d);
    const float hipY = shadeY + s * 0.26f;
    const float side = ticks_ % 2 == 0 ? 1.0f : -1.0f;
    const float L = R * 0.62f;
    c.fillEllipse(px(x), px(hipY + L * 1.16f), px(s * 0.3f), px(s * 0.05f), hsv(0.1f, 0.8f, 0.1f + 0.2f * p));
    drawLeg(c, LegFrame(x - s * 0.05f, hipY, L, 0.0f), p * 0.5f, false);
    drawLeg(c, LegFrame(x + s * 0.05f, hipY, L, side * 2.4f * kick_[d]), p, true);
    drawShade(c, x, shadeY, s * 1.1f, p, -sway + side * kick_[d]);
  }
}
