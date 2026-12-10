#include "patterns/FunMeterPattern.h"

#include <cmath>
#include <cstdio>

#include "patterns/PartyInfo.h"
#include "patterns/easing.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

// The dial runs from 1 at lower left, over the top, to 10 at lower right
// (225 degrees round, 270 degrees across), with 11 just past it.
constexpr float kStart = 0.75f * kPi;
constexpr float kSweep = 1.5f * kPi;

float angleOf(float level) { return kStart + kSweep * (level - 1.0f) / 9.0f; }

// Blue at 1 through purple and pink to red at 10; 11 cycles all of them.
float hueOf(float level) { return 0.62f + 0.38f * (level - 1.0f) / 9.0f; }

constexpr float kHardDance = 0.6f;   // DanceMeter intensity that counts
constexpr float kHardFor = 3.0f;     // seconds of it to reach 11

const char* wordFor(int level) {
  static const char* kWords[] = {"",       "Meh",    "Chillin'", "Warming up", "Good",      "Fun",
                                 "Vibing", "Lit",    "Wild",     "Unhinged",   "MAX FUN",   "ELEVEN"};
  return kWords[level < 0 ? 0 : (level > 11 ? 11 : level)];
}

}  // namespace

void FunMeterPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  hard_ = 0.0f;
  eleven_ = 0.0f;
  dragging_ = false;
  for (Spark& s : sparks_) s.life = 0.0f;
}

void FunMeterPattern::burst(float cx, float cy, float R) {
  for (Spark& s : sparks_) {
    seed_ = seed_ * 1664525u + 1013904223u;
    const float a = kTwoPi * static_cast<float>(seed_ >> 8) / 16777216.0f;
    seed_ = seed_ * 1664525u + 1013904223u;
    const float speed = R * (0.6f + 1.4f * static_cast<float>(seed_ >> 8) / 16777216.0f);
    s = {cx, cy, speed * std::cos(a), speed * std::sin(a), 1.0f, static_cast<float>(seed_ % 100) / 100.0f};
  }
}

void FunMeterPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float t = frame.timeMs * 0.001f;
  PartyInfo* party = frame.party;
  if (party != nullptr && party->funLevel > 0 && party->funLevel != level_ && eleven_ <= 0.0f) {
    level_ = party->funLevel > 10 ? 10 : party->funLevel;
  }
  const int before = level_;

  // Turning: a finger on the ring sets the level where it is.
  const TouchInfo& touch = frame.touch;
  const float dx = touch.x - cx, dy = touch.y - cy;
  const float dist = std::sqrt(dx * dx + dy * dy);
  if (touch.down && dist > R * 0.55f) {
    float a = std::atan2(dy, dx);
    if (a < kStart - 0.25f * kPi) a += kTwoPi;
    const float level = 1.0f + 9.0f * (a - kStart) / kSweep;
    if (level >= 0.5f && level <= 10.6f) {
      dragging_ = true;
      level_ = static_cast<int>(std::lround(level < 1.0f ? 1.0f : (level > 10.0f ? 10.0f : level)));
    }
  } else if (!touch.down) {
    if (!dragging_ && touches_.tap()) {
      level_ += touches_.x() < cx ? -1 : 1;
      if (level_ < 1) level_ = 1;
      if (level_ > 10) level_ = 10;
    }
    dragging_ = false;
  }
  if (level_ != before) eleven_ = 0.0f;

  // Dancing hard at 10 takes it to 11.
  const float dancing = party != nullptr && party->dance != nullptr ? party->dance->intensity() : 0.0f;
  if (level_ == 10 && eleven_ <= 0.0f) {
    hard_ = dancing > kHardDance ? hard_ + frame.dt : (hard_ > 0.0f ? hard_ - frame.dt : 0.0f);
    if (hard_ >= kHardFor) {
      eleven_ = 0.001f;
      hard_ = 0.0f;
      burst(cx, cy, R);
    }
  } else if (level_ != 10) {
    hard_ = 0.0f;
  }
  if (eleven_ > 0.0f) {
    eleven_ += frame.dt;
    if (beat_.beat() && eleven_ > 1.0f) {
      const float a = angleOf(11.0f);
      burst(cx + R * 0.8f * std::cos(a), cy + R * 0.8f * std::sin(a), R * 0.5f);
    }
  }
  const int level = eleven_ > 0.0f ? 11 : level_;
  if (party != nullptr && party->funLevel != level) {
    party->funLevel = level;
    party->funChanged = true;
  }
  easing::toward(shown_, static_cast<float>(level), frame.dt, 0.15f);

  // The background warms with the level and throbs on the beat.
  const float hue = level == 11 ? std::fmod(t * 0.3f, 1.0f) : hueOf(shown_ > 10.0f ? 10.0f : shown_);
  const float heat = (shown_ - 1.0f) / 10.0f;
  canvas.fillScreen(os::hsv(hue, 0.9f, 0.10f * heat + 0.10f * heat * pulse));
  // When it cracks to 11 the screen flashes white and shakes.
  float shakeX = 0.0f, shakeY = 0.0f;
  if (level == 11 && eleven_ < 1.2f) {
    const float k = 1.0f - eleven_ / 1.2f;
    shakeX = R * 0.05f * k * std::sin(t * 70.0f);
    shakeY = R * 0.05f * k * std::cos(t * 53.0f);
    if (eleven_ < 0.15f) canvas.fillScreen(TFT_WHITE);
  }
  const float ox = cx + shakeX, oy = cy + shakeY;

  // The scale: ten segments, lit up to the level, each its own colour.
  for (int i = 1; i <= 10; ++i) {
    const float a0 = angleOf(static_cast<float>(i) - 0.45f), a1 = angleOf(static_cast<float>(i) + 0.45f);
    const bool lit = i <= shown_ + 0.5f;
    const float v = lit ? 0.65f + 0.35f * pulse * (i == level_ ? 1.0f : 0.5f) : 0.16f;
    const float ringIn = R * (0.70f - (lit ? 0.04f * pulse : 0.0f));
    canvas.fillArc(static_cast<int>(ox), static_cast<int>(oy), static_cast<int>(R * 0.92f), static_cast<int>(ringIn),
                   a0 * 180.0f / kPi, a1 * 180.0f / kPi, os::hsv(level == 11 ? hue + i * 0.08f : hueOf(i), 0.9f, v));
  }
  // The 11 segment, a jagged crack past the end, lit only at 11.
  {
    const float a0 = angleOf(10.6f), a1 = angleOf(11.4f);
    canvas.fillArc(static_cast<int>(ox), static_cast<int>(oy), static_cast<int>(R * 0.92f),
                   static_cast<int>(R * 0.70f), a0 * 180.0f / kPi, a1 * 180.0f / kPi,
                   level == 11 ? os::hsv(t * 2.0f, 1.0f, 1.0f) : os::hsv(0.0f, 0.0f, 0.10f));
    char n[4];
    std::snprintf(n, sizeof(n), "11");
    const float a = angleOf(11.0f);
    os::text(canvas, &fonts::FreeSansBold9pt7b, level == 11 ? TFT_BLACK : os::hsv(0.0f, 0.0f, 0.3f), n,
             ox + R * 0.81f * std::cos(a), oy + R * 0.81f * std::sin(a));
  }
  // The charge toward 11, a thin arc filling while dancing hard at 10.
  if (level_ == 10 && eleven_ <= 0.0f && hard_ > 0.0f) {
    canvas.fillArc(static_cast<int>(ox), static_cast<int>(oy), static_cast<int>(R * 0.98f),
                   static_cast<int>(R * 0.94f), angleOf(1.0f) * 180.0f / kPi,
                   (angleOf(1.0f) + kSweep * hard_ / kHardFor) * 180.0f / kPi, TFT_WHITE);
  }
  // The needle.
  const float na = angleOf(shown_ > 11.0f ? 11.0f : shown_);
  if (level != 11) {  // at 11 it has broken off the scale
    fastdraw::wideLine(canvas, ox, oy, ox + R * 0.64f * std::cos(na), oy + R * 0.64f * std::sin(na), R * 0.03f, TFT_WHITE);
    fastdraw::circle(canvas, ox, oy, R * 0.07f, TFT_WHITE);
  }

  // The number and a word for it.
  char num[4];
  std::snprintf(num, sizeof(num), "%d", level);
  const float grow = level == 11 ? 1.6f + 0.25f * pulse : 1.0f + 0.12f * pulse;
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(grow);
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextColor(level == 11 ? os::hsv(t * 1.5f, 0.9f, 1.0f) : TFT_WHITE);
  canvas.drawString(num, static_cast<int>(ox), static_cast<int>(oy + R * 0.27f));
  canvas.setTextSize(1);
  if (level == 11) {
    os::text(canvas, &fonts::FreeSansBold9pt7b, os::hsv(hue + 0.5f, 0.4f, 1.0f), "THIS ONE GOES TO 11", ox,
             oy + R * 0.52f);
  } else {
    os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(hue, 0.4f, 1.0f), wordFor(level), ox, oy + R * 0.50f);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.6f), level == 10 ? "dance hard for 11" : "tap or turn",
             cx, cy + R * 0.66f);
  }

  // Sparks fly out when it cracks to 11, and again on the beat while it is.
  for (Spark& s : sparks_) {
    if (s.life <= 0.0f) continue;
    s.x += s.vx * frame.dt;
    s.y += s.vy * frame.dt;
    s.vy += R * 0.8f * frame.dt;
    s.life -= frame.dt * 0.8f;
    fastdraw::circle(canvas, s.x, s.y, R * 0.02f * (0.5f + s.life), os::hsv(s.hue, 0.8f, s.life));
  }
}
