#include "patterns/celeste/CelesteShows.h"

#include <cmath>

#include "fx/badge.h"
#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/fastdraw.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr float kTwoPi = 6.28318531f;

float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

uint16_t hsv(float h, float s, float v) { return fx::hsv565(h - std::floor(h), clamp01(s), clamp01(v)); }

float frand(uint32_t& seed) {
  seed = seed * 1664525u + 1013904223u;
  return static_cast<float>(seed >> 8) / 16777216.0f;
}

int px(float v) { return static_cast<int>(std::lround(v)); }

// A star of `points` points, outer radius ro and inner ri, its first point
// at angle a0 (radians, 0 = right, clockwise on screen).
void star(M5Canvas& c, float x, float y, float ro, float ri, int points, float a0, uint16_t colour) {
  const float step = kPi / points;
  for (int i = 0; i < points; ++i) {
    const float a = a0 + 2.0f * step * i;
    const float ox = x + ro * std::cos(a), oy = y + ro * std::sin(a);
    const float lx = x + ri * std::cos(a - step), ly = y + ri * std::sin(a - step);
    const float rx = x + ri * std::cos(a + step), ry = y + ri * std::sin(a + step);
    c.fillTriangle(px(x), px(y), px(lx), px(ly), px(ox), px(oy), colour);
    c.fillTriangle(px(x), px(y), px(ox), px(oy), px(rx), px(ry), colour);
  }
}

void text(M5Canvas& c, const lgfx::IFont* font, float size, uint16_t colour, const char* s, float x, float y) {
  c.setFont(font);
  c.setTextSize(size);
  c.setTextDatum(textdatum_t::middle_center);
  c.setTextColor(colour);
  c.drawString(s, px(x), px(y));
  c.setTextSize(1);
}

}  // namespace

// ------------------------------------------------------------ Team Celeste

void TeamCelestePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  turn_ = 0.0f;
  chase_ = 0.0f;
  hue_ = 0.85f;
  time_ = 0.0f;
}

void TeamCelestePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  time_ += dt;
  turn_ += dt * 0.025f;
  turn_ -= std::floor(turn_);
  chase_ += dt * 5.0f + (beat_.beat() ? 4.0f : 0.0f);
  static constexpr float kHues[4] = {0.86f, 0.75f, 0.50f, 0.95f};  // pink, violet, teal, rose
  easing::towardHue(hue_, kHues[(beat_.count() / 16) % 4], dt, 1.5f);
  const float p = beat_.pulse();
  const float e = beat_.energy();

  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  canvas.fillScreen(TFT_BLACK);

  // The patch: a thick rim, the dark cloth inside, a fine inner ring.
  canvas.fillArc(px(cx), px(cy), px(0.97f * R), px(0.84f * R), 0, 360, hsv(hue_, 0.75f, 0.5f + 0.25f * p));
  canvas.fillCircle(px(cx), px(cy), px(0.84f * R), hsv(hue_, 0.7f, 0.09f + 0.05f * e));
  canvas.drawCircle(px(cx), px(cy), px(0.79f * R), hsv(hue_, 0.4f, 0.45f));

  // Twinkles on the cloth; some catch the kick.
  uint32_t seed = 99;
  for (int i = 0; i < 18; ++i) {
    const float a = frand(seed) * kTwoPi, r = (0.3f + 0.45f * frand(seed)) * R;
    const float tw = 0.5f + 0.5f * std::sin(time_ * (1.5f + i * 0.17f) + i * 2.1f);
    const float v = 0.25f * tw + (i % 3 == 0 ? 0.75f * p : 0.0f);
    if (v > 0.08f) fastdraw::circle(canvas, cx + r * std::cos(a), cy + r * std::sin(a), 1.0f + 2.5f * v, hsv(hue_ + 0.1f, 0.3f, v));
  }

  // Rays burst behind the star on the beat.
  const float sx = cx, sy = cy - 0.14f * R;
  if (p > 0.03f) {
    for (int i = 0; i < 16; ++i) {
      const float a = turn_ * kTwoPi + i * kTwoPi / 16.0f;
      const float r1 = (0.48f + 0.28f * p) * R;
      fastdraw::wideLine(canvas, sx + 0.25f * R * std::cos(a), sy + 0.25f * R * std::sin(a), sx + r1 * std::cos(a),
                         sy + r1 * std::sin(a), 5.0f, hsv(hue_ + 0.08f, 0.35f, 0.9f * p));
    }
  }

  // The gold star, swelling on the beat, swaying gently.
  const float grow = 1.0f + 0.08f * p;
  const float a0 = -kPi * 0.5f + 0.08f * std::sin(time_ * 0.6f);
  star(canvas, sx, sy, 0.49f * R * grow, 0.21f * R * grow, 5, a0, hsv(0.08f, 0.9f, 0.45f));
  star(canvas, sx, sy, 0.45f * R * grow, 0.19f * R * grow, 5, a0, hsv(0.12f, 0.72f - 0.35f * p, 0.86f + 0.14f * p));
  text(canvas, &fonts::FreeSansBold12pt7b, 1.2f, hsv(hue_, 0.9f, 0.22f), "TEAM", sx, sy + 0.02f * R);

  // The ribbon: tails tucked behind, then the band with her name.
  const float y0 = cy + 0.17f * R, h = 0.25f * R;
  // The ribbon is celeste blue (pink while the patch itself is teal).
  const float rh = hue_ > 0.4f && hue_ < 0.62f ? 0.92f : 0.56f;
  const uint16_t band = hsv(rh, 0.62f, 0.72f + 0.25f * p);
  const uint16_t tail = hsv(rh, 0.7f, 0.42f + 0.15f * p);
  for (int s = -1; s <= 1; s += 2) {
    const float inner = cx + s * 0.6f * R, outer = cx + s * 0.9f * R;
    const float ty = y0 + 0.08f * R;
    canvas.fillRect(px(s < 0 ? outer : inner), px(ty), px(0.3f * R), px(h), tail);
    // The notch at its end.
    canvas.fillTriangle(px(outer), px(ty), px(outer), px(ty + h), px(outer - s * 0.08f * R), px(ty + h * 0.5f), TFT_BLACK);
    // The fold where it tucks behind the band.
    canvas.fillTriangle(px(cx + s * 0.68f * R), px(y0 + h), px(inner), px(ty + h), px(cx + s * 0.68f * R),
                        px(ty + h), hsv(rh, 0.8f, 0.22f));
  }
  canvas.fillRect(px(cx - 0.68f * R), px(y0), px(1.36f * R), px(h), band);
  canvas.drawFastHLine(px(cx - 0.68f * R), px(y0 + 3), px(1.36f * R), hsv(rh, 0.25f, 1.0f));
  canvas.drawFastHLine(px(cx - 0.68f * R), px(y0 + h - 4), px(1.36f * R), hsv(rh, 0.25f, 1.0f));
  text(canvas, &fonts::FreeSansBold18pt7b, 1.15f, TFT_WHITE, "CELESTE", cx, y0 + h * 0.5f);

  // Stitches round the rim: a chase that jumps on each kick.
  constexpr int kStitches = 40;
  for (int i = 0; i < kStitches; ++i) {
    const float a = turn_ * kTwoPi + i * kTwoPi / kStitches;
    float d = std::fmod(chase_ - i + kStitches * 100.0f, static_cast<float>(kStitches));
    const float lit = d < 7.0f ? 1.0f - d / 7.0f : 0.0f;
    const float v = 0.3f + 0.7f * lit + 0.25f * p;
    fastdraw::circle(canvas, cx + 0.905f * R * std::cos(a), cy + 0.905f * R * std::sin(a), 3.0f + 2.0f * lit,
                     hsv(hue_ + 0.1f, 0.6f - 0.45f * lit, v));
  }
}

// ------------------------------------------------------------ Dragon Piggy

namespace {
// Fire colours, hot to cool, and a wing colour to go with each.
constexpr float kFire[4][3] = {{0.15f, 0.08f, 0.0f}, {0.52f, 0.58f, 0.66f}, {0.88f, 0.92f, 0.97f}, {0.28f, 0.34f, 0.42f}};
constexpr float kWing[4] = {0.78f, 0.6f, 0.83f, 0.45f};
}  // namespace

void DragonPiggyPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  time_ = 0.0f;
  palette_ = 0.0f;
  for (Puff& puff : puffs_) puff.life = 0.0f;
  seed_ = 12345;
  for (auto& ember : embers_) {
    ember[0] = frand(seed_) * 1.8f - 0.9f;
    ember[1] = frand(seed_) * 1.8f - 0.9f;
    ember[2] = frand(seed_) * kTwoPi;
  }
}

void DragonPiggyPattern::snort(float x, float y, float R, int count, float strength) {
  for (int n = 0; n < count; ++n) {
    for (Puff& puff : puffs_) {
      if (puff.life > 0.0f) continue;
      const float s = (n % 2 == 0) ? -1.0f : 1.0f;  // out of each nostril in turn
      puff.x = x + s * 0.045f * R;
      puff.y = y;
      puff.vx = s * (0.45f + 0.5f * frand(seed_)) * R * strength;
      puff.vy = (-0.25f + 0.35f * frand(seed_)) * R * strength;
      puff.life = 1.0f;
      puff.size = (0.6f + 0.6f * frand(seed_)) * strength;
      break;
    }
  }
}

void DragonPiggyPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  time_ += dt;
  const float p = beat_.pulse();
  const float e = beat_.energy();
  const int set = static_cast<int>((beat_.count() / 16) % 4);
  const float* fire = kFire[set];
  easing::towardHue(palette_, kWing[set], dt, 1.2f);
  const float wing = palette_;

  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float screenR = cx < cy ? cx : cy;
  const float R = screenR * 1.22f;  // she is drawn in shares of this
  canvas.fillScreen(TFT_BLACK);

  // Embers drifting up, always.
  for (auto& ember : embers_) {
    ember[1] -= dt * (0.05f + 0.06f * e);
    if (ember[1] < -0.95f) {
      ember[1] = 0.95f;
      ember[0] = frand(seed_) * 1.8f - 0.9f;
    }
    const float x = cx + (ember[0] + 0.03f * std::sin(time_ * 1.3f + ember[2])) * screenR, y = cy + ember[1] * screenR;
    const float tw = 0.5f + 0.5f * std::sin(time_ * 2.0f + ember[2] * 3.0f);
    fastdraw::circle(canvas, x, y, 1.5f + tw, hsv(fire[1], 0.85f, 0.25f + 0.3f * tw));
  }

  // She hovers, and hops on the kick.
  const float lift = std::sin(time_ * 2.2f) * 0.012f * R - p * 0.05f * R;
  const float hx = cx, hy = cy - 0.11f * R + lift;
  const float bx = cx, by = cy + 0.25f * R + lift * 0.6f;
  const uint16_t pink = hsv(0.95f, 0.33f, 1.0f);
  const uint16_t pinkDeep = hsv(0.96f, 0.5f, 0.82f);
  const uint16_t pinkPale = hsv(0.97f, 0.18f, 1.0f);
  const uint16_t wingSkin = hsv(wing, 0.65f, 0.42f + 0.2f * p);
  const uint16_t wingBone = hsv(wing, 0.45f, 0.85f);

  // The tail, curling out to the right, wagging; a spade at its tip.
  const float wag = std::sin(time_ * 2.4f) * 0.6f;
  float lx = bx + 0.2f * R, ly = by + 0.1f * R;
  constexpr int kTail = 14;
  for (int i = 1; i <= kTail; ++i) {
    const float t = static_cast<float>(i) / kTail;
    const float x = bx + (0.2f + 0.45f * t) * R;
    const float y = by + (0.1f - 0.38f * t + 0.16f * std::sin(t * kPi * 1.6f + wag)) * R;
    const float w = (0.045f - 0.03f * t) * R;
    fastdraw::wedgeLine(canvas, lx, ly, x, y, w, w * 0.9f, pinkDeep);
    if (i % 3 == 0 && i < kTail) {  // little spikes along it
      canvas.fillTriangle(px(x - 0.02f * R), px(y - w * 0.6f), px(x + 0.02f * R), px(y - w * 0.6f), px(x),
                          px(y - w - 0.05f * R), wingBone);
    }
    lx = x;
    ly = y;
  }
  {
    const float a = std::atan2(ly - (by + 0.1f * R), lx - bx) - 0.4f;
    const float tx = lx + 0.09f * R * std::cos(a), ty = ly + 0.09f * R * std::sin(a);
    const float nx = -std::sin(a) * 0.05f * R, ny = std::cos(a) * 0.05f * R;
    canvas.fillTriangle(px(lx + nx), px(ly + ny), px(lx - nx), px(ly - ny), px(tx), px(ty), hsv(wing, 0.6f, 0.75f));
  }

  // Bat wings from the shoulders, flapping steadily.
  const float flap = std::sin(time_ * kTwoPi * 1.1f);
  for (int s = -1; s <= 1; s += 2) {
    const float sx = bx + s * 0.18f * R, sy = by - 0.14f * R;
    static constexpr float kLength[3] = {0.40f, 0.47f, 0.36f};
    float tip[3][2];
    for (int k = 0; k < 3; ++k) {
      const float th = 0.45f + 0.42f * k - 0.3f * flap;
      tip[k][0] = sx + s * kLength[k] * R * std::sin(th);
      tip[k][1] = sy - kLength[k] * R * std::cos(th);
    }
    const float lowX = sx + s * 0.22f * R, lowY = sy + 0.12f * R;
    canvas.fillTriangle(px(sx), px(sy), px(tip[0][0]), px(tip[0][1]), px(tip[1][0]), px(tip[1][1]), wingSkin);
    canvas.fillTriangle(px(sx), px(sy), px(tip[1][0]), px(tip[1][1]), px(tip[2][0]), px(tip[2][1]), wingSkin);
    canvas.fillTriangle(px(sx), px(sy), px(tip[2][0]), px(tip[2][1]), px(lowX), px(lowY), wingSkin);
    // Scalloped edges: bites out between the fingers.
    const float edge[4][2] = {{tip[0][0], tip[0][1]}, {tip[1][0], tip[1][1]}, {tip[2][0], tip[2][1]}, {lowX, lowY}};
    for (int k = 0; k < 3; ++k) {
      const float mx = (edge[k][0] + edge[k + 1][0]) * 0.5f, my = (edge[k][1] + edge[k + 1][1]) * 0.5f;
      const float ox = mx - sx, oy = my - sy;
      const float len = std::sqrt(ox * ox + oy * oy) + 1e-3f;
      fastdraw::circle(canvas, mx + ox / len * 0.035f * R, my + oy / len * 0.035f * R, 0.06f * R, TFT_BLACK);
    }
    for (int k = 0; k < 3; ++k) fastdraw::wideLine(canvas, sx, sy, tip[k][0], tip[k][1], 0.018f * R, wingBone);
    fastdraw::circle(canvas, sx, sy, 0.02f * R, wingBone);
  }

  // Body, belly and two front trotters.
  const float sqx = 1.0f + 0.05f * p, sqy = 1.0f - 0.04f * p;
  for (int s = -1; s <= 1; s += 2) {
    const float lx0 = bx + s * 0.13f * R - 0.05f * R;
    canvas.fillRoundRect(px(lx0), px(by + 0.1f * R), px(0.1f * R), px(0.15f * R), px(0.04f * R), pink);
    canvas.fillRoundRect(px(lx0), px(by + 0.21f * R), px(0.1f * R), px(0.045f * R), px(0.02f * R), pinkDeep);
  }
  canvas.fillEllipse(px(bx), px(by), px(0.29f * R * sqx), px(0.23f * R * sqy), pink);
  canvas.fillEllipse(px(bx), px(by + 0.04f * R), px(0.17f * R * sqx), px(0.14f * R * sqy), pinkPale);
  for (int i = 0; i < 3; ++i) {  // a few belly scales
    canvas.drawFastHLine(px(bx - 0.08f * R), px(by + (0.0f + 0.05f * i) * R), px(0.16f * R), hsv(0.96f, 0.3f, 0.85f));
  }

  // Ears behind the head, flicking on the kick.
  for (int s = -1; s <= 1; s += 2) {
    const float flick = 0.04f * R * p;
    canvas.fillTriangle(px(hx + s * 0.1f * R), px(hy - 0.22f * R), px(hx + s * 0.29f * R), px(hy - 0.1f * R),
                        px(hx + s * (0.31f * R + flick)), px(hy - 0.39f * R + flick), pink);
    canvas.fillTriangle(px(hx + s * 0.15f * R), px(hy - 0.2f * R), px(hx + s * 0.26f * R), px(hy - 0.13f * R),
                        px(hx + s * (0.28f * R + flick)), px(hy - 0.33f * R + flick), pinkDeep);
  }
  canvas.fillCircle(px(hx), px(hy), px(0.29f * R), pink);

  // Little horns, and spikes down her brow.
  for (int s = -1; s <= 1; s += 2) {
    canvas.fillTriangle(px(hx + s * 0.05f * R), px(hy - 0.25f * R), px(hx + s * 0.13f * R), px(hy - 0.23f * R),
                        px(hx + s * 0.12f * R), px(hy - 0.4f * R), hsv(0.12f, 0.18f, 0.97f));
    canvas.drawLine(px(hx + s * 0.07f * R), px(hy - 0.29f * R), px(hx + s * 0.13f * R), px(hy - 0.29f * R),
                    hsv(0.1f, 0.3f, 0.7f));
  }
  canvas.fillTriangle(px(hx - 0.025f * R), px(hy - 0.27f * R), px(hx + 0.025f * R), px(hy - 0.27f * R), px(hx),
                      px(hy - 0.34f * R), wingBone);

  // Eyes: glossy, looking about, blinking now and then.
  const bool blink = std::fmod(time_, 4.3f) < 0.13f;
  const float look = std::sin(time_ * 0.5f) * 0.012f * R;
  for (int s = -1; s <= 1; s += 2) {
    const float ex = hx + s * 0.11f * R, ey = hy - 0.06f * R;
    if (blink) {
      canvas.fillArc(px(ex), px(ey), px(0.06f * R), px(0.045f * R), 20, 160, hsv(0.95f, 0.6f, 0.3f));
      continue;
    }
    fastdraw::circle(canvas, ex, ey, 0.068f * R, TFT_WHITE);
    fastdraw::circle(canvas, ex + look, ey + 0.005f * R, 0.048f * R, hsv(wing, 0.6f, 0.4f));
    fastdraw::circle(canvas, ex + look, ey + 0.005f * R, 0.028f * R, TFT_BLACK);
    fastdraw::circle(canvas, ex + look - 0.017f * R, ey - 0.018f * R, 0.015f * R, TFT_WHITE);
  }
  // Blushing cheeks.
  for (int s = -1; s <= 1; s += 2) {
    canvas.fillEllipse(px(hx + s * 0.19f * R), px(hy + 0.06f * R), px(0.05f * R), px(0.033f * R),
                       hsv(0.98f, 0.5f + 0.2f * p, 1.0f));
  }
  // The snout, its nostrils glowing with fire on the beat, and a smile.
  canvas.fillEllipse(px(hx), px(hy + 0.08f * R), px(0.12f * R), px(0.085f * R), hsv(0.96f, 0.45f, 0.95f));
  canvas.drawEllipse(px(hx), px(hy + 0.08f * R), px(0.12f * R), px(0.085f * R), pinkDeep);
  const uint16_t nostril = p > 0.25f ? hsv(fire[0], 0.85f, 0.4f + 0.6f * p) : hsv(0.95f, 0.7f, 0.32f);
  for (int s = -1; s <= 1; s += 2) {
    canvas.fillEllipse(px(hx + s * 0.045f * R), px(hy + 0.08f * R), px(0.02f * R), px(0.032f * R), nostril);
  }
  canvas.fillArc(px(hx), px(hy + 0.15f * R), px(0.058f * R), px(0.045f * R), 30, 150, hsv(0.95f, 0.7f, 0.35f));

  // Snorts of fire on the kick; a big one every fourth beat.
  if (beat_.beat()) {
    const bool big = beat_.count() % 4 == 0;
    snort(hx, hy + 0.08f * R, R, big ? 26 : 10, big ? 1.5f : 1.0f);
  }
  for (Puff& puff : puffs_) {
    if (puff.life <= 0.0f) continue;
    puff.life -= dt / 1.1f;
    if (puff.life <= 0.0f) continue;
    puff.vy -= 0.55f * R * dt;  // hot air rises
    const float drag = std::exp(-1.8f * dt);
    puff.vx *= drag;
    puff.vy *= drag;
    puff.x += puff.vx * dt;
    puff.y += puff.vy * dt;
    // White-hot, then the fire's colours, shrinking away rather than going
    // dark (dim orange turns brown).
    const float age = 1.0f - puff.life;
    const float hue = age < 0.15f ? fire[0] : (age < 0.45f ? fire[1] : fire[2]);
    const float sat = age < 0.1f ? 0.3f : 0.95f;
    const float grow = age < 0.3f ? 0.4f + 2.0f * age : 1.0f;
    const float r = 0.034f * R * puff.size * grow * (puff.life < 0.5f ? puff.life * 2.0f : 1.0f);
    fastdraw::circle(canvas, puff.x, puff.y, r, hsv(hue, sat, 0.75f + 0.25f * puff.life));
  }
}

// --------------------------------------------------------- Dance Commander

void DanceCommanderPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  time_ = 0.0f;
  glint_ = 99.0f;
  promoted_ = 99.0f;
  rank_ = 0;
  for (Bit& bit : confetti_) bit.life = 0.0f;
}

void DanceCommanderPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  time_ += dt;
  const float p = beat_.pulse();
  const float e = beat_.energy();
  const uint32_t beats = beat_.count();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;

  if (beat_.beat()) glint_ = -1.0f;
  glint_ += dt * 18.0f;
  promoted_ += dt;
  const int rank = fx::danceRank(beats);
  const bool top = rank == fx::kDanceRanks - 1;
  if (rank != rank_) {  // promoted: confetti from the medal
    rank_ = rank;
    promoted_ = 0.0f;
    for (int n = 0, i = 0; n < 40 && i < kConfetti; ++i) {
      Bit& bit = confetti_[i];
      if (bit.life > 0.0f) continue;
      const float a = frand(seed_) * kTwoPi;
      const float v = (0.5f + 0.7f * frand(seed_)) * R;
      bit = {cx, cy + 0.12f * R, v * std::cos(a), v * std::sin(a) - 0.5f * R, 1.0f, frand(seed_)};
      ++n;
    }
  }
  static constexpr float kHues[4] = {0.0f, 0.62f, 0.78f, 0.47f};  // red, blue, purple, teal
  const float hue = kHues[(beats / 16) % 4];

  canvas.fillScreen(TFT_BLACK);

  // Stars round about, twinkling, some catching the kick.
  uint32_t seed = 31;
  for (int i = 0; i < 14; ++i) {
    const float a = frand(seed) * kTwoPi, r = (0.62f + 0.3f * frand(seed)) * R;
    const float x = cx + r * std::cos(a), y = cy + r * std::sin(a);
    if (std::fabs(x - cx) < 0.3f * R && y < cy) continue;  // keep clear of the ribbon
    const float tw = 0.5f + 0.5f * std::sin(time_ * (1.2f + 0.2f * i) + i);
    const float v = 0.2f + 0.3f * tw + (i % 2 == 0 ? 0.5f * p : 0.0f);
    star(canvas, x, y, (0.018f + 0.012f * v) * R, 0.008f * R, 4, time_ * 0.3f, hsv(0.13f, 0.3f, v));
  }

  // The ribbon: five stripes, a gold clasp, chevrons filling towards the
  // next promotion.
  const float rw = 0.36f * R, rt = cy - 0.88f * R, rb = cy - 0.36f * R;
  const float stripe[5] = {0.3f, 0.12f, 0.16f, 0.12f, 0.3f};
  float x = cx - rw * 0.5f;
  for (int i = 0; i < 5; ++i) {
    const float w = stripe[i] * rw;
    const uint16_t c = i % 2 == 1 ? hsv(0.0f, 0.0f, 0.88f) : hsv(i == 2 ? hue + 0.5f : hue, 0.8f, 0.55f);
    canvas.fillRect(px(x), px(rt), px(w + 1.0f), px(rb - rt), c);
    x += w;
  }
  const float into = static_cast<float>(fx::beatsIntoRank(beats));
  const float span = top ? static_cast<float>(fx::kTopRankBeats) : static_cast<float>(fx::kBeatsPerRank);
  const int lit = top ? 3 : static_cast<int>(into * 3.0f / span + 0.0001f);
  for (int i = 0; i < 3; ++i) {
    const float y = cy - (0.8f - 0.1f * i) * R;
    const bool on = i < lit || (top && p > 0.3f);
    const uint16_t c = on ? hsv(0.12f, 0.6f - 0.4f * p, 0.95f) : hsv(0.12f, 0.5f, 0.32f);
    fastdraw::wideLine(canvas, cx - 0.13f * R, y, cx, y + 0.06f * R, 0.032f * R, c);
    fastdraw::wideLine(canvas, cx, y + 0.06f * R, cx + 0.13f * R, y, 0.032f * R, c);
  }
  canvas.fillRoundRect(px(cx - rw * 0.56f), px(rb - 0.03f * R), px(rw * 1.12f), px(0.055f * R), px(0.02f * R),
                       hsv(0.11f, 0.7f, 0.85f));

  // The medal swings gently from its ring, always at the same pace.
  const float swing = 0.07f * std::sin(time_ * 1.4f);
  const float pivotX = cx, pivotY = cy - 0.3f * R;
  canvas.fillArc(px(pivotX), px(pivotY), px(0.05f * R), px(0.03f * R), 0, 360, hsv(0.11f, 0.7f, 0.85f));
  const float mx = pivotX + std::sin(-swing) * 0.47f * R, my = pivotY + std::cos(swing) * 0.47f * R;
  const float a0 = -kPi * 0.5f + swing;
  star(canvas, mx, my, 0.5f * R, 0.35f * R, 8, a0, hsv(0.08f, 0.9f, 0.4f));
  // Each point lit on its own, so a glint can run round them on the kick.
  for (int k = 0; k < 8; ++k) {
    const float d = k - glint_;
    const float g = std::exp(-d * d / 0.8f);
    const float a = a0 + k * kPi / 4.0f, step = kPi / 8.0f;
    const float ro = 0.47f * R, ri = 0.33f * R;
    const uint16_t c = hsv(0.12f, 0.7f - 0.55f * g, 0.78f + 0.22f * g);
    const uint16_t shade = hsv(0.1f, 0.8f - 0.5f * g, 0.6f + 0.35f * g);
    const float ox = mx + ro * std::cos(a), oy = my + ro * std::sin(a);
    canvas.fillTriangle(px(mx), px(my), px(mx + ri * std::cos(a - step)), px(my + ri * std::sin(a - step)), px(ox),
                        px(oy), c);
    canvas.fillTriangle(px(mx), px(my), px(ox), px(oy), px(mx + ri * std::cos(a + step)),
                        px(my + ri * std::sin(a + step)), shade);
  }
  // The enamel middle, a ring of laurel dots, the rank's stars and name.
  fastdraw::circle(canvas, mx, my, 0.28f * R, hsv(0.11f, 0.75f, 0.7f));
  fastdraw::circle(canvas, mx, my, 0.255f * R, hsv(hue, 0.8f, 0.3f + 0.15f * p + 0.05f * e));
  for (int i = 0; i < 24; ++i) {
    const float a = i * kTwoPi / 24.0f;
    fastdraw::circle(canvas, mx + 0.228f * R * std::cos(a), my + 0.228f * R * std::sin(a), 2.4f, hsv(0.12f, 0.6f, 0.8f));
  }
  const int stars = 1 + rank * 4 / (fx::kDanceRanks - 1);  // 1 to 5
  for (int i = 0; i < stars; ++i) {
    const float sx = mx + (i - (stars - 1) * 0.5f) * 0.075f * R;
    star(canvas, sx, my - 0.085f * R, 0.036f * R, 0.015f * R, 5, -kPi * 0.5f,
         hsv(0.13f, 0.4f - 0.3f * p, 0.85f + 0.15f * p));
  }
  {  // the rank's name, as big as fits in the middle
    const char* title = top ? "SUPREME" : fx::danceRankName(rank);
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    const float w = static_cast<float>(canvas.textWidth(title));
    const float size = w > 0.0f && w > 0.4f * R ? 0.4f * R / w : 1.0f;
    text(canvas, &fonts::FreeSansBold12pt7b, size, TFT_WHITE, title, mx, my + 0.06f * R);
  }

  // The banner: its title, and a flash at each promotion and at the top.
  const float flash = promoted_ < 1.2f ? 1.0f - promoted_ / 1.2f : 0.0f;
  const float bw = 1.1f * R, bh = 0.17f * R, byTop = cy + 0.6f * R;
  const float glow = top ? p : 0.3f * p;
  canvas.fillRoundRect(px(cx - bw * 0.5f), px(byTop), px(bw), px(bh), px(bh * 0.4f),
                       hsv(hue + 0.5f, 0.75f - 0.5f * flash, 0.5f + 0.35f * glow + 0.4f * flash));
  canvas.drawRoundRect(px(cx - bw * 0.5f), px(byTop), px(bw), px(bh), px(bh * 0.4f), hsv(0.12f, 0.6f, 0.9f));
  text(canvas, &fonts::FreeSansBold12pt7b, 1.0f, top && p > 0.4f ? hsv(0.13f, 0.5f, 1.0f) : TFT_WHITE,
       "DANCE COMMANDER", cx, byTop + bh * 0.5f);

  // Confetti from the last promotion.
  for (Bit& bit : confetti_) {
    if (bit.life <= 0.0f) continue;
    bit.life -= dt / 2.2f;
    bit.vy += 0.9f * R * dt;
    bit.vx *= std::exp(-0.8f * dt);
    bit.x += bit.vx * dt;
    bit.y += bit.vy * dt;
    const int w = (static_cast<int>(bit.hue * 100.0f + time_ * 8.0f) % 2) ? 4 : 7;
    canvas.fillRect(px(bit.x), px(bit.y), w, 11 - w, hsv(bit.hue, 0.8f, 0.6f + 0.4f * bit.life));
  }
}
