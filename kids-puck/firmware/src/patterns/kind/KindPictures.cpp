#include "patterns/kind/KindPictures.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/DustyProps.h"
#include "patterns/fastdraw.h"
#include "patterns/holiday/HolidayArt.h"

namespace kindpics {

namespace {

constexpr float kPi = 3.14159265f;
using fastdraw::circle;
using fastdraw::px;
using fastdraw::wideLine;
using P = fx::KindPicture;

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s < 0 ? 0 : (s > 1 ? 1 : s), v < 0 ? 0 : (v > 1 ? 1 : v));
}

const uint16_t kBlack = 0;
const uint16_t kWhite = 0xFFFF;

float clamp01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }
float wave(float t, float speed, float phase = 0) { return std::sin(t * speed + phase); }

void tri(M5Canvas& c, float x0, float y0, float x1, float y1, float x2, float y2, uint16_t col) {
  c.fillTriangle(px(x0), px(y0), px(x1), px(y1), px(x2), px(y2), col);
}

void rect(M5Canvas& c, float x, float y, float w, float h, float round, uint16_t col) {
  c.fillRoundRect(px(x - w * 0.5f), px(y - h * 0.5f), px(w), px(h), px(round), col);
}

// An arc of a circle, `w` wide, from angle a0 to a1 (0 is to the right,
// clockwise on the screen).
void arc(M5Canvas& c, float x, float y, float r, float a0, float a1, float w, uint16_t col) {
  const int n = 10;
  float lx = x + std::cos(a0) * r, ly = y + std::sin(a0) * r;
  for (int i = 1; i <= n; ++i) {
    const float a = a0 + (a1 - a0) * i / n;
    const float nx = x + std::cos(a) * r, ny = y + std::sin(a) * r;
    wideLine(c, lx, ly, nx, ny, w, col);
    lx = nx, ly = ny;
  }
}

void ring(M5Canvas& c, float x, float y, float r, float w, uint16_t col) { arc(c, x, y, r, 0, 2 * kPi, w, col); }

enum Mood { Happy, Sad, Cross, Sleepy, Laughing, Calm, Talking };

// A round face, `r` its radius.
void face(M5Canvas& c, float x, float y, float r, float hue, Mood mood, float t) {
  circle(c, x, y, r, hsv(hue, 0.55f, 1.0f));
  const uint16_t ink = hsv(hue, 0.8f, 0.25f);
  const float ex = r * 0.36f, ey = y - r * 0.18f, er = r * 0.12f;
  if (mood == Sleepy || mood == Laughing) {
    const float up = mood == Laughing ? -1.0f : 1.0f;
    arc(c, x - ex, ey, er, up > 0 ? 0.1f : kPi + 0.1f, up > 0 ? kPi - 0.1f : 2 * kPi - 0.1f, r * 0.08f, ink);
    arc(c, x + ex, ey, er, up > 0 ? 0.1f : kPi + 0.1f, up > 0 ? kPi - 0.1f : 2 * kPi - 0.1f, r * 0.08f, ink);
  } else {
    const bool blink = std::fmod(t + hue * 7.0f, 3.7f) < 0.12f;
    if (blink) {
      wideLine(c, x - ex - er, ey, x - ex + er, ey, r * 0.07f, ink);
      wideLine(c, x + ex - er, ey, x + ex + er, ey, r * 0.07f, ink);
    } else {
      circle(c, x - ex, ey, er, ink);
      circle(c, x + ex, ey, er, ink);
      circle(c, x - ex - er * 0.3f, ey - er * 0.35f, er * 0.35f, kWhite);
      circle(c, x + ex - er * 0.3f, ey - er * 0.35f, er * 0.35f, kWhite);
    }
  }
  // Rosy cheeks.
  circle(c, x - r * 0.55f, y + r * 0.15f, r * 0.13f, hsv(0.98f, 0.45f, 1.0f));
  circle(c, x + r * 0.55f, y + r * 0.15f, r * 0.13f, hsv(0.98f, 0.45f, 1.0f));
  const float my = y + r * 0.3f;
  switch (mood) {
    case Happy: arc(c, x, my - r * 0.12f, r * 0.3f, 0.35f, kPi - 0.35f, r * 0.09f, ink); break;
    case Calm: arc(c, x, my - r * 0.2f, r * 0.22f, 0.5f, kPi - 0.5f, r * 0.08f, ink); break;
    case Sad:
      arc(c, x, my + r * 0.2f, r * 0.24f, kPi + 0.5f, 2 * kPi - 0.5f, r * 0.08f, ink);
      circle(c, x + ex, ey + r * 0.28f + std::fmod(t * 0.3f, 0.3f) * r, r * 0.08f, hsv(0.58f, 0.6f, 1.0f));
      break;
    case Cross:
      wideLine(c, x - ex - er * 1.4f, ey - r * 0.3f, x - ex + er, ey - r * 0.18f, r * 0.08f, ink);
      wideLine(c, x + ex + er * 1.4f, ey - r * 0.3f, x + ex - er, ey - r * 0.18f, r * 0.08f, ink);
      wideLine(c, x - r * 0.2f, my + r * 0.05f, x + r * 0.2f, my + r * 0.05f, r * 0.08f, ink);
      break;
    case Sleepy: circle(c, x, my + r * 0.05f, r * 0.08f, ink); break;
    case Laughing:
    case Talking: {
      const float open = mood == Talking ? 0.5f + 0.5f * std::fabs(wave(t, 9.0f)) : 1.0f;
      c.fillEllipse(px(x), px(my + r * 0.02f), px(r * 0.28f), px(r * 0.22f * open + 1), ink);
      if (mood == Laughing) c.fillEllipse(px(x), px(my + r * 0.12f), px(r * 0.14f), px(r * 0.08f), hsv(0.98f, 0.6f, 1.0f));
      break;
    }
  }
}

void heart(M5Canvas& c, float x, float y, float r, float hue) { dustyprops::heart(c, x, y, r, hue, 1.0f); }

void star(M5Canvas& c, float x, float y, float r, float turn, uint16_t col) { holidayart::star(c, x, y, r, turn, col); }

// Little stars that twinkle round a picture.
void twinkles(M5Canvas& c, float x, float y, float r, float t, int n, float hue) {
  for (int i = 0; i < n; ++i) {
    const float a = i * 2.4f + 0.3f, d = r * (1.05f + 0.25f * ((i * 37) % 5) / 5.0f);
    const float k = 0.5f + 0.5f * wave(t, 2.0f + i * 0.4f, i * 1.7f);
    star(c, x + std::cos(a) * d, y + std::sin(a) * d, r * (0.05f + 0.05f * k), t * 0.5f, hsv(hue + i * 0.07f, 0.35f, 0.5f + 0.5f * k));
  }
}

void cloud(M5Canvas& c, float x, float y, float r, uint16_t col) {
  circle(c, x - r * 0.55f, y + r * 0.1f, r * 0.45f, col);
  circle(c, x + r * 0.55f, y + r * 0.1f, r * 0.45f, col);
  circle(c, x, y - r * 0.15f, r * 0.6f, col);
  rect(c, x, y + r * 0.3f, r * 1.9f, r * 0.5f, r * 0.25f, col);
}

void flower(M5Canvas& c, float x, float y, float r, float hue, int petals, float spin) {
  for (int k = 0; k < petals; ++k) {
    const float a = spin + k * 2 * kPi / petals;
    circle(c, x + std::cos(a) * r * 0.55f, y + std::sin(a) * r * 0.55f, r * 0.42f, hsv(hue, 0.55f, 1.0f));
  }
  circle(c, x, y, r * 0.35f, hsv(0.12f, 0.8f, 1.0f));
}

void leaf(M5Canvas& c, float x, float y, float r, float a, uint16_t col) {
  const float ex = x + std::cos(a) * r, ey = y + std::sin(a) * r;
  fastdraw::wedgeLine(c, x, y, (x + ex) * 0.5f, (y + ey) * 0.5f, r * 0.05f, r * 0.28f, col);
  fastdraw::wedgeLine(c, (x + ex) * 0.5f, (y + ey) * 0.5f, ex, ey, r * 0.28f, r * 0.03f, col);
}

// A little person: head, round body, arms and legs. `hips` puts the hands
// on the hips (the superhero).
void person(M5Canvas& c, float x, float y, float r, float hue, float wave1, bool hips) {
  const uint16_t body = hsv(hue, 0.6f, 1.0f), skin = hsv(0.07f, 0.35f, 1.0f);
  wideLine(c, x - r * 0.18f, y + r * 0.35f, x - r * 0.25f, y + r * 0.85f, r * 0.14f, body);
  wideLine(c, x + r * 0.18f, y + r * 0.35f, x + r * 0.25f, y + r * 0.85f, r * 0.14f, body);
  rect(c, x, y + r * 0.1f, r * 0.62f, r * 0.7f, r * 0.25f, body);
  if (hips) {
    wideLine(c, x - r * 0.3f, y - r * 0.1f, x - r * 0.58f, y + r * 0.12f, r * 0.12f, body);
    wideLine(c, x - r * 0.58f, y + r * 0.12f, x - r * 0.3f, y + r * 0.32f, r * 0.12f, body);
    wideLine(c, x + r * 0.3f, y - r * 0.1f, x + r * 0.58f, y + r * 0.12f, r * 0.12f, body);
    wideLine(c, x + r * 0.58f, y + r * 0.12f, x + r * 0.3f, y + r * 0.32f, r * 0.12f, body);
  } else {
    wideLine(c, x - r * 0.3f, y - r * 0.1f, x - r * 0.62f, y - r * 0.1f - r * 0.35f * wave1, r * 0.12f, body);
    wideLine(c, x + r * 0.3f, y - r * 0.1f, x + r * 0.62f, y - r * 0.1f - r * 0.35f * wave1, r * 0.12f, body);
  }
  face(c, x, y - r * 0.55f, r * 0.36f, 0.07f, Happy, 0);
  (void)skin;
}

}  // namespace

float breath(float t) { return 0.5f - 0.5f * std::cos(t * 2.0f * kPi / 8.0f); }

void draw(M5Canvas& c, fx::KindPicture p, float x, float y, float r, float t, float beat) {
  const float bob = r * 0.03f * wave(t, 2.2f);
  const float pop = 1.0f + 0.07f * beat;
  switch (p) {
    case P::Heart: {
      const float k = (1.0f + 0.06f * std::fabs(wave(t, 3.0f))) * pop;
      circle(c, x, y, r * 1.0f * k, hsv(0.95f, 0.6f, 0.18f));
      heart(c, x, y + bob, r * 0.8f * k, 0.96f);
      twinkles(c, x, y, r, t, 6, 0.92f);
      break;
    }
    case P::OneStar: {
      for (int i = 0; i < 9; ++i) {
        const float a = i * 0.7f + 1.1f, d = r * (0.85f + 0.15f * (i % 3));
        circle(c, x + std::cos(a) * d, y + std::sin(a) * d, r * 0.03f, hsv(0.6f, 0.2f, 0.45f + 0.3f * wave(t, 3.0f, i)));
      }
      circle(c, x, y, r * 0.75f * pop, hsv(0.13f, 0.6f, 0.22f));
      star(c, x, y + bob, r * 0.78f * pop, t * 0.15f, hsv(0.13f, 0.7f, 1.0f));
      star(c, x, y + bob, r * 0.42f * pop, t * 0.15f, hsv(0.13f, 0.25f, 1.0f));
      break;
    }
    case P::SunCloud: {
      dustyprops::sun(c, x - r * 0.3f, y - r * 0.25f, r * 0.42f * pop, 1.0f, t);
      const float drift = r * 0.12f * wave(t, 0.6f);
      cloud(c, x + r * 0.35f + drift, y + r * 0.35f, r * 0.42f, hsv(0.6f, 0.12f, 0.8f));
      // The cloud's grumpy little face.
      const float fx0 = x + r * 0.35f + drift, fy = y + r * 0.42f;
      circle(c, fx0 - r * 0.14f, fy - r * 0.04f, r * 0.04f, hsv(0.6f, 0.5f, 0.3f));
      circle(c, fx0 + r * 0.14f, fy - r * 0.04f, r * 0.04f, hsv(0.6f, 0.5f, 0.3f));
      arc(c, fx0, fy + r * 0.14f, r * 0.08f, kPi + 0.6f, 2 * kPi - 0.6f, r * 0.03f, hsv(0.6f, 0.5f, 0.3f));
      heart(c, x - r * 0.55f, y + r * 0.55f + bob, r * 0.22f * pop, 0.96f);
      break;
    }
    case P::Moon: {
      const float mx = x + r * 0.45f, my = y - r * 0.4f;
      // A crescent drawn as a thick arc that thins at the tips.
      for (int i = 0; i <= 14; ++i) {
        const float k = i / 14.0f, a = kPi * (0.35f + 1.3f * k);
        const float w = r * 0.2f * std::sin(k * kPi) * pop + 1;
        circle(c, mx + std::cos(a) * r * 0.32f, my + std::sin(a) * r * 0.32f, w, hsv(0.13f, 0.3f, 1.0f));
      }
      // A path of hearts from home (bottom left) to the moon and back.
      for (int i = 0; i < 7; ++i) {
        const float k = std::fmod(i / 7.0f + t * 0.12f, 1.0f);
        const float a = kPi * (1.0f - k);
        const float hx = x - r * 0.1f + std::cos(a) * r * 0.6f, hy = y + r * 0.35f - std::sin(a) * r * 0.75f;
        heart(c, hx, hy, r * (0.1f + 0.06f * std::sin(k * kPi)), 0.95f + 0.04f * i);
      }
      rect(c, x - r * 0.7f, y + r * 0.62f, r * 0.34f, r * 0.26f, r * 0.04f, hsv(0.07f, 0.5f, 0.9f));
      tri(c, x - r * 0.92f, y + r * 0.5f, x - r * 0.48f, y + r * 0.5f, x - r * 0.7f, y + r * 0.3f, hsv(0.0f, 0.6f, 0.9f));
      twinkles(c, x, y, r * 0.95f, t, 5, 0.6f);
      break;
    }
    case P::Friends: {
      const float sway = wave(t, 1.6f) * r * 0.04f;
      wideLine(c, x - r * 0.25f, y + r * 0.45f, x + r * 0.25f, y + r * 0.45f, r * 0.1f, hsv(0.07f, 0.4f, 1.0f));
      person(c, x - r * 0.45f, y + r * 0.05f + sway, r * 0.8f * pop, 0.55f, 0.0f, false);
      person(c, x + r * 0.45f, y + r * 0.05f - sway, r * 0.8f * pop, 0.85f, 0.0f, false);
      heart(c, x, y - r * 0.55f + bob, r * 0.22f, 0.96f);
      break;
    }
    case P::Home: {
      circle(c, x, y, r * 0.95f, hsv(0.1f, 0.5f, 0.15f + 0.08f * beat));
      const uint16_t wall = hsv(0.08f, 0.45f, 0.95f);
      rect(c, x, y + r * 0.25f, r * 1.0f, r * 0.8f, r * 0.05f, wall);
      tri(c, x - r * 0.7f, y - r * 0.12f, x + r * 0.7f, y - r * 0.12f, x, y - r * 0.72f, hsv(0.0f, 0.65f, 0.9f));
      rect(c, x, y + r * 0.42f, r * 0.28f, r * 0.46f, r * 0.12f, hsv(0.07f, 0.7f, 0.55f));
      // A warm window with a heart in it.
      rect(c, x + r * 0.3f, y + r * 0.12f, r * 0.26f, r * 0.24f, r * 0.04f, hsv(0.13f, 0.6f, 1.0f));
      heart(c, x - r * 0.3f, y + r * 0.12f, r * 0.13f * (1 + 0.15f * std::fabs(wave(t, 3.0f))), 0.96f);
      // Smoke curls.
      for (int i = 0; i < 3; ++i) {
        const float k = std::fmod(t * 0.4f + i / 3.0f, 1.0f);
        circle(c, x + r * 0.35f + r * 0.1f * wave(k * 6, 1), y - r * 0.6f - k * r * 0.4f, r * (0.05f + 0.06f * k),
               hsv(0.6f, 0.05f, 0.7f * (1 - k)));
      }
      rect(c, x + r * 0.35f, y - r * 0.5f, r * 0.12f, r * 0.22f, 0, hsv(0.0f, 0.5f, 0.6f));
      break;
    }
    case P::Mountain: {
      tri(c, x - r * 0.95f, y + r * 0.65f, x + r * 0.95f, y + r * 0.65f, x, y - r * 0.6f, hsv(0.62f, 0.45f, 0.75f));
      tri(c, x - r * 0.25f, y - r * 0.22f, x + r * 0.25f, y - r * 0.22f, x, y - r * 0.6f, kWhite);
      // The flag on top waves.
      wideLine(c, x, y - r * 0.6f, x, y - r * 0.95f, r * 0.04f, kWhite);
      const float f = wave(t, 5.0f) * r * 0.04f;
      tri(c, x, y - r * 0.95f, x, y - r * 0.75f, x + r * 0.35f, y - r * 0.85f + f, hsv(0.0f, 0.7f, 1.0f));
      // A little climber goes up the zig-zag path, again and again.
      const float k = std::fmod(t * 0.18f, 1.0f);
      const float cy0 = y + r * 0.6f - k * r * 1.05f;
      const float cx0 = x + r * 0.35f * std::sin(k * kPi * 3.0f) * (1 - k);
      circle(c, cx0, cy0 - r * 0.14f, r * 0.08f, hsv(0.07f, 0.4f, 1.0f));
      rect(c, cx0, cy0, r * 0.14f, r * 0.17f, r * 0.05f, hsv(0.08f, 0.8f, 1.0f));
      break;
    }
    case P::Lion: {
      const float k = pop;
      for (int i = 0; i < 12; ++i) {
        const float a = i * kPi / 6 + 0.1f * wave(t, 1.5f);
        circle(c, x + std::cos(a) * r * 0.62f * k, y + bob + std::sin(a) * r * 0.62f * k, r * 0.3f * k, hsv(0.06f, 0.8f, 0.85f));
      }
      face(c, x, y + bob, r * 0.55f * k, 0.11f, Happy, t);
      circle(c, x, y + bob + r * 0.03f, r * 0.07f, hsv(0.0f, 0.5f, 0.4f));
      circle(c, x - r * 0.42f, y + bob - r * 0.52f, r * 0.12f, hsv(0.11f, 0.5f, 1.0f));
      circle(c, x + r * 0.42f, y + bob - r * 0.52f, r * 0.12f, hsv(0.11f, 0.5f, 1.0f));
      star(c, x + r * 0.75f, y - r * 0.75f, r * 0.2f * pop, t * 0.6f, hsv(0.13f, 0.7f, 1.0f));
      break;
    }
    case P::Seed: {
      // Grows over 6 s, blooms, rests, starts again.
      const float k = clamp01(std::fmod(t, 9.0f) / 6.0f);
      const uint16_t green = hsv(0.33f, 0.7f, 0.85f);
      c.fillEllipse(px(x), px(y + r * 0.75f), px(r * 0.8f), px(r * 0.2f), hsv(0.07f, 0.6f, 0.45f));
      const float top = y + r * 0.7f - k * r * 1.2f;
      wideLine(c, x, y + r * 0.7f, x + r * 0.05f * wave(t, 1.3f), top, r * 0.07f, green);
      if (k > 0.3f) leaf(c, x, y + r * 0.4f, r * 0.35f * clamp01((k - 0.3f) * 3), -0.5f, green);
      if (k > 0.5f) leaf(c, x, y + r * 0.15f, r * 0.35f * clamp01((k - 0.5f) * 3), kPi + 0.5f, green);
      if (k > 0.8f) flower(c, x + r * 0.05f * wave(t, 1.3f), top, r * 0.35f * clamp01((k - 0.8f) * 5) * pop, 0.92f, 6, t * 0.3f);
      else circle(c, x, top, r * 0.08f, hsv(0.25f, 0.6f, 0.9f));
      break;
    }
    case P::Stairs: {
      const uint16_t step = hsv(0.08f, 0.55f, 0.9f);
      for (int i = 0; i < 4; ++i) {
        rect(c, x - r * 0.6f + i * r * 0.4f, y + r * 0.6f - i * r * 0.22f, r * 0.42f, r * 0.2f + i * r * 0.44f + 2, r * 0.04f,
             hsv(0.08f - i * 0.02f, 0.55f, 0.6f + i * 0.1f));
      }
      (void)step;
      // A ball hops up a step at a time.
      const float k = std::fmod(t * 0.6f, 4.0f);
      const int s = static_cast<int>(k);
      const float f = k - s, hop = std::sin(f * kPi) * r * 0.25f;
      const float bx = x - r * 0.6f + (s + f) * r * 0.4f, by = y + r * 0.42f - (s + f) * r * 0.22f - hop;
      if (s < 3) circle(c, bx, by, r * 0.13f * pop, hsv(0.55f, 0.6f, 1.0f));
      star(c, x + r * 0.6f, y - r * 0.55f, r * 0.22f * (s == 3 ? 1.3f : 1.0f) * pop, t * 0.5f, hsv(0.13f, 0.7f, 1.0f));
      if (s == 3) circle(c, x + r * 0.6f, y - r * 0.27f, r * 0.13f, hsv(0.55f, 0.6f, 1.0f));
      break;
    }
    case P::Snail: {
      const float k = std::fmod(t * 0.07f, 1.0f);
      const float sx = x - r * 0.7f + k * r * 1.2f, sy = y + r * 0.35f;
      for (int i = 0; i < 6; ++i) circle(c, sx - r * 0.3f - i * r * 0.12f, sy + r * 0.2f, r * 0.03f, hsv(0.55f, 0.3f, 0.6f - i * 0.08f));
      c.fillEllipse(px(sx), px(sy + r * 0.18f), px(r * 0.45f), px(r * 0.1f), hsv(0.12f, 0.45f, 0.95f));
      circle(c, sx - r * 0.05f, sy - r * 0.05f, r * 0.3f * pop, hsv(0.9f, 0.55f, 0.95f));
      ring(c, sx - r * 0.05f, sy - r * 0.05f, r * 0.17f, r * 0.05f, hsv(0.9f, 0.6f, 0.6f));
      circle(c, sx - r * 0.05f, sy - r * 0.05f, r * 0.06f, hsv(0.9f, 0.6f, 0.6f));
      wideLine(c, sx + r * 0.35f, sy + r * 0.1f, sx + r * 0.42f, sy - r * 0.18f, r * 0.03f, hsv(0.12f, 0.45f, 0.95f));
      circle(c, sx + r * 0.42f, sy - r * 0.2f, r * 0.05f, hsv(0.12f, 0.45f, 0.95f));
      // The flag to get to.
      wideLine(c, x + r * 0.75f, y + r * 0.5f, x + r * 0.75f, y - r * 0.3f, r * 0.04f, kWhite);
      tri(c, x + r * 0.75f, y - r * 0.3f, x + r * 0.75f, y - r * 0.08f, x + r * 0.5f, y - r * 0.19f, hsv(0.36f, 0.7f, 1.0f));
      break;
    }
    case P::Puzzle: {
      // Two pieces slide together, click, and sparkle.
      const float k = clamp01(std::fmod(t, 5.0f) / 2.5f);
      const float gap = (1.0f - k * k) * r * 0.4f;
      const uint16_t a = hsv(0.55f, 0.6f, 1.0f), b = hsv(0.95f, 0.5f, 1.0f);
      rect(c, x - r * 0.33f - gap, y, r * 0.6f, r * 0.6f, r * 0.08f, a);
      circle(c, x - r * 0.02f - gap, y, r * 0.13f, a);
      rect(c, x + r * 0.33f + gap, y, r * 0.6f, r * 0.6f, r * 0.08f, b);
      circle(c, x - r * 0.02f - gap, y, r * 0.13f, a);
      if (k >= 1.0f) twinkles(c, x, y, r * 0.75f, t, 7, 0.13f);
      break;
    }
    case P::Hands: {
      // A big hand and a small hand reaching for each other, hearts between.
      const float reach = r * 0.06f * wave(t, 1.5f);
      auto hand = [&](float hx, float hy, float s, float dir, uint16_t col) {
        rect(c, hx, hy, s * 0.55f, s * 0.6f, s * 0.2f, col);
        for (int f = 0; f < 4; ++f) {
          const float fy = hy - s * 0.22f + f * s * 0.15f;
          wideLine(c, hx + dir * s * 0.2f, fy, hx + dir * s * 0.55f, fy, s * 0.12f, col);
        }
        wideLine(c, hx, hy - s * 0.3f, hx + dir * s * 0.25f, hy - s * 0.48f, s * 0.12f, col);
        wideLine(c, hx - dir * s * 0.2f, hy + s * 0.1f, hx - dir * s * 0.7f, hy + s * 0.25f, s * 0.3f, col);
      };
      hand(x - r * 0.45f + reach, y, r * 0.9f, 1.0f, hsv(0.07f, 0.4f, 1.0f));
      hand(x + r * 0.5f - reach, y + r * 0.1f, r * 0.6f, -1.0f, hsv(0.06f, 0.5f, 0.85f));
      heart(c, x + r * 0.05f, y - r * 0.6f + bob, r * 0.2f * pop, 0.96f);
      break;
    }
    case P::Tree: {
      // A tree that grows a little bigger with each beat and sways.
      const float g = 0.85f + 0.08f * wave(t, 0.5f) + 0.06f * beat;
      rect(c, x, y + r * 0.45f, r * 0.22f, r * 0.6f, r * 0.05f, hsv(0.07f, 0.6f, 0.55f));
      const float s = r * 0.05f * wave(t, 1.1f);
      const uint16_t g1 = hsv(0.33f, 0.65f, 0.75f), g2 = hsv(0.3f, 0.6f, 0.95f);
      circle(c, x - r * 0.3f + s, y - r * 0.1f, r * 0.38f * g, g1);
      circle(c, x + r * 0.32f + s, y - r * 0.05f, r * 0.36f * g, g1);
      circle(c, x + s, y - r * 0.42f, r * 0.42f * g, g2);
      for (int i = 0; i < 4; ++i) circle(c, x + s + r * 0.35f * std::cos(i * 1.7f), y - r * 0.3f + r * 0.25f * std::sin(i * 1.7f), r * 0.07f, hsv(0.0f, 0.7f, 1.0f));
      c.fillEllipse(px(x), px(y + r * 0.77f), px(r * 0.6f), px(r * 0.08f), hsv(0.33f, 0.6f, 0.4f));
      break;
    }
    case P::Faces: {
      const Mood moods[4] = {Happy, Sad, Cross, Sleepy};
      const float hues[4] = {0.12f, 0.58f, 0.02f, 0.75f};
      for (int i = 0; i < 4; ++i) {
        const float a = kPi * (1.15f + i * 0.233f);
        const float fx0 = x + std::cos(a) * r * 0.62f, fy = y + r * 0.15f + std::sin(a) * r * 0.5f + r * 0.04f * wave(t, 2.0f, i);
        face(c, fx0, fy, r * 0.3f * pop, hues[i], moods[i], t);
      }
      heart(c, x, y + r * 0.45f, r * 0.32f * (1 + 0.06f * std::fabs(wave(t, 3.0f))), 0.96f);
      break;
    }
    case P::Balloon: {
      const float k = breath(t);
      const float br = r * (0.3f + 0.4f * k);
      const float by = y - r * 0.1f;
      arc(c, x + r * 0.08f, by + br + r * 0.3f, r * 0.15f, -kPi * 0.5f, kPi * 0.5f, r * 0.02f, kWhite);
      wideLine(c, x, by + br, x + r * 0.08f, y + r * 0.85f, r * 0.02f, kWhite);
      tri(c, x - r * 0.06f, by + br + r * 0.06f, x + r * 0.06f, by + br + r * 0.06f, x, by + br - r * 0.02f, hsv(0.9f, 0.6f, 0.9f));
      c.fillEllipse(px(x), px(by), px(br * 0.92f), px(br), hsv(0.9f, 0.55f, 1.0f));
      c.fillEllipse(px(x - br * 0.35f), px(by - br * 0.4f), px(br * 0.15f), px(br * 0.25f), hsv(0.9f, 0.2f, 1.0f));
      break;
    }
    case P::Rain: {
      // A little rain, then a rainbow: feelings pass.
      const float k = std::fmod(t, 8.0f);
      const float bow = clamp01((k - 3.5f) / 1.5f) * clamp01((8.0f - k) / 1.0f);
      if (bow > 0.05f) {
        const float hues[5] = {0.0f, 0.08f, 0.15f, 0.36f, 0.6f};
        for (int i = 0; i < 5; ++i) arc(c, x, y + r * 0.4f, r * (0.9f - i * 0.1f), kPi, 2 * kPi, r * 0.1f, hsv(hues[i], 0.7f, bow));
      }
      for (int i = 0; i < 7; ++i) {
        const float d = std::fmod(t * 0.9f + i * 0.37f, 1.0f);
        if (k > 4.0f) continue;
        circle(c, x - r * 0.45f + i * r * 0.15f, y - r * 0.05f + d * r * 0.7f, r * 0.04f, hsv(0.58f, 0.6f, 1.0f));
      }
      cloud(c, x, y - r * 0.35f, r * 0.5f * pop, hsv(0.6f, 0.15f, 0.75f + 0.25f * bow));
      if (bow > 0.3f) dustyprops::sun(c, x + r * 0.65f, y - r * 0.7f, r * 0.18f, bow, t);
      break;
    }
    case P::Stomp: {
      // Two feet, stomping in turn, with bumps where they land.
      for (int i = 0; i < 2; ++i) {
        const float ph = std::fmod(t * 1.2f + i * 0.5f, 1.0f);
        const float up = ph < 0.5f ? std::sin(ph * 2 * kPi) * r * 0.35f : 0.0f;
        const float fx0 = x + (i == 0 ? -1 : 1) * r * 0.32f, fy = y + r * 0.3f - up;
        c.fillEllipse(px(fx0), px(fy), px(r * 0.24f), px(r * 0.36f), hsv(0.07f, 0.4f, 1.0f));
        for (int k = 0; k < 5; ++k) circle(c, fx0 - r * 0.16f + k * r * 0.08f, fy - r * 0.38f - (k == 0 ? r * 0.03f : 0), r * 0.06f, hsv(0.07f, 0.4f, 1.0f));
        if (ph > 0.5f && ph < 0.7f) {
          for (int k = -1; k <= 1; ++k) wideLine(c, fx0 + k * r * 0.2f, y + r * 0.75f, fx0 + k * r * 0.32f, y + r * 0.88f, r * 0.04f, hsv(0.13f, 0.6f, 1.0f));
        }
      }
      break;
    }
    case P::Talk: {
      face(c, x - r * 0.42f, y + r * 0.35f, r * 0.36f, 0.12f, Talking, t);
      face(c, x + r * 0.5f, y + r * 0.4f, r * 0.32f, 0.85f, Calm, t);
      rect(c, x + r * 0.05f, y - r * 0.45f, r * 0.85f, r * 0.5f, r * 0.2f, kWhite);
      tri(c, x - r * 0.25f, y - r * 0.25f, x - r * 0.05f, y - r * 0.25f, x - r * 0.35f, y - r * 0.05f, kWhite);
      heart(c, x + r * 0.05f, y - r * 0.45f, r * 0.17f * pop * (1 + 0.1f * std::fabs(wave(t, 3.0f))), 0.96f);
      break;
    }
    case P::WarmHeart: {
      for (int i = 0; i < 3; ++i) {
        const float k = std::fmod(t * 0.5f + i / 3.0f, 1.0f);
        const float wx = x + (i - 1) * r * 0.3f;
        for (int s = 0; s < 4; ++s) {
          const float sy = y - r * 0.4f - (k + s * 0.08f) * r * 0.6f;
          circle(c, wx + r * 0.06f * wave(sy * 0.08f, 1.0f), sy, r * 0.035f, hsv(0.05f, 0.6f, 1.0f - k));
        }
      }
      circle(c, x, y + r * 0.2f, r * 0.7f * pop, hsv(0.04f, 0.7f, 0.25f));
      heart(c, x, y + r * 0.2f, r * 0.6f * pop, 0.02f);
      break;
    }
    case P::TwoHearts: {
      heart(c, x - r * 0.25f, y - r * 0.05f + bob, r * 0.55f * pop, 0.95f);
      heart(c, x + r * 0.45f, y + r * 0.3f - bob, r * 0.35f * pop, 0.85f);
      twinkles(c, x, y, r * 0.95f, t, 5, 0.9f);
      break;
    }
    case P::Smile: {
      for (int i = 0; i < 10; ++i) {
        const float a = i * kPi / 5 + t * 0.3f;
        wideLine(c, x + std::cos(a) * r * 0.75f, y + std::sin(a) * r * 0.75f, x + std::cos(a) * r * 0.92f,
                 y + std::sin(a) * r * 0.92f, r * 0.06f, hsv(0.12f, 0.7f, 1.0f));
      }
      face(c, x, y + bob, r * 0.65f * pop, 0.13f, Happy, t);
      break;
    }
    case P::Cookie: {
      // A cookie breaks in two and the halves go to two friends.
      const float k = clamp01((std::fmod(t, 5.0f) - 1.0f) / 1.0f);
      const float apart = k * r * 0.35f;
      const uint16_t dough = hsv(0.08f, 0.55f, 0.9f), chip = hsv(0.05f, 0.7f, 0.35f);
      for (int s = -1; s <= 1; s += 2) {
        const float hx = x + s * apart;
        arc(c, hx, y, r * 0.22f, s < 0 ? kPi * 0.5f : -kPi * 0.5f, s < 0 ? kPi * 1.5f : kPi * 0.5f, r * 0.44f, dough);
        circle(c, hx + s * r * 0.2f, y - r * 0.15f, r * 0.06f, chip);
        circle(c, hx + s * r * 0.3f, y + r * 0.15f, r * 0.05f, chip);
        circle(c, hx + s * r * 0.12f, y + r * 0.28f, r * 0.05f, chip);
      }
      if (k > 0.5f) {
        heart(c, x - r * 0.6f, y - r * 0.6f, r * 0.15f, 0.96f);
        heart(c, x + r * 0.6f, y - r * 0.6f, r * 0.15f, 0.96f);
      }
      break;
    }
    case P::Bandage: {
      heart(c, x, y + bob, r * 0.8f * pop, 0.97f);
      // A plaster across it.
      const float a = -0.6f, ca = std::cos(a), sa = std::sin(a);
      wideLine(c, x - ca * r * 0.5f, y + bob - sa * r * 0.5f, x + ca * r * 0.5f, y + bob + sa * r * 0.5f, r * 0.26f, hsv(0.08f, 0.35f, 1.0f));
      rect(c, x, y + bob, r * 0.18f, r * 0.18f, r * 0.04f, hsv(0.08f, 0.5f, 0.85f));
      twinkles(c, x, y, r * 0.95f, t, 4, 0.95f);
      break;
    }
    case P::Ripple: {
      // A pebble drops; its rings spread right to the edge.
      for (int i = 0; i < 4; ++i) {
        const float k = std::fmod(t * 0.35f + i * 0.25f, 1.0f);
        c.drawEllipse(px(x), px(y + r * 0.3f), px(k * r * 1.0f), px(k * r * 0.35f), hsv(0.5f, 0.5f, 1.0f - k));
        c.drawEllipse(px(x), px(y + r * 0.3f), px(k * r * 1.0f + 1), px(k * r * 0.35f + 1), hsv(0.5f, 0.5f, 1.0f - k));
      }
      const float drop = std::fmod(t * 0.35f, 1.0f);
      if (drop < 0.3f) circle(c, x, y - r * 0.6f + drop / 0.3f * r * 0.85f, r * 0.08f, hsv(0.6f, 0.1f, 0.85f));
      heart(c, x, y - r * 0.5f, r * 0.2f * pop, 0.4f);
      break;
    }
    case P::Bulb: {
      const float glow = 0.75f + 0.25f * wave(t, 2.0f) * 0.5f + 0.25f * beat;
      for (int i = 0; i < 8; ++i) {
        const float a = i * kPi / 4 - kPi / 2;
        wideLine(c, x + std::cos(a) * r * 0.62f, y - r * 0.15f + std::sin(a) * r * 0.62f, x + std::cos(a) * r * 0.85f * glow,
                 y - r * 0.15f + std::sin(a) * r * 0.85f * glow, r * 0.06f, hsv(0.13f, 0.6f, glow));
      }
      circle(c, x, y - r * 0.15f, r * 0.48f, hsv(0.13f, 0.55f, glow));
      rect(c, x, y + r * 0.42f, r * 0.36f, r * 0.3f, r * 0.06f, hsv(0.6f, 0.1f, 0.7f));
      wideLine(c, x - r * 0.16f, y + r * 0.38f, x + r * 0.16f, y + r * 0.38f, r * 0.03f, hsv(0.6f, 0.1f, 0.4f));
      wideLine(c, x - r * 0.16f, y + r * 0.47f, x + r * 0.16f, y + r * 0.47f, r * 0.03f, hsv(0.6f, 0.1f, 0.4f));
      circle(c, x - r * 0.15f, y - r * 0.3f, r * 0.1f, hsv(0.13f, 0.1f, 1.0f));
      break;
    }
    case P::Voice: {
      face(c, x - r * 0.35f, y + r * 0.2f, r * 0.45f * pop, 0.55f, Talking, t);
      for (int i = 0; i < 3; ++i) {
        const float k = std::fmod(t * 0.4f + i / 3.0f, 1.0f);
        dustyprops::note(c, x + r * 0.15f + k * r * 0.65f, y - r * 0.05f - k * r * 0.6f + r * 0.05f * wave(t, 4, i), r * 0.25f,
                         0.8f + i * 0.08f, 1.0f - k * 0.5f);
      }
      break;
    }
    case P::Flowers: {
      const float hues[5] = {0.95f, 0.13f, 0.6f, 0.78f, 0.05f};
      const int petals[5] = {5, 6, 8, 4, 7};
      for (int i = 0; i < 5; ++i) {
        const float fx0 = x - r * 0.72f + i * r * 0.36f, top = y - r * 0.05f - (i % 2) * r * 0.2f + r * 0.03f * wave(t, 2.0f, i);
        wideLine(c, fx0, top, fx0, y + r * 0.7f, r * 0.04f, hsv(0.33f, 0.6f, 0.8f));
        flower(c, fx0, top, r * (0.2f + 0.03f * (i % 2)) * pop, hues[i], petals[i], t * 0.2f * (i % 2 ? 1 : -1));
      }
      break;
    }
    case P::Magnifier: {
      // A magnifying glass looks over a ladybird.
      const float mx = x + r * 0.25f * wave(t, 0.7f), my = y - r * 0.1f + r * 0.1f * wave(t, 0.9f);
      const float lx = x - r * 0.1f, ly = y + r * 0.05f;
      circle(c, lx, ly, r * 0.18f, hsv(0.0f, 0.75f, 0.95f));
      wideLine(c, lx, ly - r * 0.18f, lx, ly + r * 0.18f, r * 0.03f, kBlack);
      circle(c, lx, ly - r * 0.2f, r * 0.08f, hsv(0.0f, 0.0f, 0.2f));
      circle(c, lx - r * 0.08f, ly + r * 0.02f, r * 0.04f, kBlack);
      circle(c, lx + r * 0.08f, ly + r * 0.06f, r * 0.04f, kBlack);
      ring(c, mx, my, r * 0.42f * pop, r * 0.1f, hsv(0.6f, 0.3f, 0.85f));
      wideLine(c, mx + r * 0.32f, my + r * 0.32f, mx + r * 0.7f, my + r * 0.7f, r * 0.16f, hsv(0.07f, 0.6f, 0.7f));
      circle(c, mx - r * 0.2f, my - r * 0.2f, r * 0.05f, kWhite);
      break;
    }
    case P::Laugh: {
      const float jiggle = std::fabs(wave(t, 7.0f)) * r * 0.04f;
      face(c, x, y - jiggle, r * 0.62f * pop, 0.12f, Laughing, t);
      for (int i = 0; i < 2; ++i) {
        const float k = std::fmod(t * 0.6f + i * 0.5f, 1.0f);
        const float sx = x + (i ? 1 : -1) * (r * 0.75f + k * r * 0.1f), sy = y - r * 0.5f - k * r * 0.3f;
        star(c, sx, sy, r * 0.12f * (1 - k * 0.5f), t, hsv(0.13f, 0.6f, 1 - k * 0.6f));
      }
      break;
    }
    case P::Rainbow: {
      const float hues[6] = {0.0f, 0.07f, 0.14f, 0.36f, 0.58f, 0.77f};
      const float shine = 0.85f + 0.15f * beat;
      for (int i = 0; i < 6; ++i) arc(c, x, y + r * 0.4f, r * (0.92f - i * 0.11f), kPi, 2 * kPi, r * 0.11f, hsv(hues[i], 0.7f, shine));
      cloud(c, x - r * 0.72f, y + r * 0.42f, r * 0.25f, kWhite);
      cloud(c, x + r * 0.72f, y + r * 0.42f, r * 0.25f, kWhite);
      twinkles(c, x, y, r, t, 6, 0.0f);
      break;
    }
    case P::Hug: {
      const float squeeze = 0.5f + 0.5f * std::sin(t * 2.0f);
      heart(c, x, y, r * (0.45f + 0.05f * squeeze) * pop, 0.96f);
      const uint16_t arm = hsv(0.07f, 0.4f, 1.0f);
      const float reach = 0.35f + 0.25f * squeeze;
      arc(c, x, y, r * 0.62f, kPi * (1.0f - reach), kPi * 1.0f + 0.2f, r * 0.16f, arm);
      arc(c, x, y, r * 0.62f, -0.2f, kPi * reach, r * 0.16f, arm);
      arc(c, x, y, r * 0.62f, kPi * 1.0f + 0.2f, kPi * (1.0f + reach * 0.6f), r * 0.16f, arm);
      arc(c, x, y, r * 0.62f, kPi * (2.0f - reach * 0.6f), 2 * kPi - 0.2f, r * 0.16f, arm);
      break;
    }
    case P::Cape: {
      const float flap = wave(t, 3.0f);
      tri(c, x - r * 0.2f, y - r * 0.2f, x + r * 0.2f, y - r * 0.2f, x - r * 0.55f + flap * r * 0.08f, y + r * 0.75f, hsv(0.0f, 0.75f, 0.9f));
      tri(c, x - r * 0.2f, y - r * 0.2f, x + r * 0.2f, y - r * 0.2f, x + r * 0.55f + flap * r * 0.1f, y + r * 0.72f, hsv(0.0f, 0.75f, 0.8f));
      person(c, x, y + r * 0.05f, r * 0.9f * pop, 0.6f, 0.0f, true);
      star(c, x, y + r * 0.1f, r * 0.12f, 0.0f, hsv(0.13f, 0.7f, 1.0f));
      twinkles(c, x, y, r * 0.9f, t, 4, 0.13f);
      break;
    }
    case P::Wiggle: {
      const uint16_t skin = hsv(0.07f, 0.4f, 1.0f);
      rect(c, x, y + r * 0.3f, r * 0.7f, r * 0.62f, r * 0.25f, skin);
      for (int f = 0; f < 4; ++f) {
        const float a = -kPi / 2 + (f - 1.5f) * 0.32f + 0.18f * wave(t, 9.0f, f * 1.3f);
        const float bx = x + (f - 1.5f) * r * 0.17f, by = y + r * 0.05f;
        wideLine(c, bx, by, bx + std::cos(a) * r * 0.5f, by + std::sin(a) * r * 0.5f, r * 0.15f, skin);
      }
      const float ta = kPi + 0.6f + 0.2f * wave(t, 8.0f);
      wideLine(c, x - r * 0.3f, y + r * 0.35f, x - r * 0.3f + std::cos(ta) * r * 0.4f, y + r * 0.35f + std::sin(ta) * r * 0.4f, r * 0.16f, skin);
      for (int i = 0; i < 3; ++i) {
        const float k = std::fmod(t * 2.0f + i * 0.33f, 1.0f);
        arc(c, x, y - r * 0.2f, r * (0.6f + k * 0.3f), -kPi * 0.8f, -kPi * 0.2f, r * 0.03f, hsv(0.13f, 0.5f, 1 - k));
      }
      break;
    }
    case P::Think: {
      face(c, x - r * 0.45f, y + r * 0.45f, r * 0.33f, 0.12f, Calm, t);
      circle(c, x - r * 0.15f, y + r * 0.05f, r * 0.05f, kWhite);
      circle(c, x - r * 0.02f, y - r * 0.1f, r * 0.08f, kWhite);
      const float bx = x + r * 0.3f, by = y - r * 0.45f;
      circle(c, bx, by, r * 0.45f * pop, kWhite);
      circle(c, bx - r * 0.35f, by + r * 0.1f, r * 0.2f, kWhite);
      circle(c, bx + r * 0.35f, by + r * 0.12f, r * 0.2f, kWhite);
      // Something happy inside: a sun, a heart and a flower, in turn.
      const int which = static_cast<int>(t / 2.5f) % 3;
      if (which == 0) dustyprops::sun(c, bx, by, r * 0.2f, 1.0f, t);
      else if (which == 1) heart(c, bx, by, r * 0.28f, 0.96f);
      else flower(c, bx, by, r * 0.2f, 0.85f, 6, t * 0.3f);
      break;
    }
    case P::Gift: {
      const float wob = 0.06f * wave(t, 3.0f);
      const float gx = x, gy = y + r * 0.25f;
      rect(c, gx, gy, r * 0.9f, r * 0.7f, r * 0.08f, hsv(0.55f, 0.6f, 0.95f));
      rect(c, gx, gy, r * 0.16f, r * 0.7f, 0, hsv(0.95f, 0.6f, 1.0f));
      rect(c, gx, gy - r * 0.38f, r * 1.0f, r * 0.18f, r * 0.05f, hsv(0.55f, 0.5f, 1.0f));
      fastdraw::wedgeLine(c, gx, gy - r * 0.48f, gx - r * 0.3f, gy - r * (0.72f + wob), r * 0.05f, r * 0.12f, hsv(0.95f, 0.6f, 1.0f));
      fastdraw::wedgeLine(c, gx, gy - r * 0.48f, gx + r * 0.3f, gy - r * (0.72f - wob), r * 0.05f, r * 0.12f, hsv(0.95f, 0.6f, 1.0f));
      const float k = std::fmod(t * 0.4f, 1.0f);
      heart(c, x + r * 0.55f, y - r * 0.4f - k * r * 0.4f, r * 0.18f * pop, 0.96f);
      break;
    }
    case P::Cool: {
      heart(c, x, y + bob, r * 0.78f * pop, 0.4f);
      // Sunglasses.
      const uint16_t shade = hsv(0.6f, 0.4f, 0.12f);
      rect(c, x - r * 0.24f, y + bob - r * 0.12f, r * 0.36f, r * 0.24f, r * 0.1f, shade);
      rect(c, x + r * 0.24f, y + bob - r * 0.12f, r * 0.36f, r * 0.24f, r * 0.1f, shade);
      wideLine(c, x - r * 0.1f, y + bob - r * 0.16f, x + r * 0.1f, y + bob - r * 0.16f, r * 0.05f, shade);
      wideLine(c, x - r * 0.32f, y + bob - r * 0.2f, x - r * 0.22f, y + bob - r * 0.08f, r * 0.03f, kWhite);
      arc(c, x, y + bob + r * 0.06f, r * 0.18f, 0.4f, kPi - 0.4f, r * 0.05f, shade);
      twinkles(c, x, y, r * 0.95f, t, 4, 0.4f);
      break;
    }
    case P::Brain: {
      const uint16_t pink = hsv(0.93f, 0.4f, 1.0f), fold = hsv(0.93f, 0.55f, 0.75f);
      const float k = pop * (1 + 0.03f * wave(t, 2.0f));
      const float bx = x, by = y + r * 0.15f;
      for (int i = 0; i < 6; ++i) {
        const float a = kPi + i * kPi / 5;
        circle(c, bx + std::cos(a) * r * 0.38f * k, by + std::sin(a) * r * 0.3f * k, r * 0.26f * k, pink);
      }
      c.fillEllipse(px(bx), px(by), px(r * 0.6f * k), px(r * 0.36f * k), pink);
      arc(c, bx - r * 0.2f, by - r * 0.05f, r * 0.15f, kPi, 2 * kPi, r * 0.04f, fold);
      arc(c, bx + r * 0.2f, by, r * 0.15f, 0, kPi, r * 0.04f, fold);
      wideLine(c, bx, by - r * 0.4f, bx, by + r * 0.3f, r * 0.03f, fold);
      // A sprout on top that keeps growing, and sparkles.
      const float g = clamp01(std::fmod(t, 6.0f) / 3.0f);
      const uint16_t green = hsv(0.33f, 0.7f, 0.85f);
      wideLine(c, bx, by - r * 0.45f, bx, by - r * (0.45f + 0.3f * g), r * 0.05f, green);
      if (g > 0.4f) {
        leaf(c, bx, by - r * (0.45f + 0.3f * g), r * 0.28f * g, -0.6f, green);
        leaf(c, bx, by - r * (0.45f + 0.3f * g), r * 0.28f * g, kPi + 0.6f, green);
      }
      twinkles(c, x, y, r * 0.95f, t, 5, 0.13f);
      break;
    }
    case P::Sunshine: {  // update 42: a big smiling sun, its rays turning slowly
      const float k = pop * (1.0f + 0.04f * wave(t, 2.0f));
      circle(c, x, y, r * 0.98f, hsv(0.12f, 0.6f, 0.16f));
      for (int i = 0; i < 12; ++i) {
        const float a = t * 0.35f + i * kPi / 6, l = (i % 2 ? 0.8f : 0.9f) * r * k;
        wideLine(c, x + std::cos(a) * r * 0.5f * k, y + std::sin(a) * r * 0.5f * k, x + std::cos(a) * l, y + std::sin(a) * l,
                 r * 0.05f, hsv(0.11f, 0.75f, 1.0f));
      }
      circle(c, x, y + bob, r * 0.45f * k, hsv(0.13f, 0.7f, 1.0f));
      face(c, x, y + bob, r * 0.4f * k, 0.13f, Happy, t);
      break;
    }
    case P::Universe: {  // update 42: a spiral of stars round a small ringed planet, with a heart at its middle
      for (int i = 0; i < 40; ++i) {
        const float k = i / 40.0f, arm = (i % 2) * kPi;
        const float a = arm + k * 5.0f + t * 0.25f, d = r * (0.12f + 0.8f * k);
        const float tw = 0.5f + 0.5f * wave(t, 3.0f, i * 1.7f);
        circle(c, x + std::cos(a) * d, y + std::sin(a) * d * 0.7f, r * (0.025f + 0.025f * tw), hsv(0.62f + 0.2f * k, 0.35f, 0.6f + 0.4f * tw));
      }
      const float px0 = x + r * 0.45f, py0 = y - r * 0.45f + bob;
      c.fillEllipse(static_cast<int>(px0), static_cast<int>(py0), static_cast<int>(r * 0.3f), static_cast<int>(r * 0.07f), hsv(0.08f, 0.5f, 0.9f));
      circle(c, px0, py0, r * 0.17f, hsv(0.78f, 0.55f, 0.95f));
      heart(c, x, y, r * 0.2f * pop, 0.95f);
      twinkles(c, x, y, r, t, 6, 0.6f);
      break;
    }
    case P::Island: {  // update 42: Tir na nOg, a green island over the sea at sunset, with a rainbow
      circle(c, x, y, r * 0.98f, hsv(0.62f, 0.55f, 0.22f));
      dustyprops::sun(c, x, y + r * 0.05f, r * 0.32f, 1.0f, t);
      for (int i = 0; i < 5; ++i) {
        arc(c, x, y + r * 0.35f, r * (0.78f - i * 0.07f), kPi + 0.15f, 2 * kPi - 0.15f, r * 0.06f, hsv(i * 0.16f, 0.65f, 1.0f));
      }
      c.fillEllipse(static_cast<int>(x), static_cast<int>(y + r * 0.42f), static_cast<int>(r * 0.62f), static_cast<int>(r * 0.2f), hsv(0.33f, 0.65f, 0.7f));
      circle(c, x - r * 0.22f, y + r * 0.27f + bob * 0.5f, r * 0.14f, hsv(0.33f, 0.7f, 0.55f));
      circle(c, x + r * 0.18f, y + r * 0.25f, r * 0.17f, hsv(0.31f, 0.7f, 0.6f));
      // The sea round it, with little waves rolling by.
      c.fillEllipse(static_cast<int>(x), static_cast<int>(y + r * 0.6f), static_cast<int>(r * 0.85f), static_cast<int>(r * 0.2f), hsv(0.57f, 0.7f, 0.65f));
      for (int i = 0; i < 4; ++i) {
        const float wx = x + r * (-0.55f + 0.37f * i) + r * 0.08f * wave(t, 1.2f, i);
        arc(c, wx, y + r * 0.66f, r * 0.1f, kPi + 0.3f, 2 * kPi - 0.3f, r * 0.03f, hsv(0.55f, 0.25f, 1.0f));
      }
      c.fillEllipse(static_cast<int>(x), static_cast<int>(y + r * 0.42f), static_cast<int>(r * 0.5f), static_cast<int>(r * 0.15f), hsv(0.33f, 0.65f, 0.7f));
      twinkles(c, x, y - r * 0.2f, r * 0.8f, t, 4, 0.13f);
      break;
    }
    default:
      break;
  }
}

}  // namespace kindpics
