#include "patterns/rampage/RampageShows.h"

#include <cmath>

#include "patterns/easing.h"
#include "patterns/rampage/xmas.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

using namespace xmas;

void RampageShow::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  time_ = 0.0f;
  ticks_ = 0;
  tick_ = false;
  sinceTick_ = 0.0f;
  sinceBeat_ = 10.0f;
  pulse_ = 0.0f;
  start();
}

void RampageShow::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  time_ += frame.dt;
  sinceBeat_ += frame.dt;
  sinceTick_ += frame.dt;
  tick_ = false;
  if (beat_.beat()) {
    sinceBeat_ = 0.0f;
    tick_ = true;
  } else if (sinceBeat_ > 2.0f && sinceTick_ > 0.6f) {
    tick_ = true;  // no music to follow: a soft tick of its own
  }
  if (tick_) {
    ++ticks_;
    sinceTick_ = 0.0f;
  }
  pulse_ = sinceBeat_ < 2.0f ? beat_.pulse() : 0.4f * std::exp(-sinceTick_ / 0.25f);
  if (frame.galleryVariant && frame.gentleEffects) pulse_ *= .34f;
  draw(canvas, frame);
}

// ---------------------------------------------------------------- box ---

void BoxPattern::start() {
  pop_ = 0.0f;
  lid_ = 0.0f;
}

void BoxPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  // Every eighth beat the gift pops out for two beats.
  const bool out = ticks_ >= 8 && ticks_ % 8 < 2;
  easing::toward(pop_, out ? 1.0f : 0.0f, frame.dt, out ? 0.06f : 0.15f);
  easing::toward(lid_, out ? R * 1.1f : R * 0.05f * p, frame.dt, 0.05f);

  c.fillScreen(TFT_BLACK);
  // A ring of gold glints, turning steadily.
  for (int i = 0; i < 28; ++i) {
    const float a = time_ * 0.15f + kTwoPi * i / 28;
    const float tw = 0.4f + 0.6f * std::fabs(std::sin(time_ * 2.0f + i * 1.7f));
    c.fillCircle(px(cx + R * 0.9f * std::cos(a)), px(cy + R * 0.9f * std::sin(a)), px(R * 0.018f + R * 0.012f * p) + 1,
                 gold(tw * (0.5f + 0.5f * p)));
  }
  // Little presents going round.
  const uint16_t boxes[] = {green(), red(), hsv(0.58f, 0.8f, 0.8f), gold(0.9f)};
  for (int i = 0; i < 6; ++i) {
    const float a = -time_ * 0.3f + kTwoPi * i / 6;
    present(c, cx + R * 0.68f * std::cos(a), cy + R * 0.68f * std::sin(a), R * 0.14f, R * 0.13f, boxes[i % 4],
            white(0.9f), 0.0f, true);
  }

  const float bw = R * (0.80f + 0.05f * p), bh = R * 0.62f;
  const float by = cy + R * 0.22f - R * 0.05f * p;
  const float top = by - bh / 2 + bh * 0.22f;
  // The gift, rising out of the box: censored, of course.
  if (pop_ > 0.02f) {
    const float rise = pop_ * R * 0.5f;
    const float gy = top - rise + R * 0.12f;
    for (int i = 0; i < 12; ++i) {  // a burst behind it
      const float a = kTwoPi * i / 12 + time_;
      c.drawWideLine(cx + R * 0.15f * std::cos(a), gy + R * 0.15f * std::sin(a), cx + R * 0.45f * pop_ * std::cos(a),
                     gy + R * 0.45f * pop_ * std::sin(a), 3.0f, gold(pop_));
    }
    shapes::fillAlmond(c, cx, gy, R * 0.34f, R * 0.14f, hsv(0.78f, 0.75f, 0.75f), 0.8f);
    shapes::fillAlmond(c, cx - R * 0.03f, gy - R * 0.04f, R * 0.16f, R * 0.03f, hsv(0.78f, 0.4f, 0.95f), 1.0f);
    for (int k = -2; k <= 2; ++k) {
      shapes::fillPetal(c, cx, gy - R * 0.27f, -kPi / 2 + k * 0.45f, R * 0.12f, R * 0.07f, green(1.0f));
    }
    const float barY = gy - R * 0.02f;
    c.fillRect(px(cx - R * 0.34f), px(barY - R * 0.07f), px(R * 0.68f), px(R * 0.14f), TFT_BLACK);
    word(c, "CENSORED", cx, barY, 1.0f, white(), &fonts::FreeSansBold12pt7b);
  }
#ifndef TOTEM_VISUALIZERS_ONLY
  if (frame.galleryVariant && pop_ < .035f) {
    gpt::art::draw(c, gpt::art::foilGift, {cx, by}, {bw, bh * 1.28f}, .03f * std::sin(time_ * 1.7f),
                   gold(.74f), .07f + .09f * p);
  } else
#endif
  {
    present(c, cx, by, bw, bh, red(.85f + .15f * p), gold(.8f + .2f * p), lid_, true);
  }
  // The hole in the box, as in the sketch.
  c.fillCircle(px(cx + bw * 0.28f), px(by + bh * 0.12f), px(bw * 0.09f), hsv(0.95f, 0.9f, 0.15f));

  if (pop_ > 0.5f) {
    loudWord(c, "DICK IN A BOX", cx, cy + R * 0.74f, 1.0f, gold(), 0, &fonts::FreeSansBold12pt7b);
  } else {
    word(c, "A GIFT FOR YOU", cx, cy + R * 0.74f, 1.0f, white(0.5f + 0.4f * p), &fonts::FreeSansBold9pt7b);
  }
}

// ----------------------------------------------------------- ornament ---

void OrnamentPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  turn_ += frame.dt * 0.6f;  // steady
  const float hues[] = {0.99f, 0.36f, 0.58f, 0.85f};
  const float hue = hues[(ticks_ / 16) % 4];
  c.fillScreen(TFT_BLACK);

  // Flecks of light thrown off on each kick, flying out.
  const float fly = std::fmin(1.0f, sinceTick_ / 0.7f);
  for (int i = 0; i < 40; ++i) {
    const float a = turn_ * 0.3f + kTwoPi * rnd(i + ticks_ * 41);
    const float r = R * (0.5f + 0.55f * fly * (0.6f + 0.4f * rnd(i * 3 + ticks_)));
    c.fillCircle(px(cx + r * std::cos(a)), px(cy + r * std::sin(a)), px(R * 0.012f) + 1,
                 white((1.0f - fly) * (0.6f + 0.4f * rnd(i))));
  }
  for (int i = 0; i < 12; ++i) {  // beams
    const float a = turn_ * 0.25f + kTwoPi * i / 12;
    c.drawWideLine(cx, cy, cx + R * std::cos(a), cy + R * std::sin(a), 2.0f + 4.0f * p, hsv(hue, 0.3f, 0.12f + 0.5f * p));
  }

  const float rb = R * (.56f + .03f * p);
  const float by = cy + R * 0.08f;
#ifndef TOTEM_VISUALIZERS_ONLY
  if (frame.galleryVariant) {
    const float drift = .14f * std::sin(turn_ * .31f);
    gpt::art::draw(c, gpt::art::bauble, {cx, by}, {2.f * rb, 2.f * rb},
                   drift, hsv(hue, .49f, .66f), .11f + .16f * p);
    for (int facet = 0; facet < 6; ++facet) {
      const float a = turn_ + kTwoPi * facet / 6.f;
      const float value = std::fmax(0.f, std::cos(a));
      const float x = cx + .68f * rb * std::sin(a);
      const float y = by - (.17f + .095f * facet) * rb;
      c.fillSmoothCircle(x, y, 1.1f + 3.6f * p * value, white((.36f + .54f * p) * value));
    }
  } else
#endif
  {
    c.fillCircle(px(cx), px(by), px(rb), hsv(hue, 0.85f, 0.35f));
    // Mirror facets on a turning sphere.
    constexpr int kRows = 11, kCols = 20;
    for (int j = 0; j < kRows; ++j) {
      const float lat = -1.35f + 2.7f * (j + 0.5f) / kRows;
      const float cl = std::cos(lat);
      for (int k = 0; k < kCols; ++k) {
        const float a = turn_ + kTwoPi * k / kCols;
        const float facing = std::cos(a);
        if (facing <= 0.05f) continue;
        const float x = cx + rb * cl * std::sin(a), y = by + rb * std::sin(lat);
        const float s = rb * 0.24f * cl * (0.45f + 0.55f * facing);
        const bool glint = rnd(j * 97 + k * 13 + ticks_ * 7) > 0.88f;
        const float v = glint ? 0.7f + 0.3f * p : 0.25f + 0.5f * facing * cl;
        c.fillRect(px(x - s / 2), px(y - s / 2), px(s) + 1, px(s) + 1, glint ? white(v) : hsv(hue, 0.65f, v));
      }
    }
  }
  // A shine, the gold cap and its loop.
  c.fillEllipse(px(cx - rb * 0.35f), px(by - rb * 0.45f), px(rb * 0.2f), px(rb * 0.11f), white(0.5f + 0.4f * p));
  c.fillRoundRect(px(cx - rb * 0.2f), px(by - rb - R * 0.1f), px(rb * 0.4f), px(R * 0.13f), px(R * 0.03f), gold(0.85f));
  c.drawCircle(px(cx), px(by - rb - R * 0.16f), px(R * 0.06f), gold(0.9f));
  c.drawCircle(px(cx), px(by - rb - R * 0.16f), px(R * 0.06f) - 1, gold(0.9f));
  c.drawWideLine(cx, by - rb - R * 0.22f, cx, cy - R, 2.0f, white(0.5f));
}

// ----------------------------------------------------------- yule log ---

void YuleLogPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  easing::toward(roar_, 1.0f + 0.7f * p + 0.3f * beat_.energy(), frame.dt, 0.08f);
  c.fillScreen(TFT_BLACK);
  const float logY = cy + R * 0.42f;

  // A glow on the hearth.
  c.fillEllipse(px(cx), px(logY + R * 0.05f), px(R * 0.9f), px(R * 0.3f), hsv(0.04f, 0.9f, 0.18f + 0.2f * p));

  // Flames: three layers of tongues, flickering, taller on the kick.
  struct Layer {
    float hue, sat, val, len, wid;
  };
  const Layer layers[] = {{0.0f, 0.95f, 0.85f, 0.72f, 0.26f}, {0.06f, 0.95f, 1.0f, 0.55f, 0.2f}, {0.12f, 0.75f, 1.0f, 0.36f, 0.13f}};
  for (const Layer& L : layers) {
    for (int i = 0; i < 9; ++i) {
      const float u = (i - 4) / 4.0f;
      const float flick = 0.75f + 0.25f * std::sin(time_ * (7.0f + i) + i * 2.1f) + 0.1f * std::sin(time_ * 13.0f + i);
      const float len = R * L.len * roar_ * flick * (1.0f - 0.45f * u * u);
      const float lean = 0.12f * std::sin(time_ * 2.3f + i);
      shapes::fillPetal(c, cx + u * R * 0.55f, logY - R * 0.05f, -kPi / 2 + lean, len, R * L.wid, hsv(L.hue, L.sat, L.val), 0.6f, 0.9f);
    }
  }
  // Sparks rising.
  for (int i = 0; i < 30; ++i) {
    const float f = std::fmod(time_ * (0.3f + 0.4f * rnd(i)) + rnd(i * 5), 1.0f);
    const float x = cx + (rnd(i * 3) - 0.5f) * R * 1.0f + R * 0.1f * std::sin(time_ * 3.0f + i);
    const float y = logY - f * R * 1.1f * roar_;
    c.fillCircle(px(x), px(y), px(R * 0.008f * (1.0f - f)) + 1, hsv(0.08f, 0.9f, (1.0f - f) * (0.6f + 0.4f * p)));
  }
#ifndef TOTEM_VISUALIZERS_ONLY
  if (frame.galleryVariant) {
    gpt::art::draw(c, gpt::art::embers, {cx, logY + .075f * R}, {R * 1.28f, R * .56f},
                   0.f, hsv(.045f, .91f, .60f), .08f + .13f * p);
  } else
#endif
  {
    // Two logs, the ends showing their rings.
    for (int k = 0; k < 2; ++k) {
      const float y = logY + k * R * 0.15f, w = R * (1.25f - k * 0.2f), h = R * 0.17f;
      c.fillRoundRect(px(cx - w / 2), px(y - h / 2), px(w), px(h), px(h / 2), hsv(0.06f, 0.7f, 0.3f + 0.08f * k));
      c.drawWideLine(cx - w * 0.35f, y - h * 0.15f, cx + w * 0.2f, y - h * 0.15f, 2.0f, hsv(0.06f, 0.7f, 0.2f));
      const float ex = cx + (k == 0 ? 1 : -1) * (w / 2 - h / 2);
      c.fillCircle(px(ex), px(y), px(h / 2), hsv(0.08f, 0.55f, 0.6f));
      c.drawCircle(px(ex), px(y), px(h * 0.32f), hsv(0.06f, 0.6f, 0.4f));
      c.drawCircle(px(ex), px(y), px(h * 0.16f), hsv(0.06f, 0.6f, 0.4f));
    }
  }
  // Embers glowing in the logs on the kick.
  for (int i = 0; i < 8; ++i) {
    c.fillCircle(px(cx + (rnd(i + 50) - 0.5f) * R), px(logY + (rnd(i + 60) - 0.5f) * R * 0.12f), px(R * 0.015f) + 1,
                 hsv(0.03f, 1.0f, 0.4f + 0.6f * p * rnd(i + ticks_)));
  }
}

// --------------------------------------------------------- snow globe ---

void SnowGlobePattern::start() {
  shake_.reset();
  for (int i = 0; i < kFlakes; ++i) {
    x_[i] = (rnd(i * 2) - 0.5f) * 1.4f;
    y_[i] = 0.2f + 0.3f * rnd(i * 2 + 1);
    vx_[i] = vy_[i] = 0.0f;
  }
}

void SnowGlobePattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float dt = frame.dt;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const float shake = shake_.update(dt, frame.gravity);
  const float ground = 0.5f;  // where the snow settles, in globe units (1 the rim)
  for (int i = 0; i < kFlakes; ++i) {
    if (tick_ && sinceBeat_ < 0.1f) {
      vy_[i] -= (0.8f + 0.9f * rnd(i + ticks_ * 31)) * (0.6f + 0.6f * beat_.energy());
      vx_[i] += (rnd(i * 7 + ticks_) - 0.5f) * 0.8f;
    }
    if (shake > 0.8f) {
      vy_[i] -= shake * dt * 3.0f * rnd(i + static_cast<uint32_t>(time_ * 10));
      vx_[i] += (rnd(i * 3 + static_cast<uint32_t>(time_ * 20)) - 0.5f) * shake * dt * 6.0f;
    }
    vy_[i] += 0.55f * dt;  // falling, slowly, through the water
    vx_[i] *= 1.0f - 1.2f * dt;
    vy_[i] *= 1.0f - 1.2f * dt;
    x_[i] += (vx_[i] + 0.04f * std::sin(time_ + i)) * dt;
    y_[i] += vy_[i] * dt;
    const float r = std::sqrt(x_[i] * x_[i] + y_[i] * y_[i]);
    if (r > 0.92f) {
      x_[i] *= 0.92f / r;
      y_[i] *= 0.92f / r;
      vx_[i] = -vx_[i] * 0.3f;
      vy_[i] = -vy_[i] * 0.3f;
    }
    if (y_[i] > ground - 0.02f * rnd(i)) {
      y_[i] = ground - 0.02f * rnd(i);
      vx_[i] = vy_[i] = 0.0f;
    }
  }

  c.fillScreen(TFT_BLACK);
  const float gx = cx, gy = cy - R * 0.08f, gr = R * 0.78f;
  c.fillCircle(px(gx), px(gy), px(gr), hsv(.64f, .85f, (frame.galleryVariant ? .09f : .22f) + .15f * p));
  c.fillCircle(px(gx), px(gy - gr * 0.15f), px(gr * 0.75f), hsv(0.66f, 0.8f, 0.3f + 0.15f * p));
  // The snow on the ground inside.
  for (int row = px(gy + gr * ground); row <= px(gy + gr); ++row) {
    const float dy = row - gy;
    const float half = std::sqrt(std::fmax(0.0f, gr * gr - dy * dy));
    c.drawFastHLine(px(gx - half), row, px(2 * half), white(0.85f));
  }
  // A tree, its star flashing on the kick, and a little house.
  const float tx = gx - gr * 0.2f, tb = gy + gr * ground;
  for (int k = 0; k < 3; ++k) {
    const float w = gr * (0.42f - 0.1f * k), y0 = tb - gr * (0.08f + 0.2f * k), y1 = y0 - gr * 0.3f;
    c.fillTriangle(px(tx - w / 2), px(y0), px(tx + w / 2), px(y0), px(tx), px(y1), green(0.9f));
  }
  for (int k = 0; k < 7; ++k) {  // lights on the tree
    c.fillCircle(px(tx + (rnd(k) - 0.5f) * gr * 0.3f), px(tb - gr * (0.12f + 0.08f * k)), 2,
                 hsv(rnd(k + 9), 0.8f, (ticks_ + k) % 2 ? 1.0f : 0.4f));
  }
  c.fillCircle(px(tx), px(tb - gr * 0.72f), px(gr * (0.04f + 0.04f * p)), gold());
  const float hx = gx + gr * 0.32f;
  c.fillRect(px(hx - gr * 0.14f), px(tb - gr * 0.2f), px(gr * 0.28f), px(gr * 0.2f), hsv(0.02f, 0.7f, 0.6f));
  c.fillTriangle(px(hx - gr * 0.18f), px(tb - gr * 0.2f), px(hx + gr * 0.18f), px(tb - gr * 0.2f), px(hx), px(tb - gr * 0.36f), white(0.9f));
  c.fillRect(px(hx - gr * 0.03f), px(tb - gr * 0.12f), px(gr * 0.06f), px(gr * 0.08f), gold(0.6f + 0.4f * p));

  for (int i = 0; i < kFlakes; ++i) {
    c.fillCircle(px(gx + x_[i] * gr), px(gy + y_[i] * gr), 1 + static_cast<int>(rnd(i * 11) * 2.5f), white(0.95f));
  }
#ifndef TOTEM_VISUALIZERS_ONLY
  if (frame.galleryVariant) {
    gpt::art::draw(c, gpt::art::globeGlass, {gx, gy + .13f * gr},
                   {2.035f * gr, 2.28f * gr}, 0.f, 0, 0.f);
  } else
#endif
  {
    // The glass and its shine, then the base.
    c.drawCircle(px(gx), px(gy), px(gr), white(0.7f));
    c.drawCircle(px(gx), px(gy), px(gr) - 1, white(0.5f));
    for (int k = 0; k < 10; ++k) {
      const float a = -2.4f + 0.08f * k;
      c.fillCircle(px(gx + gr * 0.85f * std::cos(a)), px(gy + gr * 0.85f * std::sin(a)), 3, white(0.5f + 0.3f * p));
    }
    const float baseY = gy + gr * 0.92f;
    c.fillTriangle(px(cx - R * 0.55f), px(baseY + R * 0.25f), px(cx + R * 0.55f), px(baseY + R * 0.25f), px(cx + R * 0.42f), px(baseY), red(0.8f));
    c.fillTriangle(px(cx - R * 0.55f), px(baseY + R * 0.25f), px(cx - R * 0.42f), px(baseY), px(cx + R * 0.42f), px(baseY), red(0.8f));
  }
  word(c, "BOISE", cx, gy + gr * .92f + R * .13f, 1.0f, gold(0.7f + 0.3f * p), &fonts::FreeSansBold9pt7b);
}

// ------------------------------------------------------- light strand ---

void LightStrandPattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  turn_ += frame.dt * 0.1f;
  c.fillScreen(TFT_BLACK);
  const float hues[] = {0.99f, 0.36f, 0.6f, 0.12f, 0.06f, 0.85f};

  auto strand = [&](int count, float r, float turn, float sag, float len, int step, bool inward) {
    // The wire, sagging between the bulbs.
    float lx = 0.0f, ly = 0.0f;
    for (int i = 0; i <= count * 6; ++i) {
      const float u = static_cast<float>(i) / 6.0f;
      const float frac = u - std::floor(u);
      const float rr = r - sag * std::sin(kPi * frac);
      const float a = turn + kTwoPi * u / count;
      const float x = cx + rr * std::cos(a), y = cy + rr * std::sin(a);
      if (i > 0) c.drawWideLine(lx, ly, x, y, 2.0f, hsv(0.36f, 0.6f, 0.25f));
      lx = x, ly = y;
    }
    for (int i = 0; i < count; ++i) {
      const float a = turn + kTwoPi * i / count;
      const float sx = cx + r * std::cos(a), sy = cy + r * std::sin(a);
      const bool lit = (i + ticks_ * step) % 3 == 0;
      const float hue = hues[i % 6];
      const float out = inward ? a + kPi : a;
      if (lit) c.fillCircle(px(sx + len * 0.6f * std::cos(out)), px(sy + len * 0.6f * std::sin(out)), px(len * (0.55f + 0.3f * p)),
                            hsv(hue, 0.9f, 0.18f + 0.15f * p));
      if (frame.galleryVariant) {
        const float hx = sx + len * .53f * std::cos(out), hy = sy + len * .53f * std::sin(out);
        c.fillSmoothCircle(hx, hy, len * (.14f + .065f * p), hsv(hue, .29f, lit ? .91f : .19f));
      }
      shapes::fillPetal(c, sx, sy, out, len, len * .62f, hsv(hue, lit ? 0.7f : 0.9f, lit ? 0.85f + 0.15f * p : 0.22f), 0.8f, 0.6f);
      if (frame.galleryVariant) {
        const float hx = sx + len * .56f * std::cos(out), hy = sy + len * .56f * std::sin(out);
        c.fillSmoothCircle(hx - len * .06f, hy - len * .08f, len * .105f, hsv(hue, .26f, lit ? .96f : .25f));
        c.fillSmoothCircle(hx, hy, 1.5f, white(lit ? 1.f : .24f));
      }
      c.fillRect(px(sx - 3), px(sy - 3), 7, 7, hsv(.36f, .5f, .3f));
    }
  };
  strand(18, R * (frame.galleryVariant ? .68f : .74f), turn_, R * 0.06f, R * 0.17f, 1, false);
  strand(10, R * 0.4f, -turn_ * 1.4f, R * 0.05f, R * 0.13f, 2, true);
  // A star in the middle.
  const float s = R * (0.1f + 0.04f * p);
  for (int i = 0; i < 5; ++i) {
    const float a = -kPi / 2 + kTwoPi * i / 5;
    shapes::fillPetal(c, cx, cy, a, s * 1.6f, s * 0.9f, gold(0.8f + 0.2f * p));
  }
}

// ---------------------------------------------------------- candy cane ---

void CandyCanePattern::draw(M5Canvas& c, const FrameInfo& frame) {
  const float p = pulse_;
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  turn_ += frame.dt * 0.9f;  // steady
  const bool mint = (ticks_ / 16) % 2 == 1;
#ifndef TOTEM_VISUALIZERS_ONLY
  if (frame.galleryVariant) {
    c.fillScreen(TFT_BLACK);
    const float diameter = R * (1.47f + .11f * p);
    gpt::art::draw(c, gpt::art::peppermint, {cx, cy}, {diameter, diameter}, turn_,
                   mint ? green(.74f) : red(.90f), .045f + .09f * p);
    for (int i = 0; i < 10; ++i) {
      const float a = -turn_ * .38f + kTwoPi * i / 10.f;
      const float r = R * (.82f + .03f * std::sin(time_ + i));
      c.fillSmoothCircle(cx + r * std::cos(a), cy + r * std::sin(a), 1.45f + 1.5f * p, gold(.47f + .26f * p));
    }
    return;
  }
#endif
  c.fillScreen(white(.78f + .12f * p));
  constexpr int kArms = 6;
  for (int k = 0; k < kArms; ++k) {
    const uint16_t col = mint && k % 2 ? green(1.1f) : red(1.0f);
    float lx = cx, ly = cy;
    for (int i = 1; i <= 36; ++i) {
      const float r = R * 1.1f * i / 36.0f;
      const float a = turn_ + kTwoPi * k / kArms + 2.6f * r / R;
      const float x = cx + r * std::cos(a), y = cy + r * std::sin(a);
      c.drawWideLine(lx, ly, x, y, 3.0f + r * (0.2f + 0.06f * p), col);
      lx = x, ly = y;
    }
  }
  // The peppermint in the middle.
  const float m = R * (0.17f + 0.04f * p);
  c.fillCircle(px(cx), px(cy), px(m), white(0.95f));
  for (int k = 0; k < 8; ++k) {
    const float a = -turn_ * 1.5f + kTwoPi * k / 8;
    if (k % 2 == 0) shapes::fillPetal(c, cx, cy, a, m * 0.95f, m * 0.7f, red(1.0f), 1.3f, 0.6f);
  }
  c.drawCircle(px(cx), px(cy), px(m), red(0.8f));
}
