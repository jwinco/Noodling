#include "patterns/PotatoPattern.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "patterns/PartyInfo.h"
#include "patterns/fastdraw.h"

namespace {
constexpr float kPi = 3.14159265f;
}

void PotatoPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  shake_.reset();
  touches_.reset();
  held_ = 0.0f;
  throwWait_ = 0.0f;
}

void PotatoPattern::drawPotato(M5Canvas& canvas, float x, float y, float size, float heat) {
  if (coal_) {
    // A lumpy black coal, glowing red in its cracks as it heats up.
    for (int i = 0; i < 7; ++i) {
      const float a = i * 0.9f + 0.3f;
      canvas.fillCircle(static_cast<int>(x + size * 0.45f * std::cos(a)), static_cast<int>(y + size * 0.32f * std::sin(a)),
                        static_cast<int>(size * (0.42f + 0.08f * std::sin(i * 2.7f))), os::hsv(0.0f, 0.0f, 0.10f));
    }
    canvas.fillEllipse(static_cast<int>(x), static_cast<int>(y), static_cast<int>(size * 0.8f),
                       static_cast<int>(size * 0.6f), os::hsv(0.0f, 0.0f, 0.13f));
    for (int i = 0; i < 5; ++i) {
      const float a = i * 1.3f;
      fastdraw::wideLine(canvas, x + size * 0.1f * std::cos(a), y + size * 0.1f * std::sin(a), x + size * 0.6f * std::cos(a + 0.4f),
                          y + size * 0.45f * std::sin(a + 0.4f), 2.0f + 3.0f * heat, os::hsv(0.02f, 1.0f, 0.4f + 0.6f * heat));
    }
    canvas.fillCircle(static_cast<int>(x - size * 0.3f), static_cast<int>(y - size * 0.3f), static_cast<int>(size * 0.08f) + 1,
                      os::hsv(0.0f, 0.0f, 0.45f));
    return;
  }
  canvas.fillEllipse(static_cast<int>(x), static_cast<int>(y), static_cast<int>(size),
                     static_cast<int>(size * 0.72f), os::hsv(0.07f - 0.05f * heat, 0.75f, 0.55f + 0.4f * heat));
  canvas.fillEllipse(static_cast<int>(x - size * 0.25f), static_cast<int>(y - size * 0.25f),
                     static_cast<int>(size * 0.35f), static_cast<int>(size * 0.2f),
                     os::hsv(0.09f, 0.5f, 0.75f + 0.25f * heat));
  for (int i = 0; i < 6; ++i) {  // the eyes of the potato
    const float a = i * 1.1f + 0.4f;
    canvas.fillCircle(static_cast<int>(x + size * 0.6f * std::cos(a)), static_cast<int>(y + size * 0.4f * std::sin(a)),
                      static_cast<int>(size * 0.05f) + 1, os::hsv(0.06f, 0.8f, 0.3f));
  }
}

void PotatoPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float shake = shake_.update(frame.dt, frame.gravity);
  time_ += frame.dt;
  if (throwWait_ > 0.0f) throwWait_ -= frame.dt;
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const fx::Crew& crew = *party.crew;
  const fx::Potato& potato = crew.potato();
  const bool holding = crew.holding();
  if (potato.pass != pass_) {
    pass_ = potato.pass;
    held_ = 0.0f;
  }
  held_ = holding ? held_ + frame.dt : 0.0f;
  char line[48];

  if (potato.playing()) {
    if (holding) {
      if ((touches_.tap() || shake > 1.4f) && throwWait_ <= 0.0f) {
        party.throwPotato = true;
        throwWait_ = 0.8f;
      }
      const float heat = std::fmin(1.0f, held_ / 6.0f);
      canvas.fillScreen(os::hsv(0.02f, 0.9f, 0.18f * pulse + 0.1f * heat));
      // Smoke, thicker the longer it is held.
      for (int i = 0; i < 3 + static_cast<int>(heat * 6); ++i) {
        const float t = time_ * 0.8f + i * 0.37f, f = t - std::floor(t);
        canvas.fillCircle(static_cast<int>(cx + R * 0.25f * std::sin(i * 2.3f + t)),
                          static_cast<int>(cy - R * (0.1f + 0.35f * f)), static_cast<int>(R * (0.04f + 0.06f * f)),
                          os::hsv(0.0f, 0.0f, 0.45f * (1.0f - f)));
      }
      const float jitter = R * 0.02f * (1.0f + 2.0f * heat);
      drawPotato(canvas, cx + jitter * std::sin(time_ * 47.0f), cy + R * 0.12f + jitter * std::cos(time_ * 39.0f),
                 R * (0.36f + 0.06f * pulse), heat);
      os::text(canvas, &fonts::FreeSansBold18pt7b, TFT_WHITE, coal_ ? "COAL!" : "HOT!", cx, cy - R * 0.7f);
      os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.13f, 0.8f, 1.0f), "TAP OR SHAKE", cx, cy + R * 0.6f);
      os::text(canvas, &fonts::FreeSans9pt7b, TFT_WHITE, "to throw it!", cx, cy + R * 0.76f);
    } else {
      canvas.fillScreen(os::hsv(0.08f, 0.6f, 0.05f * pulse));
      const char* who = crew.potatoHolder();
      drawPotato(canvas, cx + R * 0.3f * std::sin(time_ * 1.7f), cy + R * 0.05f, R * (0.16f + 0.03f * pulse), 0.3f);
      os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.08f, 0.6f, 1.0f), coal_ ? "LUMP OF COAL" : "HOT POTATO", cx, cy - R * 0.7f);
      std::snprintf(line, sizeof(line), "%s has it", who[0] != '\0' ? who : "Someone");
      os::text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, line, cx, cy + R * 0.45f);
      os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.7f), "Be ready to throw it on", cx, cy + R * 0.62f);
    }
    return;
  }

  // Not playing: the last game's end, and START.
  canvas.fillScreen(os::hsv(0.08f, 0.6f, 0.04f * pulse));
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.08f, 0.6f, 1.0f), coal_ ? "LUMP OF COAL" : "HOT POTATO", cx, cy - R * 0.72f);
  if (potato.game != 0) {
    const char* who = crew.potatoHolder();
    const bool me = std::strcmp(who, "You") == 0;
    if (coal_) {
      std::snprintf(line, sizeof(line), me ? "NAUGHTY! You got coal" : "NAUGHTY! %s got coal", who[0] != '\0' ? who : "Someone");
      os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.75f), "Buy a round or take a dare", cx, cy + R * 0.05f);
    } else {
      std::snprintf(line, sizeof(line), me ? "BOOM! You got it" : "BOOM! %s got it", who[0] != '\0' ? who : "Someone");
    }
    for (int i = 0; i < 10; ++i) {
      const float a = i * 2 * kPi / 10 + time_ * 0.2f;
      fastdraw::wideLine(canvas, cx + R * 0.12f * std::cos(a), cy - R * 0.38f + R * 0.12f * std::sin(a),
                          cx + R * (0.2f + 0.04f * pulse) * std::cos(a),
                          cy - R * 0.38f + R * (0.2f + 0.04f * pulse) * std::sin(a), 4.0f, os::hsv(0.08f, 0.9f, 1.0f));
    }
    os::text(canvas, &fonts::FreeSansBold9pt7b, TFT_WHITE, line, cx, cy - R * 0.1f);
  } else {
    os::text(canvas, &fonts::FreeSans9pt7b, TFT_WHITE, coal_ ? "Pass Krampus's coal on" : "Throw it before it goes off", cx, cy - R * 0.3f);
    os::text(canvas, &fonts::FreeSans9pt7b, TFT_WHITE, "Nobody knows when!", cx, cy - R * 0.15f);
  }
  const bool canStart = crew.count() > 0;
  const float bw = R * 0.9f, bh = R * 0.28f, by = cy + R * 0.28f;
  os::pill(canvas, cx, by, bw, bh, canStart ? os::hsv(0.05f, 0.85f, 0.55f + 0.4f * pulse) : os::hsv(0, 0, 0.25f),
           TFT_WHITE, "START", &fonts::FreeSansBold18pt7b);
  if (!canStart) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.7f), "Needs a friend in range", cx, cy + R * 0.6f);
  }
  if (canStart && touches_.tap() && std::fabs(touches_.x() - cx) <= bw / 2 &&
      std::fabs(touches_.y() - by) <= bh / 2) {
    party.startPotato = true;
  }
}
