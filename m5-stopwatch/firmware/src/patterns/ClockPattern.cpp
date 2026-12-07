#include "patterns/ClockPattern.h"

#include <cmath>
#include <cstdio>

#include "os/Theme.h"
#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"

namespace {
using shapes::kPi;
using shapes::kTwoPi;
}  // namespace

void ClockPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const PartyInfo& info = *frame.party;
  const os::Theme theme = os::themeFor(info.lightTheme);
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  canvas.fillScreen(theme.background);

  // Sixty ticks round the edge, and a dot sweeping smoothly for the seconds.
  const fx::LocalTime& t = info.local;
  const float seconds = info.timeKnown ? t.second + (frame.timeMs % 1000) * 0.001f : frame.timeMs * 0.001f;
  const float hue = 0.83f - 0.35f * (t.hour * 60 + t.minute) / 1440.0f;  // the colour drifts through the day
  for (int i = 0; i < 60; ++i) {
    const float a = -kPi * 0.5f + kTwoPi * i / 60.0f;
    const float r0 = R * (i % 5 == 0 ? 0.86f : 0.90f);
    canvas.drawWideLine(cx + r0 * std::cos(a), cy + r0 * std::sin(a), cx + R * 0.94f * std::cos(a),
                        cy + R * 0.94f * std::sin(a), i % 5 == 0 ? 3.0f : 1.5f, i % 5 == 0 ? theme.text : theme.dim);
  }
  const float sa = -kPi * 0.5f + kTwoPi * seconds / 60.0f;
  for (int k = 0; k < 10; ++k) {  // a short comet tail
    const float a = sa - k * 0.025f;
    canvas.fillSmoothCircle(cx + R * 0.90f * std::cos(a), cy + R * 0.90f * std::sin(a), 6.0f - 0.5f * k,
                            fx::hsv565(hue, 0.7f, theme.accentValue * (1.0f - k * 0.09f)));
  }

  os::drawStatus(canvas, theme, info, static_cast<int>(cy - R * 0.62f));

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

  // A hint for the first few seconds.
  if (frame.timeMs < 6000) {
    canvas.setFont(&fonts::FreeSans9pt7b);
    canvas.drawString("tap for apps", static_cast<int>(cx), static_cast<int>(cy + R * 0.58f));
  }
}
