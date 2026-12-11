#include "patterns/SnowmanGlobePattern.h"

#include <cmath>

namespace {
inline int I(float v) { return static_cast<int>(std::lround(v)); }
constexpr float kPi = 3.14159265f;

// Where the snowman stands, as fractions of the globe's radius from its middle.
struct Ball {
  float y, r;
};
constexpr Ball kBottom{0.40f, 0.215f};
constexpr Ball kMiddle{0.115f, 0.155f};
constexpr Ball kHead{-0.12f, 0.115f};
}  // namespace

void SnowmanGlobePattern::begin(int width, int height) {
  size_ = width < height ? width : height;
  beat_.reset();
  shake_.reset();
  touches_.reset();
  // Back to a globe already set up: keep its snow just as it was.
  if (started_) return;
  started_ = true;
  globe_.begin(size_, 0x5eed1234u);
  const float c = globe_.centre(), R = globe_.radius();
  globe_.solidCircle(c, c + kBottom.y * R, kBottom.r * R);
  globe_.solidCircle(c, c + kMiddle.y * R, kMiddle.r * R);
  globe_.solidCircle(c, c + kHead.y * R, kHead.r * R);
  // The hat: brim and crown.
  const float hatY = c + (kHead.y - kHead.r * 0.75f) * R;
  globe_.solidRect(c - R * 0.13f, hatY - R * 0.03f, c + R * 0.13f, hatY + R * 0.01f);
  globe_.solidRect(c - R * 0.08f, hatY - R * 0.17f, c + R * 0.08f, hatY);
}

void SnowmanGlobePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  beat_.update(dt, frame.audio);
  if (beat_.beat()) ++beats_;
  const float pulse = beat_.pulse();
  touches_.update(dt, frame.touch);

  // Shaking: how hard, and the jolt (the pull minus its steady part).
  const float shake = shake_.update(dt, frame.gravity);
  const fx::Vec3& steady = shake_.steady();
  const float kickX = frame.gravity.x - steady.x, kickY = frame.gravity.y - steady.y;
  globe_.update(dt, steady.x, steady.y, shake > 0.15f ? shake : 0.0f, kickX, kickY);
  if (touches_.tap()) globe_.stir(touches_.x(), touches_.y(), 0.8f);
  // On the beat the snow gets a knock and a little lifts off the piles.
  if (beat_.beat()) globe_.kick(0.6f + 0.6f * beat_.energy());

  // The scarf tail streams in the water's flow; hangs down when it's still.
  const float c = globe_.centre(), R = globe_.radius();
  float fx = 0.0f, fy = 0.0f;
  globe_.flow(c + R * 0.15f, c + (kHead.y + kHead.r) * R, &fx, &fy);
  const float wantScarf = std::atan2(-fx, 40.0f + (fy > 0.0f ? fy : 0.0f)) * 0.9f + std::sin(time_ * 1.3f) * 0.06f;
  scarf_ += (wantScarf - scarf_) * std::fmin(1.0f, dt * 4.0f);

  // He waves now and then.
  if (time_ > waveAt_) {
    wave_ += dt / 2.4f;
    if (wave_ >= 1.0f) {
      wave_ = 0.0f;
      waveAt_ = time_ + 10.0f + std::fmod(time_ * 7.3f, 9.0f);
    }
  }
  if (time_ > blinkAt_ + 0.18f) blinkAt_ = time_ + 2.5f + std::fmod(time_ * 3.7f, 3.0f);

  canvas.fillScreen(TFT_BLACK);
  // The glass: a faint rim and a curved highlight.
  canvas.drawCircle(I(c), I(c), I(R + 3), canvas.color565(30, 46, 70));
  canvas.drawArc(I(c), I(c), I(R * 0.93f), I(R * 0.90f), 200.0f, 245.0f, canvas.color565(70, 90, 120));
  canvas.drawArc(I(c), I(c), I(R * 0.93f), I(R * 0.91f), 250.0f, 262.0f, canvas.color565(50, 66, 90));

  drawFlakes(canvas, false, pulse);
  drawFloor(canvas, pulse);
  drawSnowman(canvas, pulse);
  drawPiles(canvas);
  drawFlakes(canvas, true, pulse);
}

void SnowmanGlobePattern::drawFlakes(M5Canvas& c, bool front, float pulse) {
  const fx::SnowFlake* f = globe_.flakes();
  for (int i = 0; i < fx::SnowGlobe::kFlakes; ++i) {
    if (!f[i].flying || (f[i].front != 0) != front) continue;
    // On the beat a few flakes catch the light.
    const bool glint = (i + beats_ * 7) % 9 == 0;
    float v = front ? 0.95f : 0.6f;
    if (glint) v = std::fmin(1.0f, v + 0.5f * pulse);
    const uint8_t w = static_cast<uint8_t>(255 * v);
    const uint16_t col = c.color565(static_cast<uint8_t>(w * 0.9f), static_cast<uint8_t>(w * 0.95f), w);
    const int s = f[i].size + (front ? 1 : 0);
    if (s <= 1) {
      c.drawPixel(I(f[i].x), I(f[i].y), col);
    } else if (s == 2) {
      c.fillRect(I(f[i].x), I(f[i].y), 2, 2, col);
    } else {
      c.fillCircle(I(f[i].x), I(f[i].y), s - 2, col);
    }
    if (glint && pulse > 0.3f && front) {
      const int a = 2 + I(4 * pulse);
      c.drawFastHLine(I(f[i].x) - a, I(f[i].y), 2 * a + 1, c.color565(200, 220, 255));
      c.drawFastVLine(I(f[i].x), I(f[i].y) - a, 2 * a + 1, c.color565(200, 220, 255));
    }
  }
}

void SnowmanGlobePattern::drawPiles(M5Canvas& c) {
  constexpr int k = fx::SnowGlobe::kCell;
  for (int cy = 0; cy < fx::SnowGlobe::kGrid; ++cy) {
    for (int cx = 0; cx < fx::SnowGlobe::kGrid; ++cx) {
      const uint8_t n = globe_.cell(cx, cy);
      if (n == 0 || n == fx::SnowGlobe::kSolid) continue;
      // Soft lumps, a touch blue in the hollows.
      const uint8_t b = static_cast<uint8_t>(205 + 16 * n);
      c.fillCircle(cx * k + k / 2, cy * k + k / 2, 2 + n, c.color565(b - 12, b - 6, b));
    }
  }
}

void SnowmanGlobePattern::drawFloor(M5Canvas& c, float pulse) {
  const float cc = globe_.centre(), R = globe_.radius(), top = globe_.floorY();
  // A snowy floor across the bottom of the globe, brighter at its edge.
  for (int y = I(top); y <= I(cc + R); ++y) {
    const float dy = y - cc;
    const float half = std::sqrt(std::fmax(0.0f, R * R - dy * dy));
    const float shade = 1.0f - (y - top) / (cc + R - top) * 0.6f;
    const uint8_t v = static_cast<uint8_t>(190 * shade);
    c.drawFastHLine(I(cc - half), y, I(2 * half), c.color565(v - 20, v - 10, v));
  }
  // A string of little lights along the floor's edge, blinking on the beat.
  const float span = std::sqrt(std::fmax(0.0f, R * R - (top - cc) * (top - cc)));
  for (int i = 0; i < 11; ++i) {
    const float x = cc - span * 0.85f + span * 1.7f * i / 10.0f;
    const float y = top + 5.0f + std::sin(i * 1.7f) * 2.0f;
    const float hue = std::fmod(i * 0.23f + beats_ * 0.09f, 1.0f);
    const bool lit = (i + beats_) % 3 != 0;
    const float v = lit ? 0.45f + 0.55f * pulse : 0.2f;
    c.fillCircle(I(x), I(y), 3, os::hsv(hue, 0.75f, v));
  }
}

void SnowmanGlobePattern::drawSnowman(M5Canvas& c, float pulse) {
  const float cc = globe_.centre(), R = globe_.radius();
  auto ball = [&](const Ball& b) {
    const float y = cc + b.y * R, r = b.r * R;
    // Lit from the upper left: a few shades stacked toward the light.
    c.fillCircle(I(cc), I(y), I(r), c.color565(150, 165, 195));
    c.fillCircle(I(cc - r * 0.08f), I(y - r * 0.08f), I(r * 0.9f), c.color565(200, 212, 232));
    c.fillCircle(I(cc - r * 0.18f), I(y - r * 0.18f), I(r * 0.7f), c.color565(232, 238, 250));
    c.fillCircle(I(cc - r * 0.3f), I(y - r * 0.32f), I(r * 0.35f), c.color565(250, 252, 255));
  };
  // Stick arms behind the middle ball; the right one waves now and then.
  const float midY = cc + kMiddle.y * R, midR = kMiddle.r * R;
  const uint16_t twig = c.color565(110, 72, 40);
  const float waveA = std::sin(wave_ * kPi) * std::sin(wave_ * kPi * 6.0f) * 0.35f;
  const float arms[2] = {kPi + 0.45f, -0.45f - std::sin(wave_ * kPi) * 0.6f + waveA};
  for (float a : arms) {
    const float x0 = cc + std::cos(a) * midR * 0.7f, y0 = midY + std::sin(a) * midR * 0.4f;
    const float x1 = cc + std::cos(a) * midR * 2.2f, y1 = y0 + std::sin(a) * midR * 1.1f;
    c.drawLine(I(x0), I(y0), I(x1), I(y1), twig);
    c.drawLine(I(x0), I(y0) + 1, I(x1), I(y1) + 1, twig);
    const float fx = x0 + (x1 - x0) * 0.8f, fy = y0 + (y1 - y0) * 0.8f;
    c.drawLine(I(fx), I(fy), I(fx + std::cos(a - 0.7f) * 12.0f), I(fy + std::sin(a - 0.7f) * 12.0f), twig);
  }
  ball(kBottom);
  ball(kMiddle);
  ball(kHead);
  // Coal buttons.
  for (int i = 0; i < 3; ++i) c.fillCircle(I(cc), I(midY - midR * 0.45f + i * midR * 0.45f), 3, c.color565(25, 25, 30));

  const float hy = cc + kHead.y * R, hr = kHead.r * R;
  // The scarf: a band round the neck and a tail that streams in the water.
  const uint16_t red = c.color565(210, 30, 50), dark = c.color565(150, 18, 36);
  const float neckY = hy + hr * 0.92f;
  c.fillRoundRect(I(cc - hr * 0.95f), I(neckY - 6), I(hr * 1.9f), 12, 5, red);
  for (int s = 0; s < 3; ++s) c.drawFastVLine(I(cc - hr * 0.6f + s * hr * 0.5f), I(neckY - 5), 10, dark);
  const float tx = cc + hr * 0.45f, ty = neckY + 3;
  float px = tx, py = ty;
  for (int seg = 1; seg <= 5; ++seg) {
    const float bend = scarf_ * seg / 5.0f;
    const float nx = px + std::sin(bend) * 9.0f, ny = py + std::cos(bend) * 9.0f;
    const float w = 6.5f - seg * 0.4f;
    const float ox = std::cos(bend) * w, oy = -std::sin(bend) * w;
    c.fillTriangle(I(px - ox), I(py - oy), I(px + ox), I(py + oy), I(nx + ox), I(ny + oy), seg % 2 ? red : dark);
    c.fillTriangle(I(px - ox), I(py - oy), I(nx + ox), I(ny + oy), I(nx - ox), I(ny - oy), seg % 2 ? red : dark);
    px = nx, py = ny;
  }
  // Fringe.
  for (int f = -2; f <= 2; ++f) c.drawLine(I(px + f * 2), I(py), I(px + f * 2 + std::sin(scarf_) * 5), I(py + 5), dark);

  // Face: coal eyes (they blink), a carrot nose, a coal smile, rosy cheeks.
  const bool blink = time_ > blinkAt_ && time_ < blinkAt_ + 0.18f;
  const uint16_t coal = c.color565(20, 20, 26);
  for (int e = -1; e <= 1; e += 2) {
    const float ex = cc + e * hr * 0.36f, ey = hy - hr * 0.22f;
    if (blink) {
      c.drawFastHLine(I(ex - 4), I(ey), 9, coal);
    } else {
      c.fillCircle(I(ex), I(ey), 4, coal);
      c.drawPixel(I(ex - 1), I(ey - 2), c.color565(200, 200, 220));
    }
  }
  c.fillTriangle(I(cc), I(hy - 3), I(cc), I(hy + 5), I(cc + hr * 0.75f), I(hy + 2), c.color565(240, 120, 30));
  for (int m = 0; m < 5; ++m) {
    const float a = kPi * (0.25f + 0.125f * m);
    c.fillCircle(I(cc + std::cos(a) * hr * 0.5f), I(hy + hr * 0.15f + std::sin(a) * hr * 0.45f), 2, coal);
  }
  const uint16_t cheek = os::hsv(0.97f, 0.45f, 0.75f + 0.25f * pulse);
  c.fillCircle(I(cc - hr * 0.6f), I(hy + hr * 0.2f), 5, cheek);
  c.fillCircle(I(cc + hr * 0.62f), I(hy + hr * 0.2f), 5, cheek);

  // Top hat with a red band.
  const float hatY = cc + (kHead.y - kHead.r * 0.75f) * R;
  c.fillRect(I(cc - R * 0.13f), I(hatY - R * 0.03f), I(R * 0.26f), I(R * 0.04f), c.color565(30, 30, 38));
  c.fillRect(I(cc - R * 0.08f), I(hatY - R * 0.17f), I(R * 0.16f), I(R * 0.15f), c.color565(36, 36, 46));
  c.fillRect(I(cc - R * 0.08f), I(hatY - R * 0.06f), I(R * 0.16f), I(R * 0.03f), red);
  c.drawFastVLine(I(cc - R * 0.06f), I(hatY - R * 0.16f), I(R * 0.09f), c.color565(70, 70, 90));
}
