#include "patterns/ClockPattern.h"
#include "fx/sky.h"
#include "fx/newyear.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "os/AppKit.h"
#include "os/Theme.h"
#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {
using shapes::kPi;
using shapes::kTwoPi;

const char* const kFortunes[] = {
    "The drop is coming",      "Hydrate or diedrate",    "Your crew is near",
    "Tonight: legendary",      "Trust the bassline",     "Dance like nobody's filming",
    "Leave no trace",          "A hug is in your future","Water. Now.",
#ifdef TOTEM_TAP  // the TAP build has nothing of Boise (update 48)
    "Pop the cork",
#else
    "Gate B14 awaits",
#endif
    "Follow the lasers",      "Sunrise set incoming",
    "You are the vibe",        "Radical self-reliance",  "One more song",
    "Banana for scale",
};
constexpr int kFortuneCount = sizeof(kFortunes) / sizeof(kFortunes[0]);

// The moon as it looks: lit on the right while waxing, on the left waning.
void drawMoon(M5Canvas& c, float x, float y, float r, float phase, uint16_t lit, uint16_t dark) {
  fastdraw::circle(c, x, y, r, dark);
  // Each row: the lit part runs from one limb to the terminator, whose
  // distance across is cos(2 pi phase) of the radius.
  const float k = std::cos(kTwoPi * phase);
  for (int dy = static_cast<int>(-r); dy <= static_cast<int>(r); ++dy) {
    const float half = std::sqrt(std::max(0.0f, r * r - dy * dy));
    float x0, x1;
    if (phase < 0.5f) {  // waxing: lit on the right
      x0 = x + k * half;
      x1 = x + half;
    } else {
      x0 = x - half;
      x1 = x - k * half;
    }
    if (x1 > x0) c.drawFastHLine(static_cast<int>(x0), static_cast<int>(y + dy), static_cast<int>(x1 - x0 + 1), lit);
  }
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
  if (!theme.painted) canvas.fillScreen(theme.background);  // else App drew a living art background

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

  // Sixty ticks round the edge, and a dot sweeping smoothly for the seconds.
  const fx::LocalTime& t = info.local;
  const float seconds = info.timeKnown ? t.second + (frame.timeMs % 1000) * 0.001f : frame.timeMs * 0.001f;
  // The colour drifts through the day; in Molly's edition it stays near hers.
  const float hue = theme.tint >= 0.0f ? theme.tint + 0.04f * std::sin(kTwoPi * (t.hour * 60 + t.minute) / 1440.0f)
                                       : 0.83f - 0.35f * (t.hour * 60 + t.minute) / 1440.0f;
  for (int i = 0; i < 60; ++i) {
    const float a = -kPi * 0.5f + kTwoPi * i / 60.0f;
    const float r0 = R * (i % 5 == 0 ? 0.86f : 0.90f);
    fastdraw::wideLine(canvas, cx + r0 * std::cos(a), cy + r0 * std::sin(a), cx + R * 0.94f * std::cos(a),
                        cy + R * 0.94f * std::sin(a), i % 5 == 0 ? 3.0f : 1.5f, i % 5 == 0 ? theme.text : theme.dim);
  }
  const float sa = -kPi * 0.5f + kTwoPi * seconds / 60.0f;
  for (int k = 0; k < 10; ++k) {  // a short comet tail
    const float a = sa - k * 0.025f;
    fastdraw::circle(canvas, cx + R * 0.90f * std::cos(a), cy + R * 0.90f * std::sin(a), 6.0f - 0.5f * k,
                            fx::hsv565(hue, 0.7f, theme.accentValue * (1.0f - k * 0.09f)));
  }

  os::drawStatus(canvas, theme, info, static_cast<int>(cy - R * 0.62f));
  // Whose watch it is, under the battery (update 56): its Bluetooth name.
  if (info.nameOnClock && info.puckName[0] != '\0') {
    os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(hue, 0.4f, theme.accentValue), info.puckName, cx,
             cy - R * 0.46f);
  }

  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);
  char text[40];
  if (!info.timeKnown) {
    canvas.setFont(&fonts::FreeSansBold24pt7b);
    canvas.setTextSize(2.0f);
    canvas.setTextColor(theme.text);
    canvas.drawString("--:--", static_cast<int>(cx), static_cast<int>(cy - R * 0.08f));
    canvas.setTextSize(1);
    canvas.setFont(&fonts::FreeSans12pt7b);
    canvas.setTextColor(theme.dim);
    canvas.drawString("Connect the phone page", static_cast<int>(cx), static_cast<int>(cy + R * 0.25f));
    canvas.drawString("to set the time", static_cast<int>(cx), static_cast<int>(cy + R * 0.36f));
    return;
  }

  // The time, big.
  const int hour = info.clock24 ? t.hour : (t.hour % 12 == 0 ? 12 : t.hour % 12);
  std::snprintf(text, sizeof(text), info.clock24 ? "%02d:%02d" : "%d:%02d", hour, t.minute);
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(2.2f);
  canvas.setTextColor(theme.text);
  canvas.drawString(text, static_cast<int>(cx), static_cast<int>(cy - R * 0.12f));
  canvas.setTextSize(1);
  if (!info.clock24) {
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    canvas.setTextColor(fx::hsv565(hue, 0.7f, theme.accentValue));
    canvas.drawString(t.hour < 12 ? "AM" : "PM", static_cast<int>(cx), static_cast<int>(cy + R * 0.16f));
  }

  // The date.
  std::snprintf(text, sizeof(text), "%s, %s %d", fx::weekdayName(t.weekday), fx::monthName(t.month), t.day);
  canvas.setFont(&fonts::FreeSans12pt7b);
  canvas.setTextColor(theme.dim);
  canvas.drawString(text, static_cast<int>(cx), static_cast<int>(cy + R * 0.34f));

  // Under the date: an Easter egg, a birthday or burn night if there is one,
  // otherwise the camp, the sun and the moon.
  const float y1 = cy + R * 0.50f, y2 = cy + R * 0.64f;
  const float now = frame.timeMs * 0.001f;
  const int hour12 = t.hour % 12 == 0 ? 12 : t.hour % 12;
  if (upsideDown) {
    os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(0.12f, 0.9f, 1.0f), "G'day mate!", cx, y1);
    os::text(canvas, &fonts::FreeSans9pt7b, theme.dim, "(greetings from down under)", cx, y2);
  } else if (fortuneFor_ > 0.0f) {
    const float w = R * 1.5f, h = R * 0.36f;
    canvas.fillRoundRect(static_cast<int>(cx - w / 2), static_cast<int>(y1 + R * 0.06f - h / 2), static_cast<int>(w),
                         static_cast<int>(h), static_cast<int>(h / 2), fx::hsv565(0.78f, 0.7f, 0.45f));
    os::text(canvas, &fonts::FreeSans9pt7b, fx::hsv565(0.14f, 0.5f, 1.0f), "Your fortune:", cx, y1 - R * 0.03f);
    os::text(canvas, &fonts::FreeSansBold9pt7b, TFT_WHITE, kFortunes[fortune_], cx, y1 + R * 0.13f);
  } else if (eggs && t.hour == 14 && t.minute == 14) {
    // The gate sign, its bulbs chasing.
    const float w = R * 0.9f, h = R * 0.26f;
    canvas.fillRoundRect(static_cast<int>(cx - w / 2), static_cast<int>(y1 + R * 0.05f - h / 2), static_cast<int>(w),
                         static_cast<int>(h), 8, fx::hsv565(0.10f, 1.0f, 0.95f));
    for (int i = 0; i < 12; ++i) {
      const bool on = (i + static_cast<int>(now * 8.0f)) % 3 == 0;
      fastdraw::circle(canvas, cx - w / 2 + w * (i + 0.5f) / 12.0f, y1 + R * 0.05f - h / 2 - 6, 3.5f,
                              on ? TFT_WHITE : fx::hsv565(0.12f, 0.6f, 0.4f));
    }
#ifdef TOTEM_TAP
    os::text(canvas, &fonts::FreeSansBold12pt7b, TFT_BLACK, "TAP", cx, y1 + R * 0.05f);
    os::text(canvas, &fonts::FreeSans9pt7b, theme.dim, "pop o'clock", cx, y2 + R * 0.08f);
#else
    os::text(canvas, &fonts::FreeSansBold12pt7b, TFT_BLACK, "GATE B14", cx, y1 + R * 0.05f);
    os::text(canvas, &fonts::FreeSans9pt7b, theme.dim, "now boarding: the party", cx, y2 + R * 0.08f);
#endif
  } else if (eggs && hour12 == 11 && t.minute == 11) {
    for (int i = 0; i < 24; ++i) {
      seed_ = seed_ * 1664525u + 1013904223u;
      const float a = kTwoPi * static_cast<float>(seed_ >> 8) / 16777216.0f;
      const float r = R * (0.3f + 0.5f * static_cast<float>(seed_ % 1000) / 1000.0f);
      const float tw = 0.5f + 0.5f * std::sin(now * 5.0f + i * 1.7f);
      fastdraw::circle(canvas, cx + r * std::cos(a), cy + r * std::sin(a), 1.5f + 2.5f * tw,
                              fx::hsv565(0.12f + 0.05f * (i % 3), 0.3f, tw));
    }
    seed_ = 12345;  // the same sparkles each frame, twinkling in place
    os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(0.13f, 0.5f, 1.0f), "11:11 make a wish", cx, y1);
  } else if (info.birthday[0] != '\0') {
    char line[48];
    std::snprintf(line, sizeof(line), "Happy birthday %s!", info.birthday);
    os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(std::fmod(now * 0.2f, 1.0f), 0.7f, 1.0f), line, cx, y1);
  } else if (info.newYearLeft >= 0 && info.newYearLeft <= 12 * 3600) {
    // New Year's Eve (update 72), from noon: the time left, glowing gold,
    // and how to get to the countdown.
    char line[40], left[24];
    fx::formatNewYear(info.newYearLeft, left, sizeof(left));
    std::snprintf(line, sizeof(line), "%s to %d", left, info.newYearYear);
    os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(0.12f, 0.75f, 0.85f + 0.15f * std::sin(now * 3.0f)), line,
             cx, y1);
    os::text(canvas, &fonts::FreeSans9pt7b, theme.dim, "tap for the countdown", cx, y2);
  } else if (info.burnNight) {
    os::text(canvas, &fonts::FreeSansBold12pt7b, fx::hsv565(0.05f + 0.03f * std::sin(now * 9.0f), 1.0f, 1.0f),
             "BURN NIGHT", cx, y1);
    os::text(canvas, &fonts::FreeSans9pt7b, theme.dim, "the Man burns tonight", cx, y2);
  } else {
#ifdef TOTEM_MOLLY
    // Molly's clock (update 44): tonight's moon and its name, then the sun.
    const char* moon = fx::moonName(info.moon);
    canvas.setFont(&fonts::FreeSans12pt7b);
    const float tw = canvas.textWidth(moon), mr = R * 0.06f, gap = R * 0.05f;
    const float x0 = cx - (tw + 2.0f * mr + gap) * 0.5f;
    drawMoon(canvas, x0 + mr, y1, mr, info.moon, fx::hsv565(0.13f, 0.12f, 0.97f), fx::hsv565(0.6f, 0.25f, 0.22f));
    os::text(canvas, &fonts::FreeSans12pt7b, os::tintOr(theme, theme.dim), moon, x0 + 2.0f * mr + gap + tw * 0.5f, y1);
    if (info.sunKnown) {
      char line[40];
      const int h = info.sunMinutes / 60, m = info.sunMinutes % 60;
      if (h > 0) {
        std::snprintf(line, sizeof(line), "%s in %dh %02dm", info.sunRiseNext ? "Sunrise" : "Sunset", h, m);
      } else {
        std::snprintf(line, sizeof(line), "%s in %d min", info.sunRiseNext ? "Sunrise" : "Sunset", m);
      }
      os::text(canvas, &fonts::FreeSans9pt7b, theme.dim, line, cx, y2);
    }
  }
#else
    if (info.lostCamp[0] != '\0') {
      os::text(canvas, &fonts::FreeSans9pt7b, fx::hsv565(hue, 0.5f, theme.accentValue), info.lostCamp, cx, y1);
    }
    if (info.sunKnown) {
      char line[40];
      const int h = info.sunMinutes / 60, m = info.sunMinutes % 60;
      if (h > 0) {
        std::snprintf(line, sizeof(line), "%s in %dh %02dm", info.sunRiseNext ? "Sunrise" : "Sunset", h, m);
      } else {
        std::snprintf(line, sizeof(line), "%s in %d min", info.sunRiseNext ? "Sunrise" : "Sunset", m);
      }
      const float y = info.lostCamp[0] != '\0' ? y2 : y1;
      os::text(canvas, &fonts::FreeSans9pt7b, theme.dim, line, cx - R * 0.06f, y);
      canvas.setFont(&fonts::FreeSans9pt7b);
      const float mx = cx - R * 0.06f + canvas.textWidth(line) * 0.5f + R * 0.10f;
      drawMoon(canvas, mx, y, R * 0.05f, info.moon, fx::hsv565(0.13f, 0.15f, 0.95f), fx::hsv565(0.6f, 0.2f, 0.25f));
    }
  }
#endif

  // A hint for the first few seconds.
  // Not under the 14:14 sign, whose second line sits where the hint goes (fixed in update 49).
  if (frame.timeMs < 6000 && !upsideDown && !(eggs && t.hour == 14 && t.minute == 14)) {
    canvas.setFont(&fonts::FreeSans9pt7b);
    canvas.setTextColor(theme.dim);
    canvas.drawString("tap for apps", static_cast<int>(cx), static_cast<int>(cy + R * 0.78f));
  }

  // Upside down, the whole face turns over, so it reads the right way up.
  if (upsideDown) {
    auto* p = static_cast<uint16_t*>(canvas.getBuffer());
    if (p != nullptr) std::reverse(p, p + canvas.width() * canvas.height());
  }
}
