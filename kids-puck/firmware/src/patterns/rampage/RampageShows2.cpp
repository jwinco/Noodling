#include <cmath>
#include <cstdio>
#include <cstring>

#include "patterns/easing.h"
#include "patterns/rampage/RampageShows.h"
#include "patterns/rampage/xmas.h"
#include "patterns/fastdraw.h"

using namespace xmas;

namespace {

constexpr int kMotifRows = 7;
const char* const kReindeer[kMotifRows] = {"#...#....", ".#.#.....", "..##.....", "..#######", "...######", "...#...#.", "...#...#."};
const char* const kFlake[kMotifRows] = {"#..#..#..", ".#.#.#...", "..###....", "#######..", "..###....", ".#.#.#...", "#..#..#.."};
const char* const kTree[kMotifRows] = {"...#.....", "..###....", ".#####...", "..###....", ".#####...", "#######..", "...#....."};
const char* const kHeart[kMotifRows] = {".##.##...", "#######..", "#######..", ".#####...", "..###....", "...#.....", "........."};

}  // namespace

void SweaterPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const float cell = R * 0.072f;
  scroll_ += frame.dt * cell * 1.5f;  // steady, a row and a half a second
  const bool swap = (ticks_ / 4) % 2 == 1;  // every four beats red and green trade places
  const int cols = static_cast<int>(c.width() / cell) + 2;
  const int rows = static_cast<int>(c.height() / cell) + 2;
  const int first = static_cast<int>(scroll_ / cell);
  const float off = std::fmod(scroll_, cell);
  struct Band {
    const char* const* motif;
    float bgHue, bgSat, inkHue, inkSat;
  };
  const Band bands[] = {
      {kReindeer, 0.36f, 0.85f, 0.0f, 0.0f},
      {nullptr, 0.99f, 0.9f, 0.0f, 0.0f},  // zigzag
      {kFlake, 0.99f, 0.9f, 0.0f, 0.0f},
      {kTree, 0.62f, 0.8f, 0.36f, 0.85f},
      {nullptr, 0.36f, 0.85f, 0.99f, 0.9f},
      {kHeart, 0.0f, 0.0f, 0.99f, 0.9f},
  };
  constexpr int kBandRows = 9, kBands = 6;
  c.fillScreen(hsv(0.0f, 0.0f, 0.04f));  // the yarn's shadow between stitches
  for (int r = 0; r < rows; ++r) {
    const int row = first - r;  // scrolls downward
    const int band = ((row / kBandRows) % kBands + kBands) % kBands;
    const int in = ((row % kBandRows) + kBandRows) % kBandRows;
    const Band& b = bands[band];
    const float y = c.height() - (r + 1) * cell + off;
    for (int col = 0; col < cols; ++col) {
      bool ink;
      if (in == 0 || in == kBandRows - 1) {
        ink = (col + in) % 2 == 0;
      } else if (b.motif == nullptr) {
        ink = ((col + in * (band == 1 ? 1 : -1)) % 6 + 6) % 6 < 2;
      } else {
        ink = b.motif[in - 1][col % 9] == '#';
      }
      float hue = ink ? b.inkHue : b.bgHue;
      const float sat = ink ? b.inkSat : b.bgSat;
      if (swap && sat > 0.5f) hue = hue > 0.9f || hue < 0.1f ? 0.36f : (hue > 0.3f && hue < 0.4f ? 0.99f : hue);
      const float v = ink ? 0.75f + 0.25f * p : (sat < 0.1f ? 0.8f : 0.5f) + 0.1f * p;
      const float x = col * cell;
      c.fillRoundRect(px(x) + 1, px(y) + 1, px(cell) - 2, px(cell) - 2, 3, hsv(hue, sat, v));
    }
  }
}

// ---------------------------------------------------------- santa belly ---

void BellyPattern::start() {
  wobble_ = 0.0f;
  speed_ = 0.0f;
}

void BellyPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float dt = frame.dt;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  if (tick_) speed_ += 3.0f * (0.5f + beat_.bass());
  speed_ += (-90.0f * wobble_ - 7.0f * speed_) * dt;  // a jelly spring
  wobble_ += speed_ * dt;
  const float w = wobble_ < -0.25f ? -0.25f : (wobble_ > 0.25f ? 0.25f : wobble_);

  c.fillScreen(hsv(0.99f, 0.9f, 0.45f + 0.1f * p));
  const float by = cy + R * 0.12f;
  const float rx = R * 0.86f * (1.0f + 0.35f * w), ry = R * 0.72f * (1.0f - 0.35f * w);
  c.fillEllipse(px(cx), px(by), px(rx), px(ry), red(0.9f + 0.1f * p));
  c.fillEllipse(px(cx - rx * 0.35f), px(by - ry * 0.4f), px(rx * 0.3f), px(ry * 0.22f), hsv(0.99f, 0.7f, 0.95f));
  // Buttons above the belt.
  for (int k = 0; k < 2; ++k) {
    c.fillCircle(px(cx), px(by - ry * (0.45f + 0.3f * k)), px(R * 0.045f), TFT_BLACK);
  }
  // The belt and its buckle, shining on the kick.
  const float beltH = ry * 0.3f;
  c.fillRect(px(cx - rx * 1.05f), px(by - beltH / 2), px(rx * 2.1f), px(beltH), hsv(0.0f, 0.0f, 0.08f));
  const float bw = beltH * 1.4f;
  c.fillRect(px(cx - bw / 2), px(by - beltH * 0.7f), px(bw), px(beltH * 1.4f), gold(0.75f + 0.25f * p));
  c.fillRect(px(cx - bw / 2 + beltH * 0.25f), px(by - beltH * 0.45f), px(bw - beltH * 0.5f), px(beltH * 0.9f), hsv(0.0f, 0.0f, 0.08f));
  c.fillRect(px(cx - beltH * 0.08f), px(by - beltH * 0.45f), px(beltH * 0.16f), px(beltH * 0.9f), gold(0.9f));
  // Fur along the bottom.
  for (int i = 0; i < 14; ++i) {
    const float x = cx - R * 1.05f + R * 2.1f * i / 13.0f;
    c.fillCircle(px(x), px(cy + R * 0.92f + R * 0.02f * std::sin(i * 2.0f + time_)), px(R * 0.13f), white(0.92f));
  }
  if (ticks_ % 4 == 0 && sinceTick_ < 0.9f) {
    const float f = sinceTick_ / 0.9f;
    loudWord(c, "HO HO HO", cx, cy - R * (0.55f + 0.15f * f), 1.0f, white(1.0f - 0.5f * f), red(0.4f));
  }
}

// ----------------------------------------------------- reindeer stampede ---

namespace {

// A reindeer facing right, `s` pixels to its body length, galloping at
// `phase` (0 to 1 a stride).
void reindeer(M5Canvas& c, float x, float y, float s, float phase, uint16_t colour, bool rudolph, float glow) {
  const float g = kTwoPi * phase;
  for (int leg = 0; leg < 4; ++leg) {
    const float hip = x + s * (leg < 2 ? 0.3f : -0.3f);
    const float swing = 0.6f * std::sin(g + (leg % 2) * kPi + (leg < 2 ? 0.0f : 0.8f));
    fastdraw::wideLine(c, hip, y, hip + s * 0.45f * std::sin(swing), y + s * 0.45f * std::cos(swing), s * 0.06f + 1.0f, colour);
  }
  c.fillEllipse(px(x), px(y - s * 0.05f), px(s * 0.5f), px(s * 0.2f), colour);
  const float nx = x + s * 0.55f, ny = y - s * 0.45f;
  fastdraw::wideLine(c, x + s * 0.35f, y - s * 0.1f, nx, ny, s * 0.14f, colour);
  c.fillEllipse(px(nx + s * 0.1f), px(ny), px(s * 0.18f), px(s * 0.1f), colour);
  for (int k = 0; k < 2; ++k) {  // antlers
    const float ax = nx - s * 0.02f - k * s * 0.08f, ay = ny - s * 0.08f;
    fastdraw::wideLine(c, ax, ay, ax - s * 0.12f, ay - s * 0.35f, 2.0f, colour);
    fastdraw::wideLine(c, ax - s * 0.06f, ay - s * 0.18f, ax + s * 0.06f, ay - s * 0.3f, 2.0f, colour);
  }
  if (rudolph) {
    c.fillCircle(px(nx + s * 0.28f), px(ny), px(s * (0.12f + 0.12f * glow)), hsv(0.0f, 0.9f, 0.25f + 0.3f * glow));
    c.fillCircle(px(nx + s * 0.28f), px(ny), px(s * 0.07f) + 1, hsv(0.0f, 0.95f, 0.8f + 0.2f * glow));
  }
}

}  // namespace

void StampedePattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  run_ += frame.dt * R * 0.32f;  // steady across the sky
  c.fillScreen(TFT_BLACK);  // a black sky, so the scene floats
  for (int i = 0; i < 50; ++i) {
    const float tw = 0.3f + 0.7f * std::fabs(std::sin(time_ * (0.7f + rnd(i)) + i));
    c.fillCircle(px(rnd(i * 2) * c.width()), px(rnd(i * 2 + 1) * c.height() * 0.7f), rnd(i * 9) > 0.8f ? 2 : 1,
                 white(tw * (0.5f + 0.5f * p)));
  }
  c.fillCircle(px(cx + R * 0.3f), px(cy - R * 0.42f), px(R * 0.26f), hsv(0.13f, 0.15f, 0.92f));
  c.fillCircle(px(cx + R * 0.38f), px(cy - R * 0.48f), px(R * 0.05f), hsv(0.13f, 0.15f, 0.8f));

  const float s = R * 0.22f;
  const float teamLen = s * 1.25f * 6 + s * 1.8f;
  const float span = c.width() + teamLen;
  const float head = std::fmod(run_, span) - s;  // the front of the team, coming in from the left
  const float stride = beat_.phase();
  const float fly = cy + R * 0.05f;
  // Sparkles trailing behind the sleigh.
  const float sleighX = head - teamLen + s;
  for (int i = 0; i < 20; ++i) {
    const float u = i / 20.0f;
    c.fillCircle(px(sleighX - u * R * 0.9f), px(fly + R * 0.12f + R * 0.06f * std::sin(u * 9.0f + time_ * 4.0f)), 2,
                 gold((1.0f - u) * (0.5f + 0.5f * p)));
  }
  // The sleigh, with a sack of presents.
  c.fillRoundRect(px(sleighX - s * 0.6f), px(fly - s * 0.2f), px(s * 1.4f), px(s * 0.45f), px(s * 0.15f), red(1.0f));
  fastdraw::wideLine(c, sleighX - s * 0.7f, fly + s * 0.35f, sleighX + s * 0.9f, fly + s * 0.35f, 3.0f, gold(0.9f));
  c.fillCircle(px(sleighX - s * 0.2f), px(fly - s * 0.35f), px(s * 0.3f), hsv(0.08f, 0.6f, 0.55f));
  c.fillCircle(px(sleighX + s * 0.35f), px(fly - s * 0.3f), px(s * 0.18f), red(0.9f));
  c.fillCircle(px(sleighX + s * 0.35f), px(fly - s * 0.5f), px(s * 0.1f), white());
  for (int i = 0; i < 6; ++i) {
    const float x = head - (5 - i) * s * 1.25f;
    const float bob = R * 0.025f * std::sin(kTwoPi * (stride + i * 0.12f));
    if (i < 5) fastdraw::wideLine(c, x + s * 0.4f, fly + bob, x + s * 1.25f - s * 0.4f, fly, 1.5f, gold(0.6f));
    reindeer(c, x, fly + bob, s, stride + i * 0.12f, hsv(0.07f, 0.6f, 0.5f + 0.15f * p), i == 5, p);
  }
  fastdraw::wideLine(c, sleighX + s * 0.8f, fly, head - 5 * s * 1.25f - s * 0.4f, fly, 1.5f, gold(0.6f));
}

// ----------------------------------------------------------- unwrap me ---

void UnwrapPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const int stage = static_cast<int>(ticks_ % 16);
  easing::toward(undone_, stage / 15.0f, frame.dt, stage == 0 ? 0.02f : 0.1f);
  const bool burst = stage == 15 || (stage == 0 && ticks_ >= 16 && sinceTick_ < 0.3f);
  c.fillScreen(burst ? hsv(0.9f, 0.8f, 0.15f) : TFT_BLACK);

  const float w = R * (0.92f + 0.04f * p), h = R * 0.78f, y = cy + R * 0.12f;
  if (!burst) {
    // The box, gold polka dots on red.
    c.fillRect(px(cx - w / 2), px(y - h / 2), px(w), px(h), red(0.9f));
    for (int i = 0; i < 5; ++i) {
      for (int j = 0; j < 4; ++j) {
        c.fillCircle(px(cx - w / 2 + w * (i + 0.5f) / 5), px(y - h / 2 + h * (j + 0.5f) / 4), px(R * 0.03f), gold(0.6f + 0.3f * p));
      }
    }
    // The ribbon slides off as it comes undone.
    const float rw = w * 0.16f;
    const float slide = undone_ * R * 1.2f;
    c.fillRect(px(cx - rw / 2 + slide), px(y - h / 2), px(rw), px(h), gold(0.9f));
    c.fillRect(px(cx - w / 2), px(y - rw / 2 + slide * 0.6f), px(w), px(rw), gold(0.9f));
    const float bow = 1.0f - undone_;
    if (bow > 0.05f) {
      shapes::fillPetal(c, cx + slide, y - h / 2, -kPi * 0.8f, w * 0.45f * bow, w * 0.3f * bow, gold(1.0f), 1.0f, 0.5f);
      shapes::fillPetal(c, cx + slide, y - h / 2, -kPi * 0.2f, w * 0.45f * bow, w * 0.3f * bow, gold(1.0f), 1.0f, 0.5f);
      c.fillCircle(px(cx + slide), px(y - h / 2), px(w * 0.08f * bow) + 1, gold(1.0f));
    }
    char left[24];
    std::snprintf(left, sizeof(left), "%d", 16 - stage);
    word(c, "OPEN IT!", cx, cy - R * 0.62f, 1.0f, white(0.6f + 0.4f * p), &fonts::FreeSansBold18pt7b);
    word(c, left, cx, cy + R * 0.7f, 1.0f, white(0.5f), &fonts::FreeSansBold12pt7b);
  } else {
    const float f = stage == 15 ? std::fmin(1.0f, sinceTick_ / 0.5f) : 1.0f;
    for (int i = 0; i < 60; ++i) {
      const float a = kTwoPi * rnd(i * 3), r = R * (0.1f + 0.95f * f * (0.5f + 0.5f * rnd(i * 3 + 1)));
      const float x = cx + r * std::cos(a), yy = cy + r * std::sin(a);
      c.fillRect(px(x), px(yy), 6, 4, hsv(rnd(i * 7), 0.8f, 1.0f));
    }
    heart(c, cx, cy - R * 0.05f, R * 0.7f * (0.6f + 0.4f * f), hsv(0.97f, 0.8f, 1.0f));
    loudWord(c, "XOXO", cx, cy - R * 0.08f, 1.0f, white(), hsv(0.95f, 0.9f, 0.3f));
  }
}
