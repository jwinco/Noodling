#include "patterns/ClockPages.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "fx/holiday.h"
#include "fx/party.h"
#include "fx/rampage.h"
#include "os/AppKit.h"
#include "os/Theme.h"
#include "patterns/PartyInfo.h"
#include "patterns/fastdraw.h"

namespace {

// Rainbow colours, one per digit place, like the clock face's numbers.
uint16_t rainbow(int i, float v = 1.0f) { return fx::hsv565(std::fmod(0.95f + i * 0.17f, 1.0f), 0.7f, v); }

}  // namespace

void DigitalClockPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const PartyInfo& info = *frame.party;
  const os::Theme theme = os::themeFor(info);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f, R = cx < cy ? cx : cy;
  if (!theme.painted) canvas.fillScreen(theme.background);
  if (canvas.getBuffer() == nullptr) return;
  const fx::LocalTime& t = info.local;
  if (!info.timeKnown) {
    os::text(canvas, &fonts::FreeSansBold24pt7b, theme.dim, "--:--", cx, cy);
    os::text(canvas, &fonts::FreeSans12pt7b, theme.dim, "connect the phone", cx, cy + R * 0.35f);
    return;
  }
  const int h = info.clock24 ? t.hour : (t.hour % 12 == 0 ? 12 : t.hour % 12);
  char text[8];
  std::snprintf(text, sizeof(text), info.clock24 ? "%02d%02d" : "%d%02d", h, t.minute);
  const int n = static_cast<int>(std::strlen(text));
  // Big digits: the 24-point font drawn at twice its size, a colour each,
  // laid out by width with a gap for the colon before the minutes.
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(2);
  canvas.setTextDatum(middle_left);
  const float gap = R * 0.16f, y = cy - R * 0.06f;
  float w = gap;
  char one[2] = {0, 0};
  for (int i = 0; i < n; ++i) {
    one[0] = text[i];
    w += canvas.textWidth(one);
  }
  float x = cx - w * 0.5f;
  float colonX = cx;
  for (int i = 0; i < n; ++i) {
    if (i == n - 2) {
      colonX = x + gap * 0.5f;
      x += gap;
    }
    one[0] = text[i];
    canvas.setTextColor(rainbow(i + (n == 3 ? 1 : 0)));
    canvas.drawString(one, static_cast<int>(x), static_cast<int>(y));
    x += canvas.textWidth(one);
  }
  canvas.setTextSize(1);
  // The colon blinks with the seconds.
  if (t.second % 2 == 0) {
    fastdraw::circle(canvas, colonX, y - R * 0.1f, R * 0.035f, theme.text);
    fastdraw::circle(canvas, colonX, y + R * 0.1f, R * 0.035f, theme.text);
  }
  if (!info.clock24) os::text(canvas, &fonts::FreeSansBold12pt7b, theme.dim, t.hour < 12 ? "am" : "pm", cx + R * 0.62f, y + R * 0.3f);
  char line[40];
  os::text(canvas, &fonts::FreeSansBold18pt7b, theme.text, fx::weekdayName(t.weekday), cx, cy - R * 0.55f);
  std::snprintf(line, sizeof(line), "%s %d", fx::monthName(t.month), t.day);
  os::text(canvas, &fonts::FreeSansBold18pt7b, fx::hsv565(0.55f, 0.5f, 1.0f), line, cx, cy + R * 0.42f);
  // The seconds as a row of dots filling up.
  for (int i = 0; i < 12; ++i) {
    const bool lit = i < (t.second + 1) / 5;
    fastdraw::circle(canvas, cx + (i - 5.5f) * R * 0.07f, cy + R * 0.62f, lit ? R * 0.018f : R * 0.01f,
                     lit ? rainbow(i) : theme.dim);
  }
}

void CalendarPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const PartyInfo& info = *frame.party;
  const os::Theme theme = os::themeFor(info);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f, R = cx < cy ? cx : cy;
  if (!theme.painted) canvas.fillScreen(theme.background);
  if (canvas.getBuffer() == nullptr) return;
  if (!info.timeKnown) {
    os::text(canvas, &fonts::FreeSansBold18pt7b, theme.dim, "Calendar", cx, cy - R * 0.1f);
    os::text(canvas, &fonts::FreeSans12pt7b, theme.dim, "connect the phone", cx, cy + R * 0.2f);
    return;
  }
  const fx::LocalTime& t = info.local;
  char line[40];
  std::snprintf(line, sizeof(line), "%s %d", fx::monthName(t.month), t.year);
  os::text(canvas, &fonts::FreeSansBold18pt7b, fx::hsv565(0.55f, 0.5f, 1.0f), line, cx, cy - R * 0.68f);
  static const char* kDays[7] = {"S", "M", "T", "W", "T", "F", "S"};
  const float colW = R * 0.205f, rowH = R * 0.2f, x0 = cx - colW * 3.0f, y0 = cy - R * 0.46f;
  for (int d = 0; d < 7; ++d) {
    os::text(canvas, &fonts::FreeSansBold9pt7b, d == 0 || d == 6 ? fx::hsv565(0.95f, 0.5f, 1.0f) : theme.dim, kDays[d],
             x0 + d * colW, y0);
  }
  // The weekday of the 1st: back from today.
  const int first = ((t.weekday - (t.day - 1)) % 7 + 7) % 7;
  static const int kLen[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  const bool leap = (t.year % 4 == 0 && t.year % 100 != 0) || t.year % 400 == 0;
  const int days = kLen[t.month - 1] + (t.month == 2 && leap ? 1 : 0);
  const float pulse = 0.75f + 0.25f * std::sin(frame.timeMs * 0.004f);
  for (int d = 1; d <= days; ++d) {
    const int cell = first + d - 1, col = cell % 7, row = cell / 7;
    const float x = x0 + col * colW, y = y0 + rowH * (row + 1);
    const int hol = fx::holidayOn(t.year, t.month, d);
    // A birthday on that day?
    char md[8];
    std::snprintf(md, sizeof(md), "%02d-%02d", t.month, d);
    const bool bday = info.birthdays != nullptr && std::strstr(info.birthdays, md) != nullptr;
    if (d == t.day) {
      fastdraw::circle(canvas, x, y, R * 0.088f, fx::hsv565(0.12f, 0.8f, pulse));
    } else if (d < t.day) {
      // gone by: dimmer
    }
    uint16_t ink = d == t.day ? TFT_BLACK : (d < t.day ? theme.dim : theme.text);
    if (hol >= 0 && d != t.day) ink = fx::hsv565(fx::holidayInfo(static_cast<fx::Holiday>(hol)).hue, 0.6f, 1.0f);
    std::snprintf(line, sizeof(line), "%d", d);
    os::text(canvas, &fonts::FreeSansBold9pt7b, ink, line, x, y);
    if (hol >= 0) fastdraw::circle(canvas, x, y + R * 0.065f, R * 0.016f, fx::hsv565(fx::holidayInfo(static_cast<fx::Holiday>(hol)).hue, 0.8f, 1.0f));
    if (bday) fastdraw::circle(canvas, x + R * 0.05f, y - R * 0.06f, R * 0.02f, fx::hsv565(0.9f, 0.6f, 1.0f));
  }
}
