#include "patterns/LostPattern.h"

#include <cmath>

#include "os/AppKit.h"
#include "patterns/PartyInfo.h"

void LostPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const PartyInfo& p = *frame.party;
  const float t = frame.timeMs * 0.001f;
  const float glow = 0.5f + 0.5f * std::sin(t * 2.0f);

  canvas.fillScreen(os::hsv(0.6f, 0.6f, 0.06f));
  // A slowly breathing ring, easy to spot on the ground.
  for (int k = 0; k < 6; ++k) {
    canvas.drawArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R - 2 - k * 3),
                   static_cast<int>(R - 3 - k * 3), 0, 360, os::hsv(0.5f, 0.6f, (0.25f + 0.6f * glow) * (6 - k) / 6.0f));
  }

  float y = cy - R * 0.60f;
  if (p.lostMode) {
    os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.08f, 0.9f, 0.7f + 0.3f * glow), "I fell off!", cx, y);
    y += R * 0.17f;
    os::text(canvas, &fonts::FreeSans12pt7b, TFT_WHITE, "Please return me to", cx, y);
  } else {
    os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.5f, 0.6f, 0.9f), "IF FOUND, PLEASE", cx, y);
    y += R * 0.13f;
    os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.5f, 0.6f, 0.9f), "RETURN TO", cx, y);
  }

  if (p.lostName[0] == '\0' && p.lostPhone[0] == '\0') {
    os::text(canvas, &fonts::FreeSans12pt7b, os::hsv(0.0f, 0.0f, 0.7f), "Not set up yet:", cx, cy + R * 0.05f);
    os::text(canvas, &fonts::FreeSans12pt7b, os::hsv(0.0f, 0.0f, 0.7f), "add it on the phone page", cx,
             cy + R * 0.20f);
    return;
  }
  y = cy - R * 0.18f;
  os::text(canvas, &fonts::FreeSansBold24pt7b, TFT_WHITE, p.lostName, cx, y);
  y += R * 0.25f;
  if (p.lostPhone[0] != '\0') {
    os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.33f, 0.5f, 1.0f), p.lostPhone, cx, y);
    y += R * 0.19f;
  }
  if (p.lostEmail[0] != '\0') {
    os::text(canvas, &fonts::FreeSans12pt7b, os::hsv(0.0f, 0.0f, 0.9f), p.lostEmail, cx, y);
    y += R * 0.16f;
  }
  if (p.lostCamp[0] != '\0') {
    os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.12f, 0.7f, 1.0f), p.lostCamp, cx, y);
  }
  if (p.lostMode) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.6f), "Thank you!", cx, cy + R * 0.78f);
  }
}
