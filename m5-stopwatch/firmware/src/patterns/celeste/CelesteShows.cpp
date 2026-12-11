#include "patterns/celeste/CelesteShows.h"

#include <cmath>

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

}  // namespace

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
