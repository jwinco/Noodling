#include "patterns/holiday/HolidayArt.h"

#include <cmath>

#include "fx/color.h"
#include "fx/holiday.h"
#include "patterns/DustyProps.h"
#include "patterns/fastdraw.h"
#include "patterns/shapes.h"

namespace holidayart {
namespace {

using fastdraw::circle;
using fastdraw::px;
using fastdraw::wideLine;
constexpr float kPi = 3.14159265f;

uint16_t hsv(float h, float s, float v) { return fx::hsv565(h - std::floor(h), s, v); }

void tri(M5Canvas& c, float x0, float y0, float x1, float y1, float x2, float y2, uint16_t col) {
  c.fillTriangle(px(x0), px(y0), px(x1), px(y1), px(x2), px(y2), col);
}

void ellipse(M5Canvas& c, float x, float y, float rx, float ry, uint16_t col) {
  c.fillEllipse(px(x), px(y), px(rx < 1 ? 1 : rx), px(ry < 1 ? 1 : ry), col);
}

void smile(M5Canvas& c, float x, float y, float r, float width, uint16_t col) {
  for (int i = 0; i < 6; ++i) {
    const float a0 = kPi * (0.2f + 0.6f * i / 6.0f), a1 = kPi * (0.2f + 0.6f * (i + 1) / 6.0f);
    wideLine(c, x + std::cos(a0) * r, y + std::sin(a0) * r, x + std::cos(a1) * r, y + std::sin(a1) * r, width, col);
  }
}

void shamrock(M5Canvas& c, float x, float y, float r, float turn) {
  const uint16_t leaf = hsv(0.34f, 0.75f, 0.85f), dark = hsv(0.34f, 0.8f, 0.5f);
  wideLine(c, x, y, x + std::cos(turn + 1.2f) * r * 1.1f, y + std::sin(turn + 1.2f) * r * 1.1f, r * 0.16f, dark);
  for (int k = 0; k < 3; ++k) {
    const float a = turn - kPi / 2 + k * 2 * kPi / 3;
    const float lx = x + std::cos(a) * r * 0.42f, ly = y + std::sin(a) * r * 0.42f;
    // Each leaf a little heart: two circles and a point toward the middle.
    const float px0 = std::cos(a + kPi / 2) * r * 0.2f, py0 = std::sin(a + kPi / 2) * r * 0.2f;
    circle(c, lx + px0 + std::cos(a) * r * 0.08f, ly + py0 + std::sin(a) * r * 0.08f, r * 0.27f, leaf);
    circle(c, lx - px0 + std::cos(a) * r * 0.08f, ly - py0 + std::sin(a) * r * 0.08f, r * 0.27f, leaf);
    tri(c, x, y, lx + px0 * 2.0f, ly + py0 * 2.0f, lx - px0 * 2.0f, ly - py0 * 2.0f, leaf);
  }
  circle(c, x, y, r * 0.1f, dark);
}

void coin(M5Canvas& c, float x, float y, float r, float spin) {
  const float w = r * (0.35f + 0.65f * std::fabs(std::cos(spin)));
  ellipse(c, x, y, w, r, hsv(0.12f, 0.9f, 0.7f));
  ellipse(c, x, y, w * 0.78f, r * 0.78f, hsv(0.13f, 0.85f, 1.0f));
  if (w > r * 0.6f) circle(c, x - w * 0.25f, y - r * 0.3f, r * 0.15f, hsv(0.14f, 0.3f, 1.0f));
}

void egg(M5Canvas& c, float x, float y, float r, float hue) {
  ellipse(c, x, y, r * 0.74f, r, hsv(hue, 0.45f, 1.0f));
  const uint16_t band = hsv(hue + 0.45f, 0.6f, 0.95f), dot = hsv(hue + 0.2f, 0.6f, 1.0f);
  for (int i = 0; i < 6; ++i) {  // a zigzag band
    const float x0 = x - r * 0.68f + i * r * 0.227f, x1 = x0 + r * 0.227f;
    wideLine(c, x0, y + (i % 2 ? -0.12f : 0.12f) * r, x1, y + (i % 2 ? 0.12f : -0.12f) * r, r * 0.13f, band);
  }
  circle(c, x - r * 0.3f, y - r * 0.5f, r * 0.11f, dot);
  circle(c, x + r * 0.28f, y - r * 0.46f, r * 0.11f, dot);
  circle(c, x, y + r * 0.55f, r * 0.13f, dot);
}

void flower(M5Canvas& c, float x, float y, float r, float hue, float turn) {
  for (int k = 0; k < 6; ++k) {
    const float a = turn + k * kPi / 3;
    circle(c, x + std::cos(a) * r * 0.55f, y + std::sin(a) * r * 0.55f, r * 0.42f, hsv(hue, 0.5f, 1.0f));
  }
  circle(c, x, y, r * 0.38f, hsv(0.13f, 0.85f, 1.0f));
}

void leaf(M5Canvas& c, float x, float y, float r, float turn, float hue) {
  shapes::fillPetal(c, x, y, turn, r * 1.6f, r * 0.8f, hsv(hue, 0.85f, 0.95f));
  wideLine(c, x, y, x + std::cos(turn) * r * 1.5f, y + std::sin(turn) * r * 1.5f, 2.0f, hsv(hue, 0.9f, 0.5f));
}

void ghost(M5Canvas& c, float x, float y, float r, float t) {
  const uint16_t white = hsv(0.6f, 0.06f, 1.0f), eye = hsv(0.7f, 0.5f, 0.2f);
  circle(c, x, y - r * 0.2f, r * 0.62f, white);
  c.fillRect(px(x - r * 0.62f), px(y - r * 0.2f), px(r * 1.24f), px(r * 0.75f), white);
  for (int k = 0; k < 3; ++k) {
    circle(c, x - r * 0.42f + k * r * 0.42f, y + r * 0.55f + std::sin(t * 6 + k) * r * 0.05f, r * 0.22f, white);
  }
  circle(c, x - r * 0.22f, y - r * 0.25f, r * 0.1f, eye);
  circle(c, x + r * 0.22f, y - r * 0.25f, r * 0.1f, eye);
  smile(c, x, y - r * 0.12f, r * 0.2f, r * 0.07f + 1.0f, eye);
  circle(c, x - r * 0.42f, y - r * 0.02f, r * 0.08f, hsv(0.95f, 0.35f, 1.0f));  // rosy cheeks
  circle(c, x + r * 0.42f, y - r * 0.02f, r * 0.08f, hsv(0.95f, 0.35f, 1.0f));
}

void sweet(M5Canvas& c, float x, float y, float r, float turn, float hue) {
  const float dx = std::cos(turn) * r, dy = std::sin(turn) * r, nx = -dy * 0.6f, ny = dx * 0.6f;
  const uint16_t col = hsv(hue, 0.75f, 1.0f);
  tri(c, x + dx * 0.4f, y + dy * 0.4f, x + dx * 1.2f + nx, y + dy * 1.2f + ny, x + dx * 1.2f - nx, y + dy * 1.2f - ny, col);
  tri(c, x - dx * 0.4f, y - dy * 0.4f, x - dx * 1.2f + nx, y - dy * 1.2f + ny, x - dx * 1.2f - nx, y - dy * 1.2f - ny, col);
  circle(c, x, y, r * 0.55f, col);
  circle(c, x - r * 0.15f, y - r * 0.18f, r * 0.15f, hsv(hue, 0.2f, 1.0f));
}

void snowflake(M5Canvas& c, float x, float y, float r, float turn) {
  const uint16_t col = hsv(0.58f, 0.15f, 1.0f);
  for (int k = 0; k < 3; ++k) {
    const float a = turn + k * kPi / 3, ex = std::cos(a) * r, ey = std::sin(a) * r;
    wideLine(c, x - ex, y - ey, x + ex, y + ey, r * 0.16f + 1.0f, col);
  }
  circle(c, x, y, r * 0.18f, col);
}

void pumpkin(M5Canvas& c, float x, float y, float r) {
  const uint16_t dark = hsv(0.06f, 0.95f, 0.75f), body = hsv(0.07f, 0.95f, 1.0f);
  wideLine(c, x, y - r * 0.75f, x + r * 0.12f, y - r * 1.05f, r * 0.16f, hsv(0.3f, 0.7f, 0.55f));
  ellipse(c, x - r * 0.42f, y, r * 0.55f, r * 0.78f, dark);
  ellipse(c, x + r * 0.42f, y, r * 0.55f, r * 0.78f, dark);
  ellipse(c, x, y, r * 0.6f, r * 0.82f, body);
  // A friendly face: round happy eyes and a big smile.
  const uint16_t face = hsv(0.13f, 0.9f, 1.0f);
  circle(c, x - r * 0.3f, y - r * 0.18f, r * 0.13f, face);
  circle(c, x + r * 0.3f, y - r * 0.18f, r * 0.13f, face);
  smile(c, x, y, r * 0.42f, r * 0.12f, face);
}

void turkey(M5Canvas& c, float x, float y, float r, float t) {
  static const float kHue[] = {0.0f, 0.06f, 0.11f, 0.33f, 0.11f, 0.06f, 0.0f};
  for (int k = 0; k < 7; ++k) {
    const float a = kPi * (1.1f + 0.8f * k / 6.0f) + std::sin(t * 2.0f) * 0.03f;
    shapes::fillPetal(c, x, y + r * 0.1f, a, r * 1.05f, r * 0.42f, hsv(kHue[k], 0.85f, 0.95f));
  }
  circle(c, x, y + r * 0.25f, r * 0.5f, hsv(0.07f, 0.7f, 0.55f));
  circle(c, x, y - r * 0.25f, r * 0.3f, hsv(0.07f, 0.6f, 0.7f));
  circle(c, x - r * 0.1f, y - r * 0.32f, r * 0.06f, TFT_BLACK);
  circle(c, x + r * 0.1f, y - r * 0.32f, r * 0.06f, TFT_BLACK);
  tri(c, x - r * 0.08f, y - r * 0.22f, x + r * 0.08f, y - r * 0.22f, x, y - r * 0.1f, hsv(0.12f, 0.9f, 1.0f));
  ellipse(c, x + r * 0.07f, y - r * 0.05f, r * 0.05f, r * 0.11f, hsv(0.0f, 0.85f, 0.9f));
  wideLine(c, x - r * 0.18f, y + r * 0.72f, x - r * 0.2f, y + r * 0.92f, r * 0.07f, hsv(0.1f, 0.9f, 1.0f));
  wideLine(c, x + r * 0.18f, y + r * 0.72f, x + r * 0.2f, y + r * 0.92f, r * 0.07f, hsv(0.1f, 0.9f, 1.0f));
}

void tree(M5Canvas& c, float x, float y, float r, float t) {
  c.fillRect(px(x - r * 0.12f), px(y + r * 0.6f), px(r * 0.24f), px(r * 0.3f), hsv(0.07f, 0.7f, 0.5f));
  const uint16_t green = hsv(0.36f, 0.8f, 0.7f);
  tri(c, x, y - r * 0.85f, x - r * 0.42f, y - r * 0.2f, x + r * 0.42f, y - r * 0.2f, green);
  tri(c, x, y - r * 0.5f, x - r * 0.58f, y + r * 0.2f, x + r * 0.58f, y + r * 0.2f, green);
  tri(c, x, y - r * 0.15f, x - r * 0.75f, y + r * 0.62f, x + r * 0.75f, y + r * 0.62f, green);
  static const float kBx[] = {-0.15f, 0.2f, -0.35f, 0.05f, 0.4f, -0.5f, -0.1f, 0.3f};
  static const float kBy[] = {-0.45f, -0.3f, -0.05f, 0.05f, 0.15f, 0.45f, 0.4f, 0.5f};
  for (int k = 0; k < 8; ++k) {
    const float on = 0.55f + 0.45f * std::sin(t * 3.0f + k * 1.7f);
    circle(c, x + kBx[k] * r, y + kBy[k] * r, r * 0.08f, hsv(k * 0.17f, 0.8f, on));
  }
  star(c, x, y - r * 0.88f, r * 0.2f, 0.0f, hsv(0.13f, 0.85f, 1.0f));
}

void tie(M5Canvas& c, float x, float y, float r) {
  const uint16_t blue = hsv(0.6f, 0.75f, 0.9f), stripe = hsv(0.13f, 0.8f, 1.0f);
  tri(c, x - r * 0.22f, y - r * 0.8f, x + r * 0.22f, y - r * 0.8f, x, y - r * 0.5f, blue);  // the knot
  c.fillRect(px(x - r * 0.18f), px(y - r * 0.92f), px(r * 0.36f), px(r * 0.2f), blue);
  tri(c, x - r * 0.12f, y - r * 0.6f, x + r * 0.12f, y - r * 0.6f, x - r * 0.38f, y + r * 0.55f, blue);
  tri(c, x + r * 0.12f, y - r * 0.6f, x + r * 0.38f, y + r * 0.55f, x - r * 0.38f, y + r * 0.55f, blue);
  tri(c, x - r * 0.38f, y + r * 0.55f, x + r * 0.38f, y + r * 0.55f, x, y + r * 0.95f, blue);
  for (int k = 0; k < 3; ++k) {
    const float sy = y - r * 0.25f + k * r * 0.35f;
    wideLine(c, x - r * 0.22f - k * 0.05f * r, sy + r * 0.12f, x + r * 0.22f + k * 0.05f * r, sy - r * 0.08f, r * 0.08f, stripe);
  }
}

}  // namespace

void star(M5Canvas& c, float x, float y, float r, float turn, uint16_t colour) {
  for (int k = 0; k < 5; ++k) {
    const float a = turn - kPi / 2 + k * 2 * kPi / 5, b = a + kPi / 5, b0 = a - kPi / 5;
    tri(c, x, y, x + std::cos(a) * r, y + std::sin(a) * r, x + std::cos(b) * r * 0.45f, y + std::sin(b) * r * 0.45f, colour);
    tri(c, x, y, x + std::cos(a) * r, y + std::sin(a) * r, x + std::cos(b0) * r * 0.45f, y + std::sin(b0) * r * 0.45f, colour);
  }
}

void burst(M5Canvas& c, float x, float y, float r, float k, float hue) {
  if (k < 0.0f || k > 1.0f) return;
  const float d = r * (0.2f + 0.8f * std::sqrt(k)), fade = 1.0f - k * k;
  for (int i = 0; i < 12; ++i) {
    const float a = i * kPi / 6;
    circle(c, x + std::cos(a) * d, y + std::sin(a) * d + k * k * r * 0.3f, 2.0f + r * 0.06f * fade,
           hsv(hue + (i % 3) * 0.04f, 0.6f, fade));
  }
}

// Update 27 (the owner: "valentines sleeps is slow"): the heart was painted
// pixel by pixel every frame, at 1.9 times the icon's size (a third of the
// screen): 33 times the work of the Christmas tree. Now it is painted once
// for each size into a kept picture and copied, and drawn smaller so it
// no longer covers the title.
static void cachedHeart(M5Canvas& c, float x, float y, float r, float hue = 0.97f) {
  struct Slot {
    M5Canvas* spr = nullptr;
    int r = 0;
    float hue = 0.0f;
    uint32_t used = 0;
  };
  static Slot slots[10];
  static uint32_t tick = 0;
  const int rr = static_cast<int>(r + 0.5f);
  if (rr < 2) return;
  Slot* slot = nullptr;
  for (Slot& s : slots) {
    if (s.spr != nullptr && s.r == rr && s.hue == hue) slot = &s;
  }
  if (slot == nullptr) {
    slot = &slots[0];
    for (Slot& s : slots) {
      if (s.used < slot->used) slot = &s;
    }
    if (slot->spr == nullptr) {
      slot->spr = new M5Canvas(&c);
      slot->spr->setPsram(true);
      slot->spr->setColorDepth(16);
    }
    const int side = static_cast<int>(rr * 3.0f) + 4;
    slot->spr->deleteSprite();
    if (slot->spr->createSprite(side, side) == nullptr) {
      dustyprops::heart(c, x, y, r, hue, 1.0f);
      return;
    }
    slot->spr->fillSprite(TFT_BLACK);
    dustyprops::heart(*slot->spr, side * 0.5f, side * 0.5f, static_cast<float>(rr), hue, 1.0f);
    slot->r = rr;
    slot->hue = hue;
  }
  slot->used = ++tick;
  const int side = slot->spr->width();
  slot->spr->pushSprite(&c, static_cast<int>(x) - side / 2, static_cast<int>(y) - side / 2, TFT_BLACK);
}

void icon(M5Canvas& c, int holiday, float x, float y, float r, float t) {
  using H = fx::Holiday;
  switch (static_cast<H>(holiday)) {
    case H::NewYear:
      for (int i = 0; i < 3; ++i) burst(c, x + (i - 1) * r * 0.5f, y - r * 0.2f * (i % 2), r * 0.7f, std::fmod(t * 0.6f + i * 0.33f, 1.0f), i * 0.33f);
      star(c, x, y + r * 0.35f, r * 0.45f, std::sin(t) * 0.2f, hsv(0.13f, 0.8f, 1.0f));
      break;
    case H::Valentine: cachedHeart(c, x, y, std::round(r * 1.25f / 3.0f) * 3.0f); break;
    case H::StPatrick:
      shamrock(c, x - r * 0.1f, y - r * 0.1f, r * 0.95f, 0.0f);
      coin(c, x + r * 0.6f, y + r * 0.6f, r * 0.28f, t * 2.0f);
      break;
    case H::Easter:
      egg(c, x - r * 0.38f, y + r * 0.15f, r * 0.62f, 0.55f);
      egg(c, x + r * 0.4f, y + r * 0.05f, r * 0.7f, 0.9f);
      break;
    case H::MothersDay:
      wideLine(c, x, y, x, y + r * 0.95f, r * 0.1f, hsv(0.33f, 0.7f, 0.65f));
      shapes::fillPetal(c, x, y + r * 0.6f, -0.6f, r * 0.45f, r * 0.2f, hsv(0.33f, 0.7f, 0.7f));
      flower(c, x, y - r * 0.15f, r * 0.62f, 0.92f, t * 0.3f);
      break;
    case H::FathersDay: tie(c, x, y, r); break;
    case H::July4:
      for (int i = 0; i < 3; ++i) burst(c, x + (i - 1) * r * 0.55f, y - r * 0.35f, r * 0.6f, std::fmod(t * 0.7f + i * 0.33f, 1.0f), i == 1 ? 0.6f : (i == 0 ? 0.0f : 0.6f));
      star(c, x, y + r * 0.2f, r * 0.75f, 0.0f, TFT_WHITE);
      star(c, x, y + r * 0.2f, r * 0.55f, 0.0f, hsv(0.0f, 0.85f, 0.95f));
      star(c, x, y + r * 0.2f, r * 0.3f, 0.0f, hsv(0.62f, 0.8f, 0.95f));
      break;
    case H::Halloween: pumpkin(c, x, y + r * 0.1f, r * 0.85f); break;
    case H::Thanksgiving: turkey(c, x, y, r, t); break;
    case H::Christmas:
    default: tree(c, x, y, r, t); break;
  }
}

void floater(M5Canvas& c, int holiday, int variant, float x, float y, float r, float spin, float t) {
  using H = fx::Holiday;
  const float hue = (variant % 7) / 7.0f;
  switch (static_cast<H>(holiday)) {
    case H::NewYear: {
      const float dx = std::cos(spin) * r, dy = std::sin(spin) * r;
      wideLine(c, x - dx, y - dy, x + dx, y + dy, r * 0.6f, hsv(hue, 0.7f, 1.0f));
      break;
    }
    case H::Valentine: cachedHeart(c, x, y, std::round(r * 1.8f / 4.0f) * 4.0f, variant % 2 ? 0.95f : 0.88f); break;
    case H::StPatrick:
      if (variant % 2) {
        coin(c, x, y, r * 0.7f, spin);
      } else {
        shamrock(c, x, y, r, spin * 0.3f);
      }
      break;
    case H::Easter: egg(c, x, y, r, hue); break;
    case H::MothersDay: flower(c, x, y, r * 0.6f, 0.85f + 0.12f * (variant % 3) / 2.0f, spin); break;
    case H::FathersDay: star(c, x, y, r, spin, variant % 2 ? hsv(0.13f, 0.8f, 1.0f) : hsv(0.58f, 0.6f, 1.0f)); break;
    case H::July4: {
      const uint16_t col = variant % 3 == 0 ? hsv(0.0f, 0.85f, 1.0f) : (variant % 3 == 1 ? TFT_WHITE : hsv(0.62f, 0.75f, 1.0f));
      star(c, x, y, r * (0.8f + 0.2f * std::sin(t * 8 + variant)), spin, col);
      break;
    }
    case H::Halloween:
      if (variant % 3 == 0) {
        ghost(c, x, y, r, t + variant);
      } else {
        sweet(c, x, y, r * 0.7f, spin, variant % 2 ? 0.8f : 0.3f);
      }
      break;
    case H::Thanksgiving: leaf(c, x, y, r, spin, 0.02f + 0.04f * (variant % 3)); break;
    case H::Christmas:
    default: snowflake(c, x, y, r, spin); break;
  }
}

void picture(M5Canvas& c, int picture, float x, float y, float r, float t) {
  using P = fx::CountPicture;
  switch (static_cast<P>(picture)) {
    case P::School: {  // a yellow school bus
      const uint16_t yellow = hsv(0.13f, 0.9f, 1.0f), glass = hsv(0.55f, 0.4f, 0.95f);
      c.fillRoundRect(px(x - r), px(y - r * 0.55f), px(r * 2.0f), px(r * 0.95f), px(r * 0.2f), yellow);
      for (int k = 0; k < 4; ++k) c.fillRect(px(x - r * 0.85f + k * r * 0.42f), px(y - r * 0.42f), px(r * 0.32f), px(r * 0.3f), glass);
      c.fillRect(px(x - r), px(y + r * 0.02f), px(r * 2.0f), px(r * 0.07f), TFT_BLACK);
      circle(c, x - r * 0.55f, y + r * 0.42f, r * 0.2f, hsv(0.0f, 0.0f, 0.2f));
      circle(c, x + r * 0.55f, y + r * 0.42f, r * 0.2f, hsv(0.0f, 0.0f, 0.2f));
      circle(c, x + r * 0.9f, y + r * 0.2f, r * 0.07f, hsv(0.0f, 0.8f, 1.0f));
      break;
    }
    case P::Plane: {
      const uint16_t body = hsv(0.58f, 0.1f, 1.0f), wing = hsv(0.58f, 0.6f, 0.9f);
      tri(c, x - r * 0.1f, y, x + r * 0.25f, y, x - r * 0.35f, y + r * 0.85f, wing);
      tri(c, x - r * 0.1f, y, x + r * 0.25f, y, x - r * 0.35f, y - r * 0.85f, wing);
      tri(c, x - r * 0.75f, y, x - r * 0.6f, y, x - r * 0.95f, y - r * 0.35f, wing);
      ellipse(c, x, y, r, r * 0.18f, body);
      for (int k = 0; k < 4; ++k) circle(c, x + r * (0.4f - k * 0.22f), y - r * 0.02f, r * 0.05f, hsv(0.58f, 0.6f, 0.6f));
      break;
    }
    case P::Present: {
      const uint16_t box = hsv(0.95f, 0.75f, 0.95f), ribbon = hsv(0.13f, 0.85f, 1.0f);
      c.fillRect(px(x - r * 0.75f), px(y - r * 0.35f), px(r * 1.5f), px(r * 1.1f), box);
      c.fillRect(px(x - r * 0.85f), px(y - r * 0.55f), px(r * 1.7f), px(r * 0.3f), box);
      c.fillRect(px(x - r * 0.1f), px(y - r * 0.55f), px(r * 0.2f), px(r * 1.3f), ribbon);
      ellipse(c, x - r * 0.28f, y - r * 0.72f, r * 0.28f, r * 0.16f, ribbon);
      ellipse(c, x + r * 0.28f, y - r * 0.72f, r * 0.28f, r * 0.16f, ribbon);
      break;
    }
    case P::Sun:
      for (int k = 0; k < 10; ++k) {
        const float a = k * kPi / 5 + t * 0.4f;
        wideLine(c, x + std::cos(a) * r * 0.62f, y + std::sin(a) * r * 0.62f, x + std::cos(a) * r * 0.95f,
                 y + std::sin(a) * r * 0.95f, r * 0.1f, hsv(0.1f, 0.9f, 1.0f));
      }
      circle(c, x, y, r * 0.5f, hsv(0.13f, 0.85f, 1.0f));
      smile(c, x, y + r * 0.02f, r * 0.24f, r * 0.06f + 1.0f, hsv(0.07f, 0.9f, 0.6f));
      break;
    case P::Tent:
      tri(c, x, y - r * 0.85f, x - r, y + r * 0.6f, x + r, y + r * 0.6f, hsv(0.33f, 0.65f, 0.75f));
      tri(c, x, y - r * 0.2f, x - r * 0.3f, y + r * 0.6f, x + r * 0.3f, y + r * 0.6f, hsv(0.33f, 0.7f, 0.35f));
      star(c, x + r * 0.75f, y - r * 0.7f, r * 0.15f, 0.0f, hsv(0.13f, 0.5f, 1.0f));
      break;
    case P::House:
      c.fillRect(px(x - r * 0.65f), px(y - r * 0.15f), px(r * 1.3f), px(r * 0.85f), hsv(0.08f, 0.45f, 0.95f));
      tri(c, x, y - r * 0.9f, x - r * 0.9f, y - r * 0.1f, x + r * 0.9f, y - r * 0.1f, hsv(0.0f, 0.75f, 0.85f));
      c.fillRect(px(x - r * 0.15f), px(y + r * 0.25f), px(r * 0.3f), px(r * 0.45f), hsv(0.07f, 0.7f, 0.5f));
      c.fillRect(px(x + r * 0.28f), px(y + r * 0.02f), px(r * 0.25f), px(r * 0.22f), hsv(0.14f, 0.6f, 1.0f));
      break;
    case P::Heart: dustyprops::heart(c, x, y, r * 1.9f, 0.97f, 1.0f); break;
    case P::Balloon:
      wideLine(c, x, y + r * 0.6f, x + std::sin(t * 2) * r * 0.12f, y + r, 2.0f, hsv(0.0f, 0.0f, 0.8f));
      ellipse(c, x, y - r * 0.15f, r * 0.58f, r * 0.75f, hsv(0.0f, 0.8f, 0.95f));
      tri(c, x, y + r * 0.55f, x - r * 0.1f, y + r * 0.68f, x + r * 0.1f, y + r * 0.68f, hsv(0.0f, 0.8f, 0.8f));
      circle(c, x - r * 0.22f, y - r * 0.4f, r * 0.12f, hsv(0.0f, 0.3f, 1.0f));
      break;
    case P::Snow: snowflake(c, x, y, r * 0.9f, t * 0.2f); break;
    case P::Star:
    default: star(c, x, y, r, std::sin(t) * 0.15f, hsv(0.13f, 0.85f, 1.0f)); break;
  }
}

void cake(M5Canvas& c, float x, float y, float r, float t) {
  c.fillRoundRect(px(x - r * 0.85f), px(y), px(r * 1.7f), px(r * 0.65f), px(r * 0.1f), hsv(0.95f, 0.45f, 1.0f));
  c.fillRoundRect(px(x - r * 0.6f), px(y - r * 0.45f), px(r * 1.2f), px(r * 0.5f), px(r * 0.1f), hsv(0.08f, 0.35f, 1.0f));
  for (int k = 0; k < 5; ++k) circle(c, x - r * 0.6f + k * r * 0.3f, y - r * 0.43f, r * 0.12f, TFT_WHITE);
  for (int k = 0; k < 6; ++k) circle(c, x - r * 0.7f + k * r * 0.28f, y + r * 0.32f, r * 0.06f, hsv(k * 0.17f, 0.8f, 1.0f));
  c.fillRect(px(x - r * 0.05f), px(y - r * 0.85f), px(r * 0.1f), px(r * 0.4f), hsv(0.58f, 0.5f, 1.0f));
  const float f = 1.0f + 0.15f * std::sin(t * 12.0f);
  ellipse(c, x, y - r * 0.95f, r * 0.08f * f, r * 0.14f * f, hsv(0.1f, 0.9f, 1.0f));
  ellipse(c, x, y - r * 0.93f, r * 0.04f, r * 0.07f, hsv(0.14f, 0.4f, 1.0f));
}

}  // namespace holidayart
