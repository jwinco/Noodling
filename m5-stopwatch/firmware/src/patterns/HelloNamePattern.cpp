#include "patterns/HelloNamePattern.h"

#include <cmath>
#include <cstring>

#include "patterns/fastdraw.h"
#include "patterns/rampage/xmas.h"

using namespace xmas;

namespace {
constexpr float kHues[] = {0.99f, 0.6f, 0.36f, 0.78f, 0.07f};
constexpr int kHueCount = sizeof(kHues) / sizeof(kHues[0]);
}  // namespace

void HelloNamePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  time_ = 0.0f;
  sinceBeat_ = 10.0f;
  sinceTick_ = 0.0f;
  ticks_ = 0;
  hue_ = hueTarget_ = kHues[0];
}

void HelloNamePattern::render(M5Canvas& c, const FrameInfo& frame) {
  const float dt = frame.dt;
  beat_.update(dt, frame.audio);
  time_ += dt;
  sinceBeat_ += dt;
  sinceTick_ += dt;
  bool tick = false;
  if (beat_.beat()) {
    sinceBeat_ = 0.0f;
    tick = true;
  } else if (sinceBeat_ > 2.0f && sinceTick_ > 0.6f) {
    tick = true;  // a soft tick of its own in silence
  }
  if (tick) {
    ++ticks_;
    sinceTick_ = 0.0f;
    if (ticks_ % 16 == 0) hueTarget_ = kHues[(ticks_ / 16) % kHueCount];
  }
  float d = hueTarget_ - hue_;
  d -= std::round(d);
  hue_ += d * (1.0f - std::exp(-dt / 0.4f));
  const float p = sinceBeat_ < 2.0f ? beat_.pulse() : 0.4f * std::exp(-sinceTick_ / 0.25f);

  c.fillScreen(TFT_BLACK);
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  // The sticker hops on the kick and bobs gently between.
  const float s = 1.0f + 0.05f * p;
  const float w = R * 1.5f * s, h = R * 1.05f * s;
  const float x0 = cx - w * 0.5f, y0 = cy - h * 0.5f - R * 0.04f * p + R * 0.015f * std::sin(time_ * 1.3f);
  const float corner = R * 0.09f;
  const uint16_t band = hsv(hue_, 0.85f, 0.72f + 0.28f * p);
  // A soft glow round it, brighter on the kick.
  c.fillRoundRect(fastdraw::px(x0 - 6), fastdraw::px(y0 - 6), fastdraw::px(w + 12), fastdraw::px(h + 12),
                  fastdraw::px(corner + 6), hsv(hue_, 0.8f, 0.12f + 0.2f * p));
  c.fillRoundRect(fastdraw::px(x0), fastdraw::px(y0), fastdraw::px(w), fastdraw::px(h), fastdraw::px(corner), band);
  // The white writing panel, and the strip of colour along the bottom.
  const float top = h * 0.36f, bottom = h * 0.09f;
  c.fillRect(fastdraw::px(x0), fastdraw::px(y0 + top), fastdraw::px(w), fastdraw::px(h - top - bottom), white(0.97f));
  const float sc = R / 233.0f;
  word(c, "HELLO", cx, y0 + h * 0.13f, 1.05f * sc * s, white(1.0f), &fonts::FreeSansBold24pt7b);
  word(c, "my name is", cx, y0 + h * 0.285f, 0.8f * sc * s, white(1.0f), &fonts::FreeSansBold12pt7b);

  // The name, as big as fits, in marker ink that glows on the kick.
  const char* name = frame.name != nullptr ? frame.name : "";
  const float midY = y0 + top + (h - top - bottom) * 0.5f;
  c.setFont(&fonts::FreeSansBoldOblique24pt7b);
  c.setTextSize(1.0f);
  const float textW = static_cast<float>(c.textWidth(name));
  float size = textW > 0.0f ? (w * 0.86f) / textW : 1.0f;
  if (size > 1.6f * sc) size = 1.6f * sc;
  size *= s;
  const uint16_t ink = hsv(0.62f, 0.9f, 0.25f + 0.35f * p);
  word(c, name, cx + 2, midY + 2, size, white(0.75f), &fonts::FreeSansBoldOblique24pt7b);
  word(c, name, cx, midY, size, ink, &fonts::FreeSansBoldOblique24pt7b);
  // An underline scribble that draws itself across each bar.
  const float drawn = std::fmod(static_cast<float>(ticks_ % 4) + (sinceBeat_ < 2.0f ? beat_.phase() : 0.0f), 4.0f) / 4.0f;
  const float ux0 = cx - w * 0.36f, ux1 = cx + w * 0.36f, uy = midY + h * 0.2f;
  float lx = ux0, ly = uy;
  for (int i = 1; i <= 24; ++i) {
    const float t = static_cast<float>(i) / 24;
    if (t > drawn) break;
    const float x = ux0 + (ux1 - ux0) * t, y = uy + R * 0.012f * std::sin(t * 19.0f);
    fastdraw::wideLine(c, lx, ly, x, y, 3.0f, hsv(hue_, 0.9f, 0.6f));
    lx = x, ly = y;
  }
  // Doodles in the corners of the panel: a heart and a star, popping on
  // alternate kicks.
  const bool even = ticks_ % 2 == 0;
  heart(c, x0 + w * 0.08f, y0 + top + R * 0.08f, R * (0.07f + (even ? 0.04f * p : 0.0f)), hsv(hue_, 0.8f, 0.8f));
  snowflake(c, x0 + w * 0.92f, y0 + top + R * 0.08f, R * (0.04f + (even ? 0.0f : 0.03f * p)), time_ * 0.5f,
            hsv(0.13f, 0.8f, 0.9f), 2.0f);
  // Glitter round the sticker on the kick.
  if (p > 0.05f) {
    for (int i = 0; i < 12; ++i) {
      const float a = kTwoPi * i / 12 + ticks_ * 0.4f;
      const float r = R * (0.92f + 0.04f * rnd(i + ticks_));
      c.fillCircle(fastdraw::px(cx + r * std::cos(a)), fastdraw::px(cy + r * std::sin(a)), fastdraw::px(2.0f + 3.0f * p),
                   hsv(hue_ + 0.1f * (i % 3), 0.5f, p));
    }
  }
}
