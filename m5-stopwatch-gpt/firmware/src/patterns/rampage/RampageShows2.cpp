#include <cmath>
#include <cstdio>
#include <cstring>

#include "patterns/easing.h"
#include "patterns/rampage/RampageShows.h"
#include "patterns/rampage/xmas.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

using namespace xmas;

// ------------------------------------------------------------- krampus ---

namespace {

// A glowing eye: an almond with a slit pupil, `open` 0 to 1.
void eye(M5Canvas& c, float x, float y, float w, float open, float glow) {
  if (open < 0.05f) {
    c.drawWideLine(x - w, y, x + w, y, 2.0f, hsv(0.0f, 0.9f, 0.4f * glow));
    return;
  }
  c.fillEllipse(px(x), px(y), px(w * 1.5f), px(w * open), hsv(0.0f, 0.95f, 0.18f * glow));
  c.fillEllipse(px(x), px(y), px(w), px(w * 0.5f * open) + 1, hsv(0.03f + 0.04f * glow, 0.95f, 0.6f + 0.4f * glow));
  shapes::fillAlmond(c, x, y, w * 0.45f * open + 1.0f, w * 0.09f + 1.0f, TFT_BLACK);
}

}  // namespace

void KrampusPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  c.fillScreen(TFT_BLACK);

  // Eyes in the dark all round, each pair opening now and then on a beat.
  for (int i = 0; i < 9; ++i) {
    const float a = kTwoPi * rnd(i * 3 + 1), r = R * (0.62f + 0.25f * rnd(i * 3 + 2));
    const float x = cx + r * std::cos(a), y = cy + r * std::sin(a);
    const bool open = (ticks_ + i * 3) % 7 < 2;
    if (!open) continue;
    const float w = R * (0.03f + 0.02f * rnd(i));
    const float o = std::fmin(1.0f, sinceTick_ * 6.0f);
    eye(c, x - w * 1.6f, y, w, o, 0.5f * p + 0.3f);
    eye(c, x + w * 1.6f, y, w, o, 0.5f * p + 0.3f);
  }

  // The horns.
  for (int s = -1; s <= 1; s += 2) {
    float lx = cx + s * R * 0.2f, ly = cy - R * 0.32f;
    for (int i = 1; i <= 14; ++i) {
      const float u = i / 14.0f;
      const float x = cx + s * R * (0.2f + 0.42f * u + 0.1f * std::sin(u * kPi));
      const float y = cy - R * (0.32f + 0.5f * u) + R * 0.18f * u * u;
      c.drawWideLine(lx, ly, x, y, R * 0.09f * (1.0f - u) + 2.0f, hsv(0.07f, 0.35f, 0.22f + 0.05f * (i % 2)));
      lx = x, ly = y;
    }
  }

  // Krampus's own eyes, blinking every eighth beat.
  float open = 1.0f;
  if (ticks_ % 8 == 7) open = std::fabs(1.0f - 2.0f * std::fmin(1.0f, sinceTick_ / 0.3f));
  const float w = R * 0.14f * (1.0f + 0.08f * p);
  eye(c, cx - R * 0.24f, cy - R * 0.05f, w, open, p);
  eye(c, cx + R * .24f, cy - R * .05f, w, open, p);
  if (frame.galleryVariant && open > .15f) {
    for (int side : {-1, 1}) {
      const float x = cx + side * R * .24f;
      const float tension = .057f + .025f * std::sin(time_ * .81f + side) + .029f * p;
      c.drawWideLine(x - side * w * .72f, cy - R * .13f, x + side * w * .96f,
                     cy - R * (.13f + tension), w * .09f, hsv(.01f, .82f, .44f + .24f * p));
      c.fillSmoothCircle(x - w * .26f, cy - R * .066f, 1.8f + p, gold(.51f + .44f * p));
    }
  }

  // A grin that shows its teeth on the kick.
  const float my = cy + R * 0.3f;
  float lx = cx - R * 0.35f, ly = my;
  for (int i = 1; i <= 12; ++i) {
    const float u = i / 12.0f;
    const float x = cx - R * 0.35f + R * 0.7f * u, y = my + R * 0.1f * std::sin(u * kPi);
    c.drawWideLine(lx, ly, x, y, 3.0f + 5.0f * p, hsv(0.0f, 0.9f, 0.35f + 0.4f * p));
    lx = x, ly = y;
  }
  if (p > 0.15f) {
    for (int i = 0; i < 8; ++i) {
      const float u = (i + 0.5f) / 8.0f;
      const float x = cx - R * 0.35f + R * 0.7f * u, y = my + R * 0.1f * std::sin(u * kPi);
      c.fillTriangle(px(x - R * 0.03f), px(y), px(x + R * 0.03f), px(y), px(x), px(y + R * 0.08f * p * (i % 2 ? 1.0f : 0.6f)),
                     white(0.9f));
    }
  }
  if (ticks_ % 16 < 2 && ticks_ >= 16) {
    word(c, "been naughty?", cx, cy + R * 0.66f, 1.0f, hsv(0.0f, 0.9f, 0.7f), &fonts::FreeSansBoldOblique12pt7b);
  }
}

// --------------------------------------------------------- grinch heart ---

void GrinchHeartPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const int stage = static_cast<int>(ticks_ % 4);  // 0 small, then three sizes bigger
  const float sizes[] = {1.0f, 1.4f, 1.85f, 2.4f};
  easing::toward(size_, sizes[stage], frame.dt, stage == 0 ? 0.03f : 0.08f);

  // On black, so the heart floats. The Grinch's green is a furry glow round
  // it that swells on the beat.
  c.fillScreen(TFT_BLACK);
  const float g = R * 0.36f * size_ * (1.0f + 0.07f * p);
  for (int i = 0; i < 48; ++i) {
    const float a = kTwoPi * i / 48 + 0.15f * std::sin(time_ * 1.5f + i);
    const float r0 = g * (1.05f + 0.1f * rnd(i)), r1 = r0 + g * (0.18f + 0.12f * p);
    c.drawWideLine(cx + r0 * std::cos(a), cy + r0 * std::sin(a), cx + r1 * std::cos(a + 0.2f), cy + r1 * std::sin(a + 0.2f),
                   2.0f, hsv(0.27f, 0.75f, 0.45f + 0.35f * p));
  }
  // The burst as it goes back to small.
  if (stage == 0 && ticks_ >= 4 && sinceTick_ < 0.8f) {
    const float f = sinceTick_ / 0.8f;
    for (int i = 0; i < 24; ++i) {
      const float a = kTwoPi * i / 24 + rnd(i);
      const float r = R * (0.2f + 0.8f * f);
      heart(c, cx + r * std::cos(a), cy + r * std::sin(a), R * 0.1f * (1.0f - f) + 2.0f, hsv(0.98f, 0.8f, 1.0f - f * 0.5f));
    }
  }
  const float s = R * 0.36f * size_ * (1.0f + 0.07f * p);
  heart(c, cx, cy - s * 0.05f, s * 1.06f, white(0.9f));
  heart(c, cx, cy - s * .05f, s, red(1.f));
  if (frame.galleryVariant) {
    for (int layer = 7; layer >= 1; --layer) {
      const float u = layer / 7.f;
      heart(c, cx - s * .074f * (1.f - u), cy - s * (.06f + .17f * (1.f - u)),
            s * (.31f + .63f * u), hsv(.97f + .07f * (1.f - u), .89f - .49f * (1.f - u), .59f + .36f * (1.f - u)));
    }
  }
  c.fillEllipse(px(cx - s * 0.28f), px(cy - s * 0.3f), px(s * 0.1f), px(s * 0.06f), white(0.8f));
  const char* label[] = {"", "ONE SIZE", "TWO SIZES", "THREE SIZES!"};
  if (stage > 0) loudWord(c, label[stage], cx, cy + R * 0.72f, 1.0f, white(), green(0.4f), &fonts::FreeSansBold12pt7b);
}

// -------------------------------------------------------- ugly sweater ---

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
  c.fillScreen(frame.galleryVariant ? TFT_BLACK : hsv(0.f, 0.f, .04f));  // the yarn's shadow between stitches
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
#ifndef TOTEM_VISUALIZERS_ONLY
      if (frame.galleryVariant) {
        const float dx = x + .5f * cell - cx, dy = y + .5f * cell - cy;
        if (dx * dx + dy * dy > R * R * .72f) continue;
        const auto& knit = gpt::art::knit;
        const int tx = (col * 3) % knit.width;
        const int ty = ((row % knit.height) + knit.height) % knit.height;
        const lgfx::rgb565_t strand{knit.palette[knit.indices[ty * knit.width + tx]]};
        const float depth = .52f + .48f * strand.G8() / 255.f;
        const float a = cell * .11f, b = cell * .67f;
        c.drawWideLine(x + a, y + a, x + cell * .5f, y + b, cell * .19f, hsv(hue, sat, v * depth));
        c.drawWideLine(x + cell - a, y + a, x + cell * .5f, y + b, cell * .19f, hsv(hue, sat * .83f, v));
        continue;
      }
#endif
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

  c.fillScreen(frame.galleryVariant ? TFT_BLACK : hsv(.99f, .9f, .45f + .1f * p));
  const float by = cy + R * 0.12f;
  const float rx = R * 0.86f * (1.0f + 0.35f * w), ry = R * 0.72f * (1.0f - 0.35f * w);
#ifndef TOTEM_VISUALIZERS_ONLY
  if (frame.galleryVariant) {
    gpt::art::draw(c, gpt::art::santaBelt, {cx, by}, {1.84f * rx, 1.86f * ry},
                   w * .18f, gold(.73f), .06f + .10f * p);
  } else
#endif
  {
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
void reindeer(M5Canvas& c, float x, float y, float s, float phase, uint16_t colour, bool rudolph, float glow, bool enhanced) {
  const float g = kTwoPi * phase;
  for (int leg = 0; leg < 4; ++leg) {
    const float hip = x + s * (leg < 2 ? 0.3f : -0.3f);
    const float swing = 0.6f * std::sin(g + (leg % 2) * kPi + (leg < 2 ? 0.0f : 0.8f));
    c.drawWideLine(hip, y, hip + s * 0.45f * std::sin(swing), y + s * 0.45f * std::cos(swing), s * 0.06f + 1.0f, colour);
  }
  const float nx = x + s * .55f, ny = y - s * .45f;
#ifndef TOTEM_VISUALIZERS_ONLY
  if (enhanced) {
    gpt::art::draw(c, gpt::art::reindeer, {x + .11f * s, y - .43f * s}, {1.49f * s, 1.29f * s},
                   .035f * std::sin(g), gold(.85f), .10f * glow);
  } else
#else
  (void)enhanced;
#endif
  {
    c.fillEllipse(px(x), px(y - s * 0.05f), px(s * 0.5f), px(s * 0.2f), colour);
    c.drawWideLine(x + s * 0.35f, y - s * 0.1f, nx, ny, s * 0.14f, colour);
    c.fillEllipse(px(nx + s * 0.1f), px(ny), px(s * 0.18f), px(s * 0.1f), colour);
    for (int k = 0; k < 2; ++k) {  // antlers
      const float ax = nx - s * 0.02f - k * s * 0.08f, ay = ny - s * 0.08f;
      c.drawWideLine(ax, ay, ax - s * 0.12f, ay - s * 0.35f, 2.0f, colour);
      c.drawWideLine(ax - s * 0.06f, ay - s * 0.18f, ax + s * 0.06f, ay - s * 0.3f, 2.0f, colour);
    }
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
  const float stride = frame.galleryVariant ? std::fmod(time_ * 1.70f, 1.f) : beat_.phase();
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
  c.drawWideLine(sleighX - s * 0.7f, fly + s * 0.35f, sleighX + s * 0.9f, fly + s * 0.35f, 3.0f, gold(0.9f));
  c.fillCircle(px(sleighX - s * 0.2f), px(fly - s * 0.35f), px(s * 0.3f), hsv(0.08f, 0.6f, 0.55f));
  c.fillCircle(px(sleighX + s * 0.35f), px(fly - s * 0.3f), px(s * 0.18f), red(0.9f));
  c.fillCircle(px(sleighX + s * 0.35f), px(fly - s * 0.5f), px(s * 0.1f), white());
  for (int i = 0; i < 6; ++i) {
    const float x = head - (5 - i) * s * 1.25f;
    const float bob = R * 0.025f * std::sin(kTwoPi * (stride + i * 0.12f));
    if (i < 5) c.drawWideLine(x + s * 0.4f, fly + bob, x + s * 1.25f - s * 0.4f, fly, 1.5f, gold(0.6f));
    reindeer(c, x, fly + bob, s, stride + i * 0.12f, hsv(0.07f, 0.6f, 0.5f + 0.15f * p), i == 5, p, frame.galleryVariant);
  }
  c.drawWideLine(sleighX + s * 0.8f, fly, head - 5 * s * 1.25f - s * 0.4f, fly, 1.5f, gold(0.6f));
}

// ----------------------------------------------------------- unwrap me ---

void UnwrapPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const int stage = static_cast<int>(ticks_ % 16);
  easing::toward(undone_, stage / 15.0f, frame.dt, stage == 0 ? 0.02f : 0.1f);
  const bool burst = stage == 15 || (stage == 0 && ticks_ >= 16 && sinceTick_ < 0.3f);
  c.fillScreen(burst && !frame.galleryVariant ? hsv(.90f, .8f, .15f) : TFT_BLACK);

  const float w = R * (0.92f + 0.04f * p), h = R * 0.78f, y = cy + R * 0.12f;
  if (!burst) {
    // The box, gold polka dots on red.
    c.fillRect(px(cx - w / 2), px(y - h / 2), px(w), px(h), red(0.9f));
    for (int i = 0; i < 5; ++i) {
      for (int j = 0; j < 4; ++j) {
        c.fillCircle(px(cx - w / 2 + w * (i + 0.5f) / 5), px(y - h / 2 + h * (j + 0.5f) / 4), px(R * 0.03f), gold(0.6f + 0.3f * p));
      }
    }
#ifndef TOTEM_VISUALIZERS_ONLY
    if (frame.galleryVariant && undone_ < .20f) {
      gpt::art::draw(c, gpt::art::foilGift, {cx, y}, {w, h}, .045f * std::sin(time_ * .93f),
                     gold(.76f), .07f + .08f * p);
    }
#endif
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
    word(c, "UNWRAP ME", cx, cy - R * 0.62f, 1.0f, white(0.6f + 0.4f * p), &fonts::FreeSansBold18pt7b);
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
