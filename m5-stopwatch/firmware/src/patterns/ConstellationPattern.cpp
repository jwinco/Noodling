#include "patterns/ConstellationPattern.h"

#include <cmath>
#include <cstdio>

#include "os/AppKit.h"
#include "patterns/PartyInfo.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr int kDust = 70;

float hash(uint32_t i, int salt) {
  uint32_t h = i * 2654435761u + static_cast<uint32_t>(salt) * 40503u;
  h ^= h >> 13;
  h *= 1274126177u;
  h ^= h >> 16;
  return static_cast<float>(h & 0xFFFF) / 65535.0f;
}

void star(M5Canvas& c, float x, float y, float r, float bright, float hue) {
  const int ix = static_cast<int>(x), iy = static_cast<int>(y);
  c.fillCircle(ix, iy, static_cast<int>(r * 2.6f), os::hsv(hue, 0.6f, 0.18f * bright));
  c.drawFastHLine(static_cast<int>(x - r * 3.2f), iy, static_cast<int>(r * 6.4f), os::hsv(hue, 0.3f, 0.6f * bright));
  c.drawFastVLine(ix, static_cast<int>(y - r * 3.2f), static_cast<int>(r * 6.4f), os::hsv(hue, 0.3f, 0.6f * bright));
  c.fillCircle(ix, iy, static_cast<int>(r), os::hsv(hue, 0.25f, 0.5f + 0.5f * bright));
}

}  // namespace

void ConstellationPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  for (float& n : near_) n = 0.0f;
}

void ConstellationPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  time_ += frame.dt;
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const fx::Crew& crew = *frame.party->crew;

  canvas.fillScreen(os::hsv(0.68f, 0.85f, 0.06f));
  // Star dust, turning slowly, twinkling on the beat.
  const float turn = time_ * 0.02f;
  for (int i = 0; i < kDust; ++i) {
    const float a = 2 * kPi * hash(i, 1) + turn, r = R * std::sqrt(hash(i, 2));
    const float tw = 0.25f + 0.5f * hash(i + beat_.count() * 7, 3) * pulse + 0.2f * hash(i, 4);
    canvas.drawPixel(static_cast<int>(cx + r * std::cos(a)), static_cast<int>(cy + r * std::sin(a)),
                     os::hsv(0.6f, 0.2f, tw));
  }

  // Friends' stars: each at its own angle, nearer the middle when closer.
  const int n = crew.count() < 16 ? crew.count() : 16;
  float xs[16], ys[16];
  for (int i = 0; i < n; ++i) {
    const fx::CrewMember& m = crew.member(i);
    uint32_t id = 0;
    for (int b = 0; b < 6; ++b) id = id * 31u + m.id[b];
    const float closeness = std::fmax(0.0f, std::fmin(1.0f, (m.rssi + 95.0f) / 50.0f));
    near_[i] += (closeness - near_[i]) * (1.0f - std::exp(-frame.dt / 1.0f));
    const float a = 2 * kPi * hash(id, 5) + turn;
    const float r = R * (0.78f - 0.5f * near_[i]);
    xs[i] = cx + r * std::cos(a);
    ys[i] = cy + r * std::sin(a);
  }
  // The constellation's lines: each star to the one before it round the
  // sky, and the nearest ones to you.
  for (int i = 0; i < n; ++i) {
    const uint16_t line = os::hsv(0.58f, 0.4f, 0.22f + 0.25f * pulse);
    if (n > 1) canvas.drawLine(static_cast<int>(xs[i]), static_cast<int>(ys[i]),
                               static_cast<int>(xs[(i + 1) % n]), static_cast<int>(ys[(i + 1) % n]), line);
    if (near_[i] > 0.6f) canvas.drawLine(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(xs[i]),
                                         static_cast<int>(ys[i]), line);
  }
  for (int i = 0; i < n; ++i) {
    const float tw = 0.5f + 0.5f * std::sin(time_ * 3.0f + i * 1.7f);
    const float bright = 0.4f + 0.4f * near_[i] + 0.2f * tw * pulse;
    star(canvas, xs[i], ys[i], R * (0.018f + 0.022f * near_[i]) * (1.0f + 0.4f * pulse), bright, 0.12f + 0.05f * i);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.15f, 0.6f + 0.4f * near_[i]), crew.member(i).name,
             xs[i], ys[i] + R * 0.09f);
  }
  star(canvas, cx, cy, R * 0.05f * (1.0f + 0.35f * pulse), 1.0f, 0.14f);

  char text[32];
  if (n == 0) {
    std::snprintf(text, sizeof(text), "No crew stars in range yet");
  } else {
    std::snprintf(text, sizeof(text), "%d star%s near you", n, n == 1 ? "" : "s");
  }
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.6f, 0.3f, 1.0f), "CONSTELLATION", cx, cy - R * 0.82f);
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.7f), text, cx, cy + R * 0.84f);
}
