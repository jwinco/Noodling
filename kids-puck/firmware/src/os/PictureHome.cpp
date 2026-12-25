#include "os/PictureHome.h"

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "patterns/fastdraw.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr float kRing = 0.70f;     // the ring's radius, of the screen's
constexpr float kMiddle = 0.25f;   // the big bubble in the middle
constexpr float kDrag = 40.0f;     // pixels a finger moves before it isn't a tap (update 6: was 14, too strict near the edge)

uint16_t bubbleColour(float hue, bool grey, float value = 0.62f) {
  if (grey) return fx::hsv565(0.0f, 0.0f, 0.28f);
  hue -= std::floor(hue);
  // Dim yellows go muddy on the OLED: those become a bright orange.
  if (hue > 0.09f && hue < 0.2f) return fx::hsv565(0.07f, 0.8f, value + 0.2f);
  return fx::hsv565(hue, 0.72f, value);
}

}  // namespace

void PictureHome::open(int count, int highlight) {
  count_ = count < kMaxItems ? count : kMaxItems;
  highlight_ = highlight < 0 || highlight >= count_ ? 0 : highlight;
  down_ = true;
  tracking_ = false;
  pop_ = 1.0f;
}

void PictureHome::setItem(int i, const char* name, float hue, Icon icon, bool locked) {
  if (i < 0 || i >= kMaxItems) return;
  std::snprintf(items_[i].name, sizeof(items_[i].name), "%s", name);
  items_[i].hue = hue;
  items_[i].icon = icon;
  items_[i].locked = locked;
}

float PictureHome::bubbleRadius(float R) const {
  // As big as fits round the ring, up to a fifth of the screen's radius.
  const float fit = kPi * kRing * R / (count_ > 0 ? count_ : 1) * 0.88f;
  return fit < R * 0.19f ? fit : R * 0.19f;
}

void PictureHome::layout(float R, int i, float* x, float* y) const {
  const float a = -kPi * 0.5f + 2.0f * kPi * i / (count_ > 0 ? count_ : 1);
  *x = R + std::cos(a) * kRing * R;
  *y = R + std::sin(a) * kRing * R;
}

int PictureHome::update(float dt, const TouchInfo& touch, int step, bool select) {
  time_ += dt;
  pop_ *= std::exp(-dt / 0.12f);
  if (count_ == 0) return -1;
  const float R = size_ * 0.5f;
  int picked = -1;

  if (touch.down && !down_) {
    tracking_ = true;
    startX_ = touch.x;
    startY_ = touch.y;
  }
  if (touch.down && tracking_ &&
      (std::abs(touch.x - startX_) > kDrag || std::abs(touch.y - startY_) > kDrag)) {
    tracking_ = false;  // a slide, not a tap
  }
  if (!touch.down && down_ && tracking_) {
    tracking_ = false;
    const float dx = startX_ - R, dy = startY_ - R;
    if (dx * dx + dy * dy < (kMiddle * R * 1.3f) * (kMiddle * R * 1.3f)) {
      picked = highlight_;
    } else {
      // The nearest bubble, if the finger was anywhere near it: small
      // fingers miss, so the reach is generous.
      const float reach = bubbleRadius(R) * 1.5f;
      float best = reach * reach;
      for (int i = 0; i < count_; ++i) {
        float x, y;
        layout(R, i, &x, &y);
        const float d = (x - startX_) * (x - startX_) + (y - startY_) * (y - startY_);
        if (d < best) {
          best = d;
          picked = i;
        }
      }
      if (picked >= 0) highlight_ = picked;
    }
  }
  down_ = touch.down;

  if (step != 0) {
    highlight_ = (highlight_ + step + count_) % count_;
    pop_ = 1.0f;
  }
  if (select) picked = highlight_;
  return picked;
}

void PictureHome::render(M5Canvas& canvas, const os::Theme& theme, const PartyInfo& info) const {
  (void)info;
  size_ = canvas.height();
  const float R = canvas.height() * 0.5f;
  if (!theme.painted) canvas.fillScreen(theme.background);  // else App drew a picture background
  const float br = bubbleRadius(R);

  for (int i = 0; i < count_; ++i) {
    float x, y;
    layout(R, i, &x, &y);
    const Item& it = items_[i];
    const bool lit = i == highlight_;
    // The chosen bubble bobs gently and has a white ring.
    const float bob = lit ? std::sin(time_ * 4.0f) * R * 0.012f : 0.0f;
    const float r = lit ? br * 1.08f : br;
    if (lit) fastdraw::circle(canvas, x, y + bob, r + 4.0f, theme.light ? TFT_BLACK : TFT_WHITE);
    fastdraw::circle(canvas, x, y + bob, r, bubbleColour(it.hue, it.locked));
    drawIcon(canvas, it.icon, x, y + bob, r * 0.72f, it.hue, it.locked);
    if (it.locked) {
      // A little padlock at the bubble's lower right.
      const float lx = x + r * 0.55f, ly = y + bob + r * 0.55f, s = r * 0.32f;
      canvas.fillArc(static_cast<int>(lx), static_cast<int>(ly - s * 0.3f), static_cast<int>(s * 0.62f),
                     static_cast<int>(s * 0.38f), 180, 360, TFT_WHITE);
      canvas.fillRoundRect(static_cast<int>(lx - s * 0.8f), static_cast<int>(ly - s * 0.35f),
                           static_cast<int>(s * 1.6f), static_cast<int>(s * 1.25f), 3, TFT_WHITE);
      fastdraw::circle(canvas, lx, ly + s * 0.25f, s * 0.2f, fx::hsv565(0.0f, 0.0f, 0.25f));
    }
  }

  // The chosen one, big in the middle, and its name under it.
  if (count_ > 0) {
    const Item& it = items_[highlight_];
    const float r = kMiddle * R * (1.0f + 0.12f * pop_);
    const float cy = R - R * 0.07f;
    fastdraw::circle(canvas, R, cy, r, bubbleColour(it.hue, it.locked, 0.75f));
    drawIcon(canvas, it.icon, R, cy, r * 0.72f, it.hue, it.locked);
    canvas.setTextDatum(textdatum_t::middle_center);
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    canvas.setTextColor(it.locked ? fx::hsv565(0.0f, 0.0f, 0.55f) : theme.text);
    canvas.drawString(it.name, static_cast<int>(R), static_cast<int>(cy + r + R * 0.10f));
  }
}

void PictureHome::drawIcon(M5Canvas& c, Icon icon, float x, float y, float s, float hue, bool grey) {
  const uint16_t white = grey ? fx::hsv565(0.0f, 0.0f, 0.72f) : TFT_WHITE;
  const uint16_t back = bubbleColour(hue, grey);
  auto tint = [&](float h, float sat, float val) { return grey ? fx::hsv565(0.0f, 0.0f, val * 0.7f) : fx::hsv565(h, sat, val); };
  switch (icon) {
    case Clock: {
      fastdraw::circle(c, x, y, s * 0.82f, white);
      fastdraw::circle(c, x, y, s * 0.68f, tint(0.58f, 0.35f, 0.35f));
      for (int k = 0; k < 12; k += 3) {
        const float a = k * kPi / 6.0f;
        fastdraw::circle(c, x + std::sin(a) * s * 0.55f, y - std::cos(a) * s * 0.55f, s * 0.06f, white);
      }
      fastdraw::wideLine(c, x, y, x, y - s * 0.45f, s * 0.12f, white);
      fastdraw::wideLine(c, x, y, x + s * 0.32f, y + s * 0.1f, s * 0.14f, white);
      fastdraw::circle(c, x, y, s * 0.1f, white);
      break;
    }
    case Moth: {
      // Update 26 (the owner: it should say "Pet" with an icon): a paw
      // print, for whichever pet lives on this watch.
      const uint16_t pad = tint(0.95f, 0.25f, 1.0f);
      fastdraw::circle(c, x, y + s * 0.28f, s * 0.36f, pad);
      fastdraw::circle(c, x - s * 0.22f, y + s * 0.4f, s * 0.26f, pad);
      fastdraw::circle(c, x + s * 0.22f, y + s * 0.4f, s * 0.26f, pad);
      fastdraw::circle(c, x - s * 0.55f, y - s * 0.12f, s * 0.19f, pad);
      fastdraw::circle(c, x - s * 0.2f, y - s * 0.45f, s * 0.2f, pad);
      fastdraw::circle(c, x + s * 0.2f, y - s * 0.45f, s * 0.2f, pad);
      fastdraw::circle(c, x + s * 0.55f, y - s * 0.12f, s * 0.19f, pad);
      break;
    }
    case Learn: {
      // "abc" over "123": the one picture made of letters.
      c.setTextDatum(textdatum_t::middle_center);
      c.setTextColor(white);
      c.setFont(&fonts::FreeSansBold12pt7b);
      const float k = s / 34.0f;
      c.setTextSize(k > 0.6f ? k : 0.6f);
      c.drawString("abc", static_cast<int>(x), static_cast<int>(y - s * 0.3f));
      c.setTextColor(tint(0.15f, 0.6f, 1.0f));
      c.drawString("123", static_cast<int>(x), static_cast<int>(y + s * 0.38f));
      c.setTextSize(1);
      break;
    }
    case Games: {
      // A game pad.
      c.fillRoundRect(static_cast<int>(x - s * 0.85f), static_cast<int>(y - s * 0.38f), static_cast<int>(s * 1.7f),
                      static_cast<int>(s * 0.8f), static_cast<int>(s * 0.38f), white);
      c.fillRect(static_cast<int>(x - s * 0.6f), static_cast<int>(y - s * 0.07f), static_cast<int>(s * 0.38f),
                 static_cast<int>(s * 0.14f), back);
      c.fillRect(static_cast<int>(x - s * 0.48f), static_cast<int>(y - s * 0.19f), static_cast<int>(s * 0.14f),
                 static_cast<int>(s * 0.38f), back);
      fastdraw::circle(c, x + s * 0.36f, y - s * 0.1f, s * 0.1f, tint(0.0f, 0.8f, 0.9f));
      fastdraw::circle(c, x + s * 0.56f, y + s * 0.1f, s * 0.1f, tint(0.6f, 0.8f, 0.9f));
      break;
    }
    case Tree: {
      const uint16_t green = tint(0.36f, 0.75f, 0.7f);
      c.fillRect(static_cast<int>(x - s * 0.1f), static_cast<int>(y + s * 0.55f), static_cast<int>(s * 0.2f),
                 static_cast<int>(s * 0.3f), tint(0.07f, 0.6f, 0.5f));
      for (int k = 0; k < 3; ++k) {
        const float top = y - s * 0.6f + k * s * 0.35f;
        const float w = s * (0.38f + 0.2f * k);
        c.fillTriangle(static_cast<int>(x), static_cast<int>(top), static_cast<int>(x - w),
                       static_cast<int>(top + s * 0.55f), static_cast<int>(x + w), static_cast<int>(top + s * 0.55f),
                       green);
      }
      fastdraw::circle(c, x, y - s * 0.68f, s * 0.14f, tint(0.14f, 0.8f, 1.0f));
      fastdraw::circle(c, x - s * 0.2f, y + s * 0.05f, s * 0.07f, white);
      fastdraw::circle(c, x + s * 0.25f, y + s * 0.35f, s * 0.07f, white);
      break;
    }
    case Note: {
      fastdraw::circle(c, x - s * 0.38f, y + s * 0.45f, s * 0.24f, white);
      fastdraw::circle(c, x + s * 0.38f, y + s * 0.3f, s * 0.24f, white);
      fastdraw::wideLine(c, x - s * 0.17f, y + s * 0.45f, x - s * 0.17f, y - s * 0.55f, s * 0.12f, white);
      fastdraw::wideLine(c, x + s * 0.59f, y + s * 0.3f, x + s * 0.59f, y - s * 0.7f, s * 0.12f, white);
      fastdraw::wideLine(c, x - s * 0.17f, y - s * 0.55f, x + s * 0.59f, y - s * 0.7f, s * 0.22f, white);
      break;
    }
    case Flower: {
      const uint16_t petal = tint(0.92f, 0.45f, 1.0f);
      for (int k = 0; k < 5; ++k) {
        const float a = k * 2.0f * kPi / 5.0f;
        fastdraw::circle(c, x + std::sin(a) * s * 0.45f, y - std::cos(a) * s * 0.45f, s * 0.32f, petal);
      }
      fastdraw::circle(c, x, y, s * 0.28f, tint(0.13f, 0.85f, 1.0f));
      break;
    }
    case Torch: {
      // A flashlight shining a cone of light up and to the right (update 7).
      const float a = -0.8f, ca = std::cos(a), sa = std::sin(a);
      auto at = [&](float u, float v, float* px, float* py) {  // u along it, v across
        *px = x + ca * u * s - sa * v * s;
        *py = y + sa * u * s + ca * v * s;
      };
      float p0x, p0y, p1x, p1y, p2x, p2y;
      at(0.15f, -0.2f, &p0x, &p0y);
      at(0.95f, -0.55f, &p1x, &p1y);
      at(0.95f, 0.55f, &p2x, &p2y);
      c.fillTriangle(p0x, p0y, p1x, p1y, p2x, p2y, tint(0.14f, 0.45f, 0.75f));
      at(0.15f, 0.2f, &p1x, &p1y);
      c.fillTriangle(p0x, p0y, p1x, p1y, p2x, p2y, tint(0.14f, 0.45f, 0.75f));
      at(0.6f, 0.0f, &p0x, &p0y);
      fastdraw::circle(c, p0x, p0y, s * 0.2f, tint(0.14f, 0.25f, 1.0f));
      // The handle, the wider head and its bright glass.
      at(-0.7f, 0.0f, &p0x, &p0y);
      at(-0.05f, 0.0f, &p1x, &p1y);
      fastdraw::wideLine(c, p0x, p0y, p1x, p1y, s * 0.3f, tint(0.6f, 0.55f, 0.8f));
      at(-0.05f, 0.0f, &p0x, &p0y);
      at(0.12f, 0.0f, &p1x, &p1y);
      fastdraw::wideLine(c, p0x, p0y, p1x, p1y, s * 0.46f, tint(0.6f, 0.6f, 0.9f));
      at(0.15f, 0.0f, &p0x, &p0y);
      fastdraw::circle(c, p0x, p0y, s * 0.17f, tint(0.14f, 0.15f, 1.0f));
      at(-0.4f, 0.0f, &p0x, &p0y);
      fastdraw::circle(c, p0x, p0y, s * 0.07f, tint(0.0f, 0.7f, 0.95f));  // the switch
      break;
    }
    case Moon: {
      fastdraw::circle(c, x - s * 0.05f, y, s * 0.7f, tint(0.14f, 0.35f, 1.0f));
      fastdraw::circle(c, x + s * 0.3f, y - s * 0.2f, s * 0.58f, back);
      fastdraw::circle(c, x + s * 0.62f, y + s * 0.45f, s * 0.07f, white);
      fastdraw::circle(c, x + s * 0.45f, y - s * 0.7f, s * 0.05f, white);
      break;
    }
    case Timer: {
      // A stopwatch, for the grown-ups' tools.
      c.fillRect(static_cast<int>(x - s * 0.12f), static_cast<int>(y - s * 0.88f), static_cast<int>(s * 0.24f),
                 static_cast<int>(s * 0.2f), white);
      fastdraw::circle(c, x, y + s * 0.08f, s * 0.7f, white);
      fastdraw::circle(c, x, y + s * 0.08f, s * 0.56f, back);
      fastdraw::wideLine(c, x, y + s * 0.08f, x + s * 0.25f, y - s * 0.25f, s * 0.12f, white);
      fastdraw::circle(c, x, y + s * 0.08f, s * 0.08f, white);
      break;
    }
    case Gear: {
      for (int k = 0; k < 8; ++k) {
        const float a = k * kPi / 4.0f;
        fastdraw::circle(c, x + std::sin(a) * s * 0.62f, y - std::cos(a) * s * 0.62f, s * 0.17f, white);
      }
      fastdraw::circle(c, x, y, s * 0.6f, white);
      fastdraw::circle(c, x, y, s * 0.24f, back);
      break;
    }
    case Sun: {
      // Kind Words (update 34): a smiling sun with a heart.
      for (int k = 0; k < 8; ++k) {
        const float a = k * kPi / 4.0f;
        fastdraw::wideLine(c, x + std::sin(a) * s * 0.62f, y - std::cos(a) * s * 0.62f, x + std::sin(a) * s * 0.88f,
                           y - std::cos(a) * s * 0.88f, s * 0.13f, tint(0.13f, 0.7f, 1.0f));
      }
      fastdraw::circle(c, x, y, s * 0.5f, tint(0.13f, 0.6f, 1.0f));
      fastdraw::circle(c, x - s * 0.17f, y - s * 0.1f, s * 0.06f, tint(0.07f, 0.8f, 0.4f));
      fastdraw::circle(c, x + s * 0.17f, y - s * 0.1f, s * 0.06f, tint(0.07f, 0.8f, 0.4f));
      for (int k = 0; k <= 6; ++k) {
        const float a = 0.5f + (kPi - 1.0f) * k / 6.0f;
        fastdraw::circle(c, x + std::cos(a) * s * 0.22f, y + s * 0.05f + std::sin(a) * s * 0.18f, s * 0.045f,
                         tint(0.07f, 0.8f, 0.4f));
      }
      break;
    }
    case Flame: {
      // Fire (update 40): a flame, orange round yellow round a white heart.
      auto drop = [&](float k, float dy, uint16_t col) {
        const float r = s * 0.44f * k, by = y + s * 0.3f + dy;
        fastdraw::circle(c, x, by, r, col);
        c.fillTriangle(static_cast<int>(x + s * 0.06f * k), static_cast<int>(by - s * 1.15f * k),
                       static_cast<int>(x - r * 0.97f), static_cast<int>(by - r * 0.25f), static_cast<int>(x + r * 0.97f),
                       static_cast<int>(by - r * 0.25f), col);
      };
      drop(1.0f, 0.0f, tint(0.05f, 0.85f, 1.0f));
      drop(0.62f, s * 0.12f, tint(0.12f, 0.8f, 1.0f));
      drop(0.3f, s * 0.22f, tint(0.14f, 0.25f, 1.0f));
      break;
    }
    default:
      break;
  }
}
