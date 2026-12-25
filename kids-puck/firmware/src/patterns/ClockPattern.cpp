#include "patterns/ClockPattern.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "os/AppKit.h"
#include "os/Theme.h"
#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"
#include "fx/learn.h"
#include "fx/name.h"
#include "patterns/DustyProps.h"
#include "patterns/holiday/HolidayArt.h"
#include "fx/holiday.h"

namespace {
using shapes::kPi;
using shapes::kTwoPi;

const char* const kFortunes[] = {
    "You are awesome",        "Today will be fun",       "Dusty loves you",
    "Give someone a hug",     "You can do it!",          "Dance party time",
    "Be kind today",          "Snow is coming",          "You are a star",
    "Try something new",      "Drink some water",        "Sing a song",
    "Banana for scale",       "Make someone smile",      "Look for rainbows",
    "Bedtime is cozy",
};
constexpr int kFortuneCount = sizeof(kFortunes) / sizeof(kFortunes[0]);

// The time in words, in the bigger writing if it fits in `width`.
void timeInWordsLine(M5Canvas& c, const os::Theme& theme, int hour, int minute, float x, float y, float width) {
  char words[48];
  fx::timeInWords(hour, minute, words, sizeof(words));
  c.setTextDatum(textdatum_t::middle_center);
  c.setTextColor(os::tintOr(theme, theme.text));  // update 13: Settings, Colours
  c.setFont(&fonts::FreeSansBold12pt7b);
  if (c.textWidth(words) > width) c.setFont(&fonts::FreeSansBold9pt7b);
  // Update 35 (the owner read "Five O Clock"): the words go over the hands,
  // which hid the apostrophe on the hour, edged in black to stay clear.
  const int ix = static_cast<int>(x), iy = static_cast<int>(y);
  c.setTextColor(TFT_BLACK);
  for (int dy = -2; dy <= 2; dy += 2)
    for (int dx = -2; dx <= 2; dx += 2)
      if (dx != 0 || dy != 0) c.drawString(words, ix + dx, iy + dy);
  c.setTextColor(os::tintOr(theme, theme.text));
  c.drawString(words, ix, iy);
}
}  // namespace

void ClockPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  shake_.reset();
  shaking_ = 0.0f;
  fortuneFor_ = 0.0f;
}

void ClockPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const PartyInfo& info = *frame.party;
  const os::Theme theme = os::themeFor(info);
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  if (!theme.painted) canvas.fillScreen(theme.background);  // else App drew a picture background
  // Update 13: at bedtime, a night sky: deep blue (over a plain background)
  // and twinkling stars.
  const bool bedtime = info.bedtime && info.timeKnown;
  if (bedtime) {
    if (!theme.painted && !theme.light) canvas.fillScreen(fx::hsv565(0.67f, 0.8f, 0.13f));
    const float tnow = frame.timeMs * 0.001f;
    for (int i = 0; i < 30; ++i) {
      uint32_t h = static_cast<uint32_t>(i) * 2654435761u + 12345u;
      h ^= h >> 15;
      const float a = (h & 1023) / 1024.0f * kTwoPi, d = R * (0.1f + 0.85f * ((h >> 10) & 255) / 255.0f);
      const float tw = 0.3f + 0.7f * std::fabs(std::sin(tnow * (0.6f + ((h >> 20) & 7) * 0.15f) + i));
      fastdraw::circle(canvas, cx + std::cos(a) * d, cy + std::sin(a) * d, 1.0f + 1.5f * tw, fx::hsv565(0.13f, 0.25f, tw));
    }
  }

  // The Easter eggs, unless switched off in Settings.
  const bool eggs = info.easterEggs;

  // Shaken hard for a moment: a fortune.
  shake_.update(frame.dt, frame.gravity);
  shaking_ = shake_.shake() > 1.4f ? shaking_ + frame.dt : 0.0f;
  if (eggs && shaking_ > 0.6f && fortuneFor_ <= 0.0f) {
    seed_ = seed_ * 1664525u + 1013904223u + frame.timeMs;
    fortune_ = static_cast<int>((seed_ >> 16) % kFortuneCount);
    fortuneFor_ = 6.0f;
  }
  if (fortuneFor_ > 0.0f) fortuneFor_ -= frame.dt;
  const bool upsideDown = eggs && frame.gravity.y < -0.6f;

  // Kids Puck (update 4): a clock face to learn on. Big rainbow numbers 1
  // to 12, the minutes in small numbers round the edge, a short red hour
  // hand and a long blue minute hand, the time in words at the top and in
  // numbers below the middle.
  const fx::LocalTime& t = info.local;
  // Update 41 (the owner: the seconds dot ran on, then jumped back a bit):
  // the part of a second came from the puck's own millisecond count, which
  // doesn't turn over when the clock's second does. Now it counts from the
  // moment the clock's second last changed, and never passes the next one.
  static int lastSecond = -1;
  static uint32_t secondFromMs = 0;
  if (info.timeKnown && t.second != lastSecond) {
    lastSecond = t.second;
    secondFromMs = frame.timeMs;
  }
  const float part = std::fmin(0.999f, (frame.timeMs - secondFromMs) * 0.001f);
  const float seconds = info.timeKnown ? t.second + part : frame.timeMs * 0.001f;
  const float now = frame.timeMs * 0.001f;
  for (int i = 0; i < 60; ++i) {
    const float a = -kPi * 0.5f + kTwoPi * i / 60.0f;
    fastdraw::circle(canvas, cx + R * 0.965f * std::cos(a), cy + R * 0.965f * std::sin(a), i % 5 == 0 ? 3.0f : 1.5f,
                     i % 5 == 0 ? theme.text : theme.dim);
  }
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);
  char text[48];
  canvas.setFont(&fonts::FreeSans9pt7b);
  canvas.setTextColor(os::tintOr(theme, theme.dim, 0.75f));
  for (int m = 5; m < 60; m += 5) {
    const float a = -kPi * 0.5f + kTwoPi * m / 60.0f;
    std::snprintf(text, sizeof(text), "%d", m);
    canvas.drawString(text, static_cast<int>(cx + R * 0.885f * std::cos(a)), static_cast<int>(cy + R * 0.885f * std::sin(a)));
  }
  canvas.setFont(&fonts::FreeSansBold18pt7b);
  for (int h = 1; h <= 12; ++h) {
    const float a = -kPi * 0.5f + kTwoPi * h / 12.0f;
    canvas.setTextColor(fx::hsv565((h - 1) / 12.0f, 0.65f, 1.0f));
    std::snprintf(text, sizeof(text), "%d", h);
    canvas.drawString(text, static_cast<int>(cx + R * 0.72f * std::cos(a)), static_cast<int>(cy + R * 0.72f * std::sin(a)));
  }

  // Update 38 (the owner: "battery and name won't show if time isn't
  // set"): the name and battery show whether or not the time is known.
  auto drawWhoAndBattery = [&]() {
    // Update 27 (the owner): whose watch it is, left of the middle across
    // from the battery: the child's name in a colour of its own, or until
    // one is set the watch's code (as in its Bluetooth name, "Kids Puck
    // 3F7A"), so two watches are easy to tell apart. It was under the time.
    {
      const bool named = frame.name != nullptr && std::strcmp(frame.name, fx::kDefaultName) != 0;
      const char* who = named ? frame.name : info.puckCode;
      if (who[0] != '\0') {
        uint32_t h = 7;
        for (const char* p = who; *p != '\0'; ++p) h = h * 31 + static_cast<uint8_t>(*p);
        const float room = R * 0.5f;
        const lgfx::GFXfont* font = &fonts::FreeSansBold12pt7b;
        canvas.setFont(font);
        if (canvas.textWidth(who) > room) font = &fonts::FreeSansBold9pt7b;
        canvas.setFont(font);
        const float w = canvas.textWidth(who);
        os::text(canvas, font, named ? fx::hsv565((h % 360) / 360.0f, 0.6f, 1.0f) : theme.dim, who,
                 cx - R * 0.16f - std::fmin(w, room) * 0.5f - R * 0.04f, cy);
      }
    }

    // Update 11: a battery to read without words: green when full, orange
    // when half gone, red and blinking when nearly empty, with a lightning
    // bolt while charging. Update 23 (the owner: "the battery symbol is in
    // the face ... could be to the right or left of hands instead"): beside
    // the middle, between it and the 3, and smaller.
    if (info.battery >= 0) {
      const float bw = R * 0.22f, bh = R * 0.11f, bx = cx + R * 0.42f - bw * 0.5f, by = cy - bh * 0.5f;
      const int pct = info.battery;
      const float hue = pct > 50 ? 0.33f : (pct > 20 ? 0.08f : 0.0f);
      const bool blink = pct <= 20 && !info.charging && std::fmod(now, 1.0f) < 0.5f;
      const uint16_t edge = blink ? fx::hsv565(0.0f, 0.9f, 1.0f) : theme.text;
      canvas.fillRoundRect(static_cast<int>(bx - 3), static_cast<int>(by - 3), static_cast<int>(bw + 6),
                           static_cast<int>(bh + 6), 6, edge);
      canvas.fillRoundRect(static_cast<int>(bx), static_cast<int>(by), static_cast<int>(bw), static_cast<int>(bh), 4,
                           theme.background);
      canvas.fillRoundRect(static_cast<int>(bx + bw + 2), static_cast<int>(by + bh * 0.28f), static_cast<int>(R * 0.025f),
                           static_cast<int>(bh * 0.44f), 2, edge);  // the nub
      const float fill = (bw - 6.0f) * std::fmax(0.08f, std::fmin(1.0f, pct / 100.0f));
      canvas.fillRoundRect(static_cast<int>(bx + 3), static_cast<int>(by + 3), static_cast<int>(fill),
                           static_cast<int>(bh - 6), 3, fx::hsv565(hue, 0.85f, 1.0f));
      if (info.charging) {  // a lightning bolt over it
        const float mx = bx + bw * 0.5f, my = by + bh * 0.5f, k = bh * 0.62f;
        const uint16_t bolt = fx::hsv565(0.14f, 0.6f, 1.0f);
        canvas.fillTriangle(static_cast<int>(mx + k * 0.25f), static_cast<int>(my - k), static_cast<int>(mx - k * 0.45f),
                            static_cast<int>(my + k * 0.12f), static_cast<int>(mx + k * 0.05f), static_cast<int>(my + k * 0.12f),
                            bolt);
        canvas.fillTriangle(static_cast<int>(mx - k * 0.25f), static_cast<int>(my + k), static_cast<int>(mx + k * 0.45f),
                            static_cast<int>(my - k * 0.12f), static_cast<int>(mx - k * 0.05f), static_cast<int>(my - k * 0.12f),
                            bolt);
      }
    }
  };

  bool wordsOnTop = false;  // update 35: the time in words goes over the hands
  if (!info.timeKnown) {
    drawWhoAndBattery();
    os::text(canvas, &fonts::FreeSansBold12pt7b, theme.text, "Ask a grown-up", cx, cy + R * 0.24f);
    os::text(canvas, &fonts::FreeSansBold12pt7b, theme.text, "to set the time", cx, cy + R * 0.38f);
  } else {
    if (bedtime) {
      // Update 13: bedtime. A sleepy moon with z's floating up, and the words.
      const float tnow = frame.timeMs * 0.001f, mx = cx - R * 0.33f, my = cy - R * 0.2f;
      dustyprops::sleepyMoon(canvas, mx, my, R * 0.1f, tnow);
      for (int i = 0; i < 3; ++i) {
        const float k = std::fmod(tnow * 0.3f + i / 3.0f, 1.0f);
        os::text(canvas, k < 0.5f ? &fonts::FreeSans9pt7b : &fonts::FreeSans12pt7b, fx::hsv565(0.7f, 0.3f, 0.95f * (1.0f - k)),
                 "z", mx + R * (0.08f + 0.12f * k), my - R * (0.06f + 0.16f * k));
      }
      os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(0.13f, 0.4f, 1.0f), "Sleepy time", cx + R * 0.1f, my);
    } else {
      // The time in words, at the top: drawn after the hands (below).
      wordsOnTop = true;
    }

    // The time in numbers, with a sun by day and a moon at night.
    const int hour12 = t.hour % 12 == 0 ? 12 : t.hour % 12;
    const int hour = info.clock24 ? t.hour : hour12;
    std::snprintf(text, sizeof(text), info.clock24 ? "%02d:%02d" : "%d:%02d", hour, t.minute);
    canvas.setFont(&fonts::FreeSansBold24pt7b);
    canvas.setTextColor(os::tintOr(theme, theme.text));
    const float ty = cy + R * 0.33f;
    canvas.drawString(text, static_cast<int>(cx), static_cast<int>(ty));
    const float tw = canvas.textWidth(text) * 0.5f;
    if (!info.clock24) {
      canvas.setFont(&fonts::FreeSansBold9pt7b);
      canvas.setTextColor(theme.dim);
      canvas.drawString(t.hour < 12 ? "am" : "pm", static_cast<int>(cx + tw + R * 0.09f), static_cast<int>(ty + R * 0.03f));
    }
    const bool day = t.hour >= 7 && t.hour < 19;
    const float ix = cx - tw - R * 0.12f, ir = R * 0.06f;
    if (info.holiday >= 0) {
      // Update 23: on a holiday, its picture in the sun's place.
      holidayart::icon(canvas, info.holiday, ix, ty, ir * 1.35f, now);
    } else if (day) {
      for (int k = 0; k < 8; ++k) {
        const float a = k * kPi / 4.0f + now * 0.3f;
        fastdraw::wideLine(canvas, ix + std::cos(a) * ir * 1.3f, ty + std::sin(a) * ir * 1.3f,
                           ix + std::cos(a) * ir * 1.8f, ty + std::sin(a) * ir * 1.8f, 2.5f, fx::hsv565(0.1f, 0.9f, 1.0f));
      }
      fastdraw::circle(canvas, ix, ty, ir, fx::hsv565(0.12f, 0.85f, 1.0f));
    } else {
      fastdraw::circle(canvas, ix, ty, ir * 1.2f, fx::hsv565(0.13f, 0.3f, 1.0f));
      fastdraw::circle(canvas, ix + ir * 0.6f, ty - ir * 0.4f, ir * 1.0f, theme.background);
    }

    // Under it, a birthday, an Easter egg or a fortune.
    const float y1 = cy + R * 0.52f;
    if (upsideDown) {
      os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(0.12f, 0.9f, 1.0f), "Upside down!", cx, y1);
    } else if (fortuneFor_ > 0.0f) {
      const float w = R * 1.1f, h = R * 0.2f;
      canvas.fillRoundRect(static_cast<int>(cx - w / 2), static_cast<int>(y1 - h / 2), static_cast<int>(w),
                           static_cast<int>(h), static_cast<int>(h / 2), fx::hsv565(0.78f, 0.7f, 0.45f));
      os::text(canvas, &fonts::FreeSansBold9pt7b, TFT_WHITE, kFortunes[fortune_], cx, y1);
    } else if (eggs && hour12 == 11 && t.minute == 11) {
      os::text(canvas, &fonts::FreeSansBold9pt7b, fx::hsv565(0.13f, 0.5f, 1.0f), "11:11 make a wish", cx, y1);
    } else if (info.birthday[0] != '\0') {
      std::snprintf(text, sizeof(text), "Happy birthday %s!", info.birthday);
      os::text(canvas, &fonts::FreeSansBold9pt7b, fx::hsv565(std::fmod(now * 0.2f, 1.0f), 0.7f, 1.0f), text, cx, y1);
    } else if (info.holiday >= 0 && std::fmod(now, 10.0f) < 5.0f) {
      // Update 23: the holiday's greeting, taking turns with the name.
      const fx::HolidayInfo& h = fx::holidayInfo(static_cast<fx::Holiday>(info.holiday));
      os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(h.hue, 0.6f, 1.0f), h.greeting, cx, y1);
    } else if (info.birthdaySoon[0] != '\0' && std::fmod(now, 10.0f) < 5.0f) {
      // Update 23: a birthday coming up this week, taking turns with the name.
      std::snprintf(text, sizeof(text), info.soonSleeps == 1 ? "%s's birthday tomorrow!" : "%s's birthday: %d sleeps",
                    info.birthdaySoon, info.soonSleeps);
      canvas.setFont(&fonts::FreeSansBold9pt7b);
      const float w = canvas.textWidth(text);
      holidayart::cake(canvas, cx - w * 0.5f - R * 0.08f, y1 + R * 0.01f, R * 0.055f, now);
      os::text(canvas, &fonts::FreeSansBold9pt7b, fx::hsv565(0.92f, 0.45f, 1.0f), text, cx, y1);
    } else if (frame.timeMs < 6000) {  // a hint for the first few seconds
      os::text(canvas, &fonts::FreeSans9pt7b, theme.dim, "tap for games", cx, y1);
    }
    // (Update 27: nothing else there; the battery is beside the middle.)

    drawWhoAndBattery();

    // The hands, over everything, edged in black so they stand out.
    const float ma = -kPi * 0.5f + kTwoPi * (t.minute + seconds / 60.0f) / 60.0f;
    const float ha = -kPi * 0.5f + kTwoPi * ((t.hour % 12) + t.minute / 60.0f) / 12.0f;
    auto hand = [&](float a, float len, float width, uint16_t colour) {
      const float x1 = cx + std::cos(a) * len, y1h = cy + std::sin(a) * len;
      fastdraw::wideLine(canvas, cx, cy, x1, y1h, width + 5.0f, TFT_BLACK);
      fastdraw::wideLine(canvas, cx, cy, x1, y1h, width, colour);
    };
    hand(ha, R * 0.42f, 14.0f, fx::hsv565(0.0f, 0.8f, 1.0f));
    hand(ma, R * 0.64f, 9.0f, fx::hsv565(0.58f, 0.8f, 1.0f));
    fastdraw::circle(canvas, cx, cy, 10.0f, theme.text);
    if (wordsOnTop) timeInWordsLine(canvas, theme, t.hour, t.minute, cx, cy - R * 0.2f, R * 1.1f);
    // The seconds: a little dot running round the edge.
    const float sa = -kPi * 0.5f + kTwoPi * seconds / 60.0f;
    fastdraw::circle(canvas, cx + R * 0.965f * std::cos(sa), cy + R * 0.965f * std::sin(sa), 6.0f,
                     fx::hsv565(0.33f, 0.8f, 1.0f));
  }

  // Upside down, the whole face turns over, so it reads the right way up.
  if (upsideDown) {
    auto* p = static_cast<uint16_t*>(canvas.getBuffer());
    if (p != nullptr) std::reverse(p, p + canvas.width() * canvas.height());
  }
}
