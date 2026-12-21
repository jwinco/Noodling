#include "patterns/dj/TurntablePattern.h"

#include <cmath>
#include <cstdio>

#include "fx/audio.h"
#include "fx/color.h"
#include "patterns/PartyInfo.h"
#include "patterns/easing.h"
#include "patterns/fastdraw.h"
#include "patterns/glow.h"
#include "patterns/rampage/xmas.h"

using namespace xmas;

namespace {

constexpr float kTurn = 6.28318530718f;
constexpr float kSpin = kTurn * (100.0f / 3.0f) / 60.0f;  // 33 1/3 turns a minute, radians a second

// Sizes as fractions of the screen's radius.
constexpr float kPlatter = 0.78f;   // the platter's edge (strobe dots)
constexpr float kMat = 0.735f;      // the slipmat shows between record and platter rim
constexpr float kRecord = 0.70f;    // the record's edge
constexpr float kLeadIn = 0.66f;    // where the music starts
constexpr float kRunOut = 0.29f;    // where it ends
constexpr float kLabel = 0.24f;     // the paper label
constexpr float kTrackGaps[] = {0.585f, 0.505f, 0.43f, 0.355f};  // quiet bands between tracks

constexpr float kNeedleLoop = 150.0f;  // seconds for the needle to cross the side, then it starts again

inline float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }
inline float hash(uint32_t i) {
  i = (i ^ 61u) ^ (i >> 16);
  i *= 9u;
  i ^= i >> 4;
  i *= 0x27d4eb2du;
  i ^= i >> 15;
  return (i & 0xffffu) / 65535.0f;
}
// The radius a radius index stands for, as a fraction of R.
inline float uOf(int ri) { return ri / 254.0f * kPlatter; }

}  // namespace

void TurntablePattern::build(int width, int height) {
  side_ = (width + 1) / 2;
  const int rows = (height + 1) / 2;
  if (side_ > kMaxSide) side_ = kMaxSide;
  const float cx = width * 0.5f, cy = height * 0.5f, R = cx < cy ? cx : cy;
  for (int j = 0; j < rows && j < kMaxSide; ++j) {
    for (int i = 0; i < side_; ++i) {
      const float dx = i * 2 + 1.0f - cx, dy = j * 2 + 1.0f - cy;
      const float u = std::sqrt(dx * dx + dy * dy) / R;
      const int k = j * kMaxSide + i;
      radius_[k] = u >= kPlatter ? kOutside : static_cast<uint8_t>(u / kPlatter * 254.0f);
      float a = std::atan2(dy, dx) / kTurn;
      if (a < 0.0f) a += 1.0f;
      angle_[k] = static_cast<uint8_t>(static_cast<int>(a * 256.0f) & 255);
    }
  }
  builtW_ = width;
  builtH_ = height;
}

void TurntablePattern::startShow() {
  rot_ = 0.0f;
  needle_ = 0.0f;
  played_ = 0.0f;
  reference_ = -40.0f;
  for (float& l : levels_) l = 0.0f;
  baseHue_ = 0.78f;
  hue_ = hueTarget_ = baseHue_;
}

// Eight bands, against a reference that follows the loudest, so quiet and
// loud music both light them (as the Eye does).
void TurntablePattern::listen(const FrameInfo& frame) {
  float power[kBands];
  frame.audio.bands(power, kBands, 44.0f, 11300.0f);
  float loudest = -120.0f, db[kBands];
  for (int b = 0; b < kBands; ++b) {
    db[b] = fx::powerToDb(power[b]);
    if (db[b] > loudest) loudest = db[b];
  }
  easing::toward(reference_, loudest, frame.dt, loudest > reference_ ? 0.3f : 4.0f);
  for (int b = 0; b < kBands; ++b) {
    const float want = clamp01((db[b] - reference_ + 30.0f) / 30.0f);
    easing::toward(levels_[b], want, frame.dt, want > levels_[b] ? 0.03f : 0.25f);
  }
}

void TurntablePattern::drawShow(M5Canvas& c, const FrameInfo& frame) {
  if (c.width() != builtW_ || c.height() != builtH_) build(c.width(), c.height());
  listen(frame);
  const float dt = frame.dt;
  rot_ = std::fmod(rot_ + kSpin * dt, kTurn);  // steady, whatever the music does
  needle_ = std::fmod(time_ / kNeedleLoop, 1.0f);
  float energy = 0.0f;
  for (float l : levels_) energy += l;
  energy /= kBands;
  easing::toward(played_, 0.25f + 0.75f * energy, dt, 0.2f);

  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  c.fillScreen(TFT_BLACK);
  paint(c, R);
  if (scene_ == 2) {
    drawJog(c, cx, cy, R);
  } else {
    drawLabel(c, cx, cy, R);
    drawDeck(c, cx, cy, R);
    drawArm(c, cx, cy, R);
  }
}

// The record, slipmat and platter (or the jog wheel), per 2 x 2 square:
// a colour for each radius, plus a sheen for each angle that picks up on
// the grooves, plus (on the jog) brushed metal that turns.
void TurntablePattern::paint(M5Canvas& c, float R) {
  (void)R;
  auto* buffer = static_cast<uint16_t*>(c.getBuffer());
  if (buffer == nullptr) return;
  const glow::Pixels px{buffer, c.width(), c.height()};
  const float p = pulse_ * (1.0f - 0.6f * calm_);
  const float needleU = kLeadIn - needle_ * (kLeadIn - kRunOut);
  const glow::Col colour = glow::hsv(hue_, 0.85f, 1.0f);

  // Per radius: base colour, how much sheen it takes, how much brushed metal.
  glow::Col base[255];
  float sheenTake[255], brushed[255];
  for (int ri = 0; ri < 255; ++ri) {
    const float u = uOf(ri);
    glow::Col b{0.0f, 0.0f, 0.0f};
    float take = 0.0f, brush = 0.0f;
    if (scene_ == 2) {
      // The jog: a dark screen, a chrome bevel, the brushed top, a light ring.
      if (u < 0.47f) {
        b = {0.01f, 0.012f, 0.02f};
        take = 0.05f;
      } else if (u < 0.50f) {
        b = {0.28f, 0.29f, 0.31f};
        take = 1.2f;
      } else if (u < 0.715f) {
        const float groove = 0.5f + 0.5f * std::cos((u - 0.50f) * 140.0f);  // fine rings in the metal
        b = {0.10f, 0.105f, 0.115f};
        b = glow::scale(b, 0.85f + 0.3f * groove);
        take = 0.55f;
        brush = 1.0f;
      } else if (u < 0.735f) {
        b = {0.02f, 0.02f, 0.025f};
      } else {
        // The light ring round the jog, breathing with the kick.
        const float edge = 1.0f - std::fabs(u - 0.757f) / 0.022f;
        b = glow::scale(colour, clamp01(edge) * (0.35f + 0.65f * p));
        take = 0.2f;
      }
    } else if (u < kLabel) {
      // The label: printed paper (the printing is a sprite on top).
      b = scene_ == 0 ? glow::hsv(hue_, 0.55f, 0.85f) : glow::Col{0.86f, 0.84f, 0.80f};
      take = 0.12f;
    } else if (u < kRecord) {
      // Vinyl: glossy dead wax, then grooves with quiet gaps between tracks.
      bool groovy = u >= kRunOut && u <= kLeadIn;
      float gap = 0.0f;
      for (float g : kTrackGaps) gap = std::fmax(gap, 1.0f - std::fabs(u - g) / 0.006f);
      const float texture = 0.7f + 0.3f * hash(static_cast<uint32_t>(ri));
      take = groovy ? texture * (1.0f - 0.7f * clamp01(gap)) : 0.55f;
      if (u > kRecord - 0.012f) take = 1.3f;  // the rounded edge catches the light
      if (scene_ == 0) {
        b = {0.022f, 0.022f, 0.026f};
        // The grooves already played glow with the music.
        if (groovy && u > needleU) {
          const float band = levels_[static_cast<int>((u - kRunOut) / (kLeadIn - kRunOut) * (kBands - 0.01f))];
          b = glow::add(b, glow::scale(glow::hsv(hue_ + 0.08f * band, 0.9f, 1.0f),
                                       played_ * (0.04f + 0.16f * band) * texture * (1.0f - clamp01(gap))));
        }
        // The groove under the needle, and the ring each kick sends out from it.
        const float at = 1.0f - std::fabs(u - needleU) / 0.006f;
        if (at > 0.0f) b = glow::add(b, glow::scale(colour, at * (0.4f + 0.6f * p)));
        const float ringU = needleU + sinceBeat_ * 0.55f, ringIn = needleU - sinceBeat_ * 0.35f;
        const float fade = clamp01(1.0f - sinceBeat_ / 0.7f);
        const float ring = std::fmax(1.0f - std::fabs(u - ringU) / 0.014f, 1.0f - std::fabs(u - ringIn) / 0.010f);
        if (ring > 0.0f && fade > 0.0f) b = glow::add(b, glow::scale(colour, ring * fade * 0.9f));
      } else {
        // See-through coloured vinyl, lit from below, its grooves in bands
        // from the bass at the middle to the highs at the edge.
        b = glow::hsv(hue_, 0.9f, 0.10f + 0.18f * p);
        if (groovy) {
          const float f = (u - kRunOut) / (kLeadIn - kRunOut);
          const int bi = static_cast<int>(f * (kBands - 0.01f));
          const float l = levels_[bi];
          b = glow::add(b, glow::scale(glow::hsv(hue_ + 0.05f * bi, 0.8f, 1.0f), (0.05f + 0.45f * l * l) * texture *
                                                                                    (1.0f - 0.8f * clamp01(gap))));
        } else {
          b = glow::scale(b, 1.4f);
        }
      }
    } else if (u < kMat) {
      b = {0.012f, 0.012f, 0.014f};  // the felt slipmat
    } else {
      // The platter's rim: brushed aluminium.
      b = {0.16f, 0.165f, 0.175f};
      take = 0.9f;
      brush = 0.6f;
    }
    base[ri] = b;
    sheenTake[ri] = take;
    brushed[ri] = brush;
  }

  // Per angle: two lights over the deck, a white one top left and the
  // show's colour bottom right, each making the bow-tie shine that a
  // record's grooves give, brighter on the kick.
  glow::Col sheen[256];
  float metal[256];
  const glow::Col stage = glow::hsv(hue_ + 0.12f, 0.75f, 1.0f);
  for (int a = 0; a < 256; ++a) {
    const float th = a / 256.0f * kTurn;
    const float w = std::pow(std::fabs(std::cos(th + 0.70f)), 7.0f);
    const float s = std::pow(std::fabs(std::cos(th - 0.55f)), 9.0f);
    sheen[a] = glow::add(glow::scale({1.0f, 1.0f, 1.0f}, w * (0.16f + 0.10f * p)), glow::scale(stage, s * (0.10f + 0.35f * p)));
    metal[a] = 0.06f * hash(static_cast<uint32_t>(a) * 7u + 3u);
  }
  const int turn = static_cast<int>(rot_ / kTurn * 256.0f);

  const int w = c.width(), h = c.height();
  for (int j = 0; j * 2 < h && j < kMaxSide; ++j) {
    const uint8_t* rr = &radius_[j * kMaxSide];
    const uint8_t* aa = &angle_[j * kMaxSide];
    for (int i = 0; i < side_ && i * 2 < w; ++i) {
      const int ri = rr[i];
      if (ri == kOutside) continue;
      const int a = aa[i];
      glow::Col col = glow::add(base[ri], glow::scale(sheen[a], sheenTake[ri]));
      if (brushed[ri] > 0.0f) {
        const float m = metal[(a - turn) & 255] * brushed[ri];
        col = glow::add(col, {m, m, m});
      }
      px.square(i * 2, j * 2, col);
    }
  }
}

// The paper label's printing, turning with the record.
void TurntablePattern::drawLabel(M5Canvas& c, float cx, float cy, float R) {
  const int size = static_cast<int>(R * kLabel * 2.0f) & ~1;
  if (label_.getBuffer() == nullptr || labelSize_ != size) {
    label_.deleteSprite();
    label_.setPsram(true);
    label_.setColorDepth(16);
    if (label_.createSprite(size, size) == nullptr) return;
    labelSize_ = size;
    const float s = size * 0.5f;
    label_.fillScreen(label_.color888(0, 255, 0));  // stands for see-through
    const uint16_t ink = TFT_BLACK;
    label_.setTextDatum(textdatum_t::middle_center);
    label_.setTextColor(ink);
    label_.setFont(&fonts::FreeSansBold18pt7b);
    label_.drawString("DJ", px(s), px(s * 0.52f));
    label_.setFont(&fonts::FreeSans9pt7b);
    label_.drawString("33 1/3 RPM", px(s), px(s * 1.43f));
    label_.setFont(&fonts::Font0);
    label_.drawString("SIDE A", px(s * 0.42f), px(s));
    label_.drawString("STEREO", px(s * 1.58f), px(s));
#ifdef TOTEM_TAP
    label_.drawString("TAP RECORDS", px(s), px(s * 1.75f));
#else
    label_.drawString("PARTY PUCK RECORDS", px(s), px(s * 1.75f));
#endif
    label_.drawCircle(px(s), px(s), px(s * 0.93f), ink);
  }
  label_.pushRotateZoom(&c, cx, cy, rot_ * 57.2958f, 1.0f, 1.0f, label_.color888(0, 255, 0));
  // The spindle.
  fastdraw::circle(c, cx, cy, R * 0.026f, hsv(0.6f, 0.05f, 0.55f));
  fastdraw::circle(c, cx - R * 0.007f, cy - R * 0.007f, R * 0.010f, white(0.95f));
}

// Around the record: strobe dots on the platter's rim, a pitch fader,
// START, 33 and 45, and a little target light, so it reads as a DJ's deck.
void TurntablePattern::drawDeck(M5Canvas& c, float cx, float cy, float R) {
  const float p = pulse_ * (1.0f - 0.6f * calm_);
  // Strobe dots: they turn with the platter, lit orange, flaring on the kick.
  const uint16_t dot = hsv(0.05f, 0.85f, 0.45f + 0.55f * p);
  for (int k = 0; k < 72; ++k) {
    const float a = rot_ + k * kTurn / 72.0f;
    fastdraw::circle(c, cx + R * 0.758f * std::cos(a), cy + R * 0.758f * std::sin(a), R * 0.0085f, dot);
  }
  // The pitch fader on the right.
  const float fx = cx + R * 0.875f, top = cy - R * 0.06f, bottom = cy + R * 0.40f;
  c.fillRoundRect(px(fx - R * 0.012f), px(top), px(R * 0.024f), px(bottom - top), 3, hsv(0.0f, 0.0f, 0.08f));
  for (int k = 0; k <= 8; ++k) {
    const float y = top + (bottom - top) * k / 8.0f;
    c.drawFastHLine(px(fx + R * 0.022f), px(y), px(R * (k == 4 ? 0.035f : 0.02f)), white(k == 4 ? 0.7f : 0.35f));
  }
  const float knob = top + (bottom - top) * (0.5f + 0.04f * std::sin(time_ * 0.3f));
  c.fillRoundRect(px(fx - R * 0.045f), px(knob - R * 0.022f), px(R * 0.09f), px(R * 0.044f), 3, white(0.75f));
  c.drawFastHLine(px(fx - R * 0.04f), px(knob), px(R * 0.08f), TFT_BLACK);
  fastdraw::circle(c, fx - R * 0.06f, cy + R * 0.17f, R * 0.010f, hsv(0.33f, 0.9f, 0.5f + 0.5f * p));
  // START / STOP, with 33 and 45 beside it.
  const float bx = cx - R * 0.69f, by = cy + R * 0.50f;
  c.fillRoundRect(px(bx - R * 0.10f), px(by - R * 0.045f), px(R * 0.20f), px(R * 0.09f), 5, hsv(0.0f, 0.0f, 0.22f));
  c.drawRoundRect(px(bx - R * 0.10f), px(by - R * 0.045f), px(R * 0.20f), px(R * 0.09f), 5, white(0.5f));
  c.setFont(&fonts::Font0);
  c.setTextSize(1);
  c.setTextDatum(textdatum_t::middle_center);
  c.setTextColor(white(0.85f));
  c.drawString("START", px(bx), px(by));
  const float sx = cx - R * 0.40f, sy = cy + R * 0.76f;
  for (int k = 0; k < 2; ++k) {
    const float x = sx + k * R * 0.13f;
    c.fillRoundRect(px(x - R * 0.05f), px(sy - R * 0.03f), px(R * 0.10f), px(R * 0.06f), 4, hsv(0.0f, 0.0f, 0.18f));
    c.setTextColor(white(0.8f));
    c.drawString(k == 0 ? "33" : "45", px(x), px(sy));
    fastdraw::circle(c, x, sy - R * 0.055f, R * 0.010f, k == 0 ? hsv(0.05f, 0.9f, 0.6f + 0.4f * p) : white(0.12f));
  }
  // The target light, top left, lit.
  const float lx = cx - R * 0.64f, ly = cy - R * 0.50f;
  fastdraw::circle(c, lx, ly, R * 0.045f, hsv(0.0f, 0.0f, 0.2f));
  fastdraw::circle(c, lx, ly, R * 0.026f, hsv(0.12f, 0.3f, 0.7f + 0.3f * p));
}

// The tone arm: base, counterweight, the arm and its headshell, the needle
// in the groove, working inward across the side.
void TurntablePattern::drawArm(M5Canvas& c, float cx, float cy, float R) {
  const float p = pulse_ * (1.0f - 0.6f * calm_);
  const float pxv = cx + R * 0.58f, pyv = cy - R * 0.52f;  // the pivot, top right
  const float d = std::sqrt((pxv - cx) * (pxv - cx) + (pyv - cy) * (pyv - cy));
  const float L = R * 0.70f;                                    // pivot to needle
  const float rn = R * (kLeadIn - needle_ * (kLeadIn - kRunOut));  // the needle's radius on the record
  float cosA = (d * d + rn * rn - L * L) / (2.0f * d * rn);
  cosA = cosA < -1.0f ? -1.0f : (cosA > 1.0f ? 1.0f : cosA);
  const float th = std::atan2(pyv - cy, pxv - cx) + std::acos(cosA);
  const float nx = cx + rn * std::cos(th), ny = cy + rn * std::sin(th);
  const float ax = nx - pxv, ay = ny - pyv, al = std::sqrt(ax * ax + ay * ay);
  const float ux = ax / al, uy = ay / al;

  // The base and its ring.
  fastdraw::circle(c, pxv, pyv, R * 0.095f, hsv(0.0f, 0.0f, 0.10f));
  fastdraw::circle(c, pxv, pyv, R * 0.075f, hsv(0.6f, 0.04f, 0.40f));
  fastdraw::circle(c, pxv, pyv, R * 0.060f, hsv(0.0f, 0.0f, 0.14f));
  // The counterweight, behind the pivot.
  const float wx = pxv - ux * R * 0.11f, wy = pyv - uy * R * 0.11f;
  fastdraw::wideLine(c, pxv, pyv, wx, wy, R * 0.022f, hsv(0.6f, 0.04f, 0.55f));
  fastdraw::wideLine(c, wx + ux * R * 0.01f, wy + uy * R * 0.01f, wx - ux * R * 0.05f, wy - uy * R * 0.05f, R * 0.07f,
                     hsv(0.0f, 0.0f, 0.16f));
  for (int k = 0; k < 3; ++k) {
    const float t = -0.03f + k * 0.02f;
    const float rx = wx + ux * R * t, ry = wy + uy * R * t;
    fastdraw::wideLine(c, rx - uy * R * 0.035f, ry + ux * R * 0.035f, rx + uy * R * 0.035f, ry - ux * R * 0.035f, 1.5f,
                       white(0.35f));
  }
  // The arm: a silver tube with a highlight along it.
  const float ex = nx - ux * R * 0.06f, ey = ny - uy * R * 0.06f;
  fastdraw::wideLine(c, pxv, pyv, ex, ey, R * 0.026f, hsv(0.6f, 0.05f, 0.45f));
  fastdraw::wideLine(c, pxv - uy * 1.5f, pyv + ux * 1.5f, ex - uy * 1.5f, ey + ux * 1.5f, R * 0.008f, white(0.9f));
  fastdraw::circle(c, pxv, pyv, R * 0.03f, hsv(0.6f, 0.05f, 0.65f));
  // The headshell, angled off the arm, with its finger lift and cartridge.
  const float hx = std::cos(0.38f) * ux - std::sin(0.38f) * uy, hy = std::sin(0.38f) * ux + std::cos(0.38f) * uy;
  const float sx0 = ex, sy0 = ey, sx1 = nx + hx * R * 0.03f, sy1 = ny + hy * R * 0.03f;
  fastdraw::wideLine(c, sx0, sy0, sx1, sy1, R * 0.055f, hsv(0.0f, 0.0f, 0.12f));
  fastdraw::wideLine(c, nx - hx * R * 0.012f, ny - hy * R * 0.012f, nx + hx * R * 0.02f, ny + hy * R * 0.02f, R * 0.036f,
                     hsv(hue_, 0.85f, 0.85f));
  fastdraw::wideLine(c, sx1, sy1, sx1 - hy * R * 0.06f, sy1 + hx * R * 0.06f, R * 0.012f, white(0.7f));
  // A spark where the needle meets the groove.
  fastdraw::circle(c, nx, ny, R * (0.012f + 0.018f * p), hsv(hue_, 0.4f, 0.6f + 0.4f * p));
}

// The jog wheel of a club CD deck: a turning mark on the brushed top, a
// screen with the tempo and a ring that counts the beats, PLAY and CUE.
void TurntablePattern::drawJog(M5Canvas& c, float cx, float cy, float R) {
  const float p = pulse_ * (1.0f - 0.6f * calm_);
  // The mark on the brushed top, turning with it.
  const float mx = cx + R * 0.66f * std::cos(rot_), my = cy + R * 0.66f * std::sin(rot_);
  fastdraw::circle(c, mx, my, R * 0.022f, white(0.9f));
  // The screen: a ring of 32 marks round the edge, filling through the bar.
  const float phase = (ticks_ % 4) + clamp01(sinceTick_ / std::fmax(beat_.interval(), 0.3f));
  for (int k = 0; k < 32; ++k) {
    const float a = -kTurn * 0.25f + k * kTurn / 32.0f;
    const bool lit = k < phase * 8.0f;
    const uint16_t col = lit ? hsv(hue_ + 0.02f * (k / 8), 0.85f, k % 8 == 0 ? 1.0f : 0.75f) : hsv(0.0f, 0.0f, 0.12f);
    sector(c, cx, cy, R * 0.38f, R * 0.44f, a + 0.02f, a + kTurn / 32.0f - 0.02f, col);
  }
  // The playhead, turning with the jog.
  fastdraw::wideLine(c, cx + R * 0.10f * std::cos(rot_), cy + R * 0.10f * std::sin(rot_), cx + R * 0.36f * std::cos(rot_),
                     cy + R * 0.36f * std::sin(rot_), 3.0f, white(0.85f));
  // The tempo, from the kicks.
  const float interval = beat_.interval();
  char bpm[16];
  if (sinceBeat_ < 3.0f && interval > 0.25f && interval < 1.5f) {
    std::snprintf(bpm, sizeof(bpm), "%.1f", 60.0f / interval);
  } else {
    std::snprintf(bpm, sizeof(bpm), "--.-");
  }
  c.setTextDatum(textdatum_t::middle_center);
  c.setTextSize(1);
  c.setFont(&fonts::FreeSansBold18pt7b);
  c.setTextColor(white(0.95f));
  c.drawString(bpm, px(cx), px(cy - R * 0.02f));
  c.setFont(&fonts::FreeSans9pt7b);
  c.setTextColor(hsv(hue_, 0.6f, 0.9f));
  c.drawString("BPM", px(cx), px(cy + R * 0.16f));
  const int secs = static_cast<int>(time_);
  char clock[16];
  std::snprintf(clock, sizeof(clock), "%02d:%02d", (secs / 60) % 100, secs % 60);
  c.setFont(&fonts::Font0);
  c.setTextColor(white(0.6f));
  c.drawString(clock, px(cx), px(cy + R * 0.27f));
  c.drawString("DECK 1", px(cx), px(cy - R * 0.21f));
  // PLAY (green, flashing with the kick) and CUE (orange), bottom left.
  const float playX = cx - R * 0.60f, playY = cy + R * 0.64f, cueX = cx - R * 0.80f, cueY = cy + R * 0.36f;
  fastdraw::circle(c, playX, playY, R * 0.075f, hsv(0.33f, 0.9f, 0.35f + 0.65f * p));
  fastdraw::circle(c, playX, playY, R * 0.060f, hsv(0.0f, 0.0f, 0.08f));
  c.fillTriangle(px(playX - R * 0.022f), px(playY - R * 0.028f), px(playX - R * 0.022f), px(playY + R * 0.028f),
                 px(playX + R * 0.026f), px(playY), hsv(0.33f, 0.8f, 0.9f));
  fastdraw::circle(c, cueX, cueY, R * 0.065f, hsv(0.08f, 0.95f, 0.8f));
  fastdraw::circle(c, cueX, cueY, R * 0.052f, hsv(0.0f, 0.0f, 0.08f));
  c.setTextColor(hsv(0.08f, 0.9f, 1.0f));
  c.drawString("CUE", px(cueX), px(cueY));
  // The tempo fader on the right, as on the turntable.
  const float fx = cx + R * 0.875f, top = cy - R * 0.06f, bottom = cy + R * 0.40f;
  c.fillRoundRect(px(fx - R * 0.012f), px(top), px(R * 0.024f), px(bottom - top), 3, hsv(0.0f, 0.0f, 0.08f));
  const float knob = top + (bottom - top) * 0.5f;
  c.fillRoundRect(px(fx - R * 0.045f), px(knob - R * 0.022f), px(R * 0.09f), px(R * 0.044f), 3, white(0.75f));
}
