#include "patterns/newyear/NewYearDraw.h"

#include <cmath>
#include <cstdio>

#include "patterns/rampage/xmas.h"
#include "patterns/fastdraw.h"
#include "patterns/newyear/NewYearScenes.h"

using namespace xmas;

namespace newyear {

namespace {

constexpr float kBurstEvery = 0.45f;  // seconds between fireworks
constexpr float kBurstLife = 1.8f;

// Fireworks going off every kBurstEvery seconds, each with its own place
// and colour, sparks spreading, falling and fading.
void fireworks(M5Canvas& c, float t, float pulse, float dim) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const int newest = static_cast<int>(t / kBurstEvery);
  const int live = static_cast<int>(kBurstLife / kBurstEvery) + 1;
  for (int k = newest - live; k <= newest; ++k) {
    if (k < 0) continue;
    const float age = t - k * kBurstEvery;
    if (age < 0.0f || age > kBurstLife) continue;
    const uint32_t seed = static_cast<uint32_t>(k) * 7u + 3u;
    const float a = kTwoPi * rnd(seed), d = R * 0.55f * std::sqrt(rnd(seed + 1));
    const float bx = cx + d * std::cos(a), by = cy + d * std::sin(a) - R * 0.1f;
    const float hue = rnd(seed + 2);
    const float spread = R * (0.26f + 0.16f * rnd(seed + 3)) * (1.0f - std::exp(-age * 3.5f));
    const float drop = R * 0.09f * age * age;
    const float fade = (1.0f - age / kBurstLife) * dim;
    const int sparks = 20;
    for (int i = 0; i < sparks; ++i) {
      const float sa = kTwoPi * i / sparks + rnd(seed + 4);
      const float x = bx + spread * std::cos(sa), y = by + spread * std::sin(sa) + drop;
      const float tx = bx + spread * 0.75f * std::cos(sa), ty = by + spread * 0.75f * std::sin(sa) + drop * 0.8f;
      const uint16_t col = hsv(hue + 0.04f * (i % 3), 0.75f, std::fmin(1.0f, fade * (1.0f + 0.5f * pulse)));
      fastdraw::wideLine(c, tx, ty, x, y, 2.0f, col);
      c.fillCircle(px(x), px(y), 2 + (pulse > 0.6f ? 1 : 0), col);
    }
    if (age < 0.15f) c.fillCircle(px(bx), px(by), px(R * 0.06f), white(dim));  // the bang
  }
}

void hearts(M5Canvas& c, float t, float pulse) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  for (int i = 0; i < 12; ++i) {
    const float speed = 0.18f + 0.12f * rnd(i * 3);
    const float u = std::fmod(t * speed + rnd(i * 3 + 1), 1.0f);  // 0 at the bottom, 1 at the top
    const float x = cx + R * 0.8f * (rnd(i * 3 + 2) - 0.5f) * 2.0f * 0.75f + R * 0.06f * std::sin(t * 2.0f + i);
    const float y = cy + R * 0.85f - u * R * 1.7f;
    const float s = R * (0.07f + 0.04f * rnd(i)) * (1.0f + 0.25f * pulse);
    heart(c, x, y, s, hsv(0.95f + 0.04f * rnd(i + 9), 0.75f, 0.9f * std::sin(u * 3.14159f)));
  }
}

}  // namespace

void drawLips(M5Canvas& c, float x, float y, float w, float bright) {
  const uint16_t lip = hsv(0.985f, 0.9f, 0.9f * bright);
  // Upper lip: two curves meeting in a dip, and the corners.
  c.fillEllipse(px(x - w * 0.19f), px(y - w * 0.08f), px(w * 0.26f), px(w * 0.14f), lip);
  c.fillEllipse(px(x + w * 0.19f), px(y - w * 0.08f), px(w * 0.26f), px(w * 0.14f), lip);
  c.fillTriangle(px(x - w * 0.5f), px(y), px(x - w * 0.15f), px(y - w * 0.13f), px(x - w * 0.1f), px(y + w * 0.02f), lip);
  c.fillTriangle(px(x + w * 0.5f), px(y), px(x + w * 0.15f), px(y - w * 0.13f), px(x + w * 0.1f), px(y + w * 0.02f), lip);
  c.fillTriangle(px(x - w * 0.08f), px(y - w * 0.23f), px(x + w * 0.08f), px(y - w * 0.23f), px(x), px(y - w * 0.13f),
                 TFT_BLACK);  // cupid's bow
  // Lower lip, fuller.
  c.fillEllipse(px(x), px(y + w * 0.08f), px(w * 0.4f), px(w * 0.19f), lip);
  c.fillTriangle(px(x - w * 0.5f), px(y), px(x - w * 0.3f), px(y - w * 0.02f), px(x - w * 0.3f), px(y + w * 0.1f), lip);
  c.fillTriangle(px(x + w * 0.5f), px(y), px(x + w * 0.3f), px(y - w * 0.02f), px(x + w * 0.3f), px(y + w * 0.1f), lip);
  // Where they meet, and a shine.
  fastdraw::wideLine(c, x - w * 0.47f, y, x, y + w * 0.025f, w * 0.018f + 1.0f, hsv(0.98f, 0.9f, 0.3f * bright));
  fastdraw::wideLine(c, x, y + w * 0.025f, x + w * 0.47f, y, w * 0.018f + 1.0f, hsv(0.98f, 0.9f, 0.3f * bright));
  c.fillEllipse(px(x - w * 0.1f), px(y + w * 0.13f), px(w * 0.11f), px(w * 0.035f), hsv(0.97f, 0.35f, bright));
}

void drawFinalCount(M5Canvas& c, int count, float frac, int year, float pulse) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  c.fillScreen(TFT_BLACK);
  // Update 72: the champagne bottle, shaking harder as midnight comes, its
  // cork easing up in the last three seconds.
  {
    const float left = count - frac;  // seconds to midnight
    const float shake = left < 10.0f ? (10.0f - left) / 10.0f : 0.0f;
    const float lift = left < 3.0f ? (3.0f - left) / 3.0f : 0.0f;
    nyscene::drawBottle(c, 10.0f - left, shake, lift);
  }
  // Sixty lights round the edge, going out as the second runs.
  const int lit = static_cast<int>((1.0f - frac) * 60.0f + 0.5f);
  const float heat = (10 - count) / 10.0f;  // gold to red as midnight comes
  for (int i = 0; i < 60; ++i) {
    const float a = kTwoPi * i / 60.0f - kTwoPi / 4.0f;
    const bool on = i < lit;
    c.fillCircle(px(cx + R * 0.86f * std::cos(a)), px(cy + R * 0.86f * std::sin(a)), on ? 4 : 2,
                 on ? hsv(0.13f - 0.13f * heat, 0.85f, 0.7f + 0.3f * pulse) : white(0.12f));
  }
  char text[8];
  std::snprintf(text, sizeof(text), "%d", count);
  const float pop = frac < 0.3f ? 1.0f + 0.35f * (1.0f - frac / 0.3f) : 1.0f;
  // The number up on the left and the year down on the right, either side
  // of the bottle (update 72).
  loudWord(c, text, cx - R * 0.36f, cy - R * 0.28f, 2.4f * pop * R / 233.0f, hsv(0.13f - 0.13f * heat, 0.6f, 1.0f),
           TFT_BLACK);
  std::snprintf(text, sizeof(text), "%d", year);
  word(c, text, cx + R * 0.40f, cy + R * 0.42f, 0.8f * R / 233.0f, white(0.7f), &fonts::FreeSansBold18pt7b);
}

namespace {

// Update 21's midnight, kept for when the pictures can't be opened.
void drawCheerDrawn(M5Canvas& c, float t, int year, float pulse) {

  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  c.fillScreen(TFT_BLACK);
  if (t < 0.25f) c.fillScreen(white(1.0f - t / 0.25f));  // the stroke of midnight
  // After the first few seconds it takes turns: the year, then a kiss.
  const bool kiss = t > 6.0f && static_cast<int>((t - 6.0f) / 4.0f) % 2 == 1;
  fireworks(c, t, pulse, kiss ? 0.45f : 1.0f);
  char text[8];
  std::snprintf(text, sizeof(text), "%d", year);
  if (!kiss) {
    const float grow = t < 0.6f ? 0.5f + 0.5f * t / 0.6f : 1.0f;
    loudWord(c, "HAPPY", cx, cy - R * 0.5f, 0.9f * R / 233.0f, white(), TFT_BLACK);
    loudWord(c, "NEW YEAR", cx, cy - R * 0.25f, 0.9f * R / 233.0f, white(), TFT_BLACK);
    loudWord(c, text, cx, cy + R * 0.2f, grow * (2.1f + 0.15f * pulse) * R / 233.0f, gold(), hsv(0.08f, 0.9f, 0.35f));
  } else {
    hearts(c, t, pulse);
    const float pucker = 1.0f - 0.18f * pulse;
    drawLips(c, cx, cy + R * 0.02f, R * 1.0f * pucker, 0.85f + 0.15f * pulse);
    loudWord(c, "MIDNIGHT KISS", cx, cy - R * 0.5f, 0.75f * R / 233.0f, hsv(0.95f, 0.5f, 1.0f), TFT_BLACK);
    loudWord(c, pulse > 0.5f ? "MWAH!" : "ask first", cx, cy + R * 0.48f, (pulse > 0.5f ? 0.8f : 0.55f) * R / 233.0f,
             pulse > 0.5f ? white() : hsv(0.95f, 0.4f, 0.8f), TFT_BLACK);
    word(c, text, cx, cy + R * 0.72f, 0.6f * R / 233.0f, gold(0.8f), &fonts::FreeSansBold18pt7b);
  }
}


void happy(M5Canvas& c, float t, const char* year, float pulse, float grow) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  (void)t;
  loudWord(c, "HAPPY", cx, cy - R * 0.5f, 0.9f * R / 233.0f, white(), TFT_BLACK);
  loudWord(c, "NEW YEAR", cx, cy - R * 0.25f, 0.9f * R / 233.0f, white(), TFT_BLACK);
  loudWord(c, year, cx, cy + R * 0.2f, grow * (2.1f + 0.15f * pulse) * R / 233.0f, gold(), hsv(0.08f, 0.9f, 0.35f));
}

void yearLine(M5Canvas& c, const char* year, float pulse) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  loudWord(c, year, cx, cy + R * 0.74f, (0.55f + 0.04f * pulse) * R / 233.0f, gold(), hsv(0.08f, 0.9f, 0.3f));
}

}  // namespace

// Update 72: the cork pops at midnight, then the pictures take turns, about
// 7 seconds each, with the year.
void drawCheer(M5Canvas& c, float t, int year, float pulse) {
  if (!nyscene::load()) {
    drawCheerDrawn(c, t, year, pulse);
    return;
  }
  char text[8];
  std::snprintf(text, sizeof(text), "%d", year);
  c.fillScreen(TFT_BLACK);
  constexpr float kPop = 5.0f, kLeave = 2.6f, kScene = 7.0f;
  if (t < kPop) {
    if (t > kLeave) fireworks(c, t - kLeave, pulse, std::fmin(1.0f, (t - kLeave) * 1.5f));
    nyscene::drawPop(c, t, pulse, kLeave);
    if (t > 0.05f && t < 1.1f) {
      const float cx = c.width() * 0.5f, R = cx;
      loudWord(c, "POP!", R * 0.62f, R * 0.55f, (0.9f + 0.4f * std::fmin(1.0f, t * 6.0f)) * R / 233.0f, white(),
               hsv(0.1f, 0.9f, 0.4f));
    }
    if (t > kLeave) happy(c, t, text, pulse, std::fmin(1.0f, 0.5f + (t - kLeave)));
    if (t < 0.1f) c.fillScreen(white(1.0f - t / 0.1f));  // the stroke of midnight
    return;
  }
  enum Kind { G, S, Kiss };
  struct Scene {
    Kind kind;
    int which;
    bool words;
  };
  static constexpr Scene kScenes[] = {
      {G, nyscene::kGridFireworks, false}, {S, nyscene::kToast, false},    {G, nyscene::kGridConfetti, true},
      {S, nyscene::kClock, false},        {Kiss, 0, false},               {G, nyscene::kGridToast, false},
      {S, nyscene::kBalloons, false},     {S, nyscene::kBall, false},     {S, nyscene::kFireworks, false},
      {S, nyscene::kConfetti, true},      {S, nyscene::kCork, false},
#ifndef TOTEM_TAP  // Boise drops a giant potato at midnight
      {S, nyscene::kPotato, false},
#endif
  };
  constexpr int kCount = sizeof(kScenes) / sizeof(kScenes[0]);
  const float u = t - kPop;
  const Scene& sc = kScenes[static_cast<int>(u / kScene) % kCount];
  const float in = std::fmod(u, kScene);
  bool shown = false;
  if (sc.kind == G) {
    shown = nyscene::drawGrid(c, static_cast<nyscene::Grid>(sc.which), in, pulse);
  } else if (sc.kind == S) {
    shown = nyscene::drawStill(c, static_cast<nyscene::Still>(sc.which), in, pulse);
    if (shown) nyscene::sparkles(c, t, pulse, 0.7f);
  }
  if (!shown) {
    drawCheerDrawn(c, 6.0f + (sc.kind == Kiss ? 4.0f : 0.0f) + std::fmod(in, 4.0f), year, pulse);
    return;
  }
  if (sc.words) {
    happy(c, t, text, pulse, 1.0f);
  } else {
    yearLine(c, text, pulse);
  }
}

}  // namespace newyear
