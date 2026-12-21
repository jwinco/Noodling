#pragma once

#include <M5GFX.h>

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "os/Looks.h"
#include "patterns/PartyInfo.h"

// Totem OS's look: the colours of the clock, the menus and Settings, in a dark
// theme (the default, kind to the AMOLED and the battery) and a light one.
// The light shows themselves always stay dark.
namespace os {

struct Theme {
  uint16_t background;
  uint16_t card;      // a menu row
  uint16_t text;
  uint16_t dim;       // secondary text
  float accentValue;  // how bright accent colours are drawn
  bool light;
  // Update 13 (from the Party Puck's update 44): the chosen colour (a hue,
  // or < 0 for the classic look), and whether a picture background is drawn
  // behind (nothing fills it).
  float tint = -1.0f;
  float tintSat = 0.0f;
  bool painted = false;
};

inline Theme themeFor(bool light) {
  if (light) return {fx::hsv565(0.6f, 0.04f, 0.96f), fx::hsv565(0.6f, 0.06f, 0.86f), fx::hsv565(0.6f, 0.3f, 0.12f),
                     fx::hsv565(0.6f, 0.15f, 0.42f), 0.80f, true};
  return {TFT_BLACK, fx::hsv565(0.65f, 0.35f, 0.14f), TFT_WHITE, fx::hsv565(0.6f, 0.1f, 0.62f), 1.0f, false};
}

// The theme with the background and colours chosen in Settings.
inline Theme themeFor(const PartyInfo& info) {
  const int b = info.backdrop >= 0 && info.backdrop < kBackdropCount ? info.backdrop : 0;
  const Backdrop& back = kBackdrops[b];
  // A picture background is dark, so it always takes the dark theme.
  Theme t = themeFor(info.lightTheme && back.art < 0);
  if (back.art >= 0) {
    t.painted = true;
  } else if (back.sat > 0.0f) {
    if (t.light) {
      t.background = fx::hsv565(back.hue, 0.14f, 0.96f);
      t.card = fx::hsv565(back.hue, 0.2f, 0.86f);
    } else {
      t.background = fx::hsv565(back.hue, back.sat, 0.12f);
      t.card = fx::hsv565(back.hue, back.sat * 0.55f, 0.24f);
    }
  }
  const int p = info.palette >= 0 && info.palette < kPaletteCount ? info.palette : 0;
  const Palette& pal = kPalettes[p];
  if (pal.hue >= 0.0f) {
    t.tint = pal.hue;
    t.tintSat = pal.sat;
    if (t.light) {
      t.dim = fx::hsv565(pal.hue, 0.35f, 0.40f);
    } else {
      if (back.sat <= 0.0f && back.art < 0) t.card = fx::hsv565(pal.hue, pal.sat * 0.6f, 0.17f);
      t.dim = fx::hsv565(pal.hue, pal.sat * 0.3f, 0.70f);
    }
  }
  return t;
}

// Titles and the clock's words in the chosen colour; `fallback` otherwise.
inline uint16_t tintOr(const Theme& theme, uint16_t fallback, float value = 1.0f) {
  if (theme.tint < 0.0f) return fallback;
  return fx::hsv565(theme.tint, theme.tintSat * 0.7f, value * (theme.light ? 0.45f : 1.0f));
}

inline uint16_t accent(const Theme& theme, float hue, float sat = 0.75f) {
  return fx::hsv565(hue - std::floor(hue), sat, theme.accentValue);
}

// The status row along the top of the round screen: Bluetooth, Wi-Fi, crew,
// silent and the battery, centred on `y`.
inline void drawStatus(M5Canvas& canvas, const Theme& theme, const PartyInfo& info, int y) {
  char text[16];
  // Lay the icons out right to left from the battery, then centre them.
  int width = 0;
  const bool crew = info.crew != nullptr && info.crew->count() > 0;
  width += 44;                                   // battery
  if (info.phoneConnected) width += 22;
  if (info.wifiConnected) width += 22;
  if (crew) width += 34;
  if (info.silent) width += 22;
  int x = canvas.width() / 2 - width / 2;
  canvas.setFont(&fonts::FreeSansBold9pt7b);
  canvas.setTextSize(1);
  canvas.setTextDatum(textdatum_t::middle_left);

  if (info.phoneConnected) {  // a Bluetooth rune
    const uint16_t c = accent(theme, 0.60f);
    canvas.drawLine(x + 4, y - 4, x + 12, y + 4, c);
    canvas.drawLine(x + 12, y + 4, x + 8, y + 8, c);
    canvas.drawLine(x + 8, y - 8, x + 8, y + 8, c);
    canvas.drawLine(x + 8, y - 8, x + 12, y - 4, c);
    canvas.drawLine(x + 12, y - 4, x + 4, y + 4, c);
    x += 22;
  }
  if (info.wifiConnected) {  // three arcs
    const uint16_t c = accent(theme, 0.50f);
    for (int r = 4; r <= 12; r += 4) canvas.drawArc(x + 8, y + 6, r, r - 1, 225, 315, c);
    canvas.fillCircle(x + 8, y + 5, 2, c);
    x += 22;
  }
  if (crew) {  // a dot and the crew count
    canvas.fillCircle(x + 5, y, 5, accent(theme, 0.45f));
    std::snprintf(text, sizeof(text), "%d", info.crew->count());
    canvas.setTextColor(theme.text);
    canvas.drawString(text, x + 13, y);
    x += 34;
  }
  if (info.silent) {  // a crossed-out bell
    const uint16_t c = theme.dim;
    canvas.fillArc(x + 8, y + 2, 7, 5, 180, 360, c);
    canvas.fillRect(x + 1, y + 2, 15, 3, c);
    canvas.drawLine(x, y + 8, x + 16, y - 8, accent(theme, 0.0f));
    x += 22;
  }
  // The battery: an outline filled to its charge, red when low.
  const int level = info.battery;
  const uint16_t edge = theme.dim;
  canvas.drawRoundRect(x, y - 6, 24, 12, 3, edge);
  canvas.fillRect(x + 24, y - 3, 2, 6, edge);
  if (level >= 0) {
    const uint16_t fill = level < 20 ? accent(theme, 0.0f) : (info.charging ? accent(theme, 0.33f) : theme.text);
    canvas.fillRect(x + 2, y - 4, 20 * level / 100, 8, fill);
    std::snprintf(text, sizeof(text), "%d", level);
  } else {
    std::snprintf(text, sizeof(text), "?");
  }
  canvas.setTextColor(theme.dim);
  canvas.drawString(text, x + 29, y);
}

}  // namespace os
