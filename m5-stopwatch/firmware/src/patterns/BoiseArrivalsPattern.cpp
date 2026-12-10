#include "patterns/BoiseArrivalsPattern.h"

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "patterns/PartyInfo.h"
#include "patterns/fastdraw.h"

namespace {

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s, v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}

constexpr float kAmber = 0.11f;

void text(M5Canvas& canvas, const lgfx::IFont* font, uint16_t colour, const char* s, float x, float y) {
  canvas.setFont(font);
  canvas.setTextColor(colour);
  canvas.drawString(s, static_cast<int>(x), static_cast<int>(y));
}

// A small plane seen from above, nose to the left.
void plane(M5Canvas& canvas, float x, float y, float s, uint16_t c) {
  canvas.fillRoundRect(static_cast<int>(x - s), static_cast<int>(y - s * 0.14f), static_cast<int>(2 * s),
                       static_cast<int>(s * 0.28f), static_cast<int>(s * 0.14f), c);
  canvas.fillTriangle(static_cast<int>(x - s * 0.1f), static_cast<int>(y), static_cast<int>(x + s * 0.35f),
                      static_cast<int>(y - s * 0.95f), static_cast<int>(x + s * 0.35f), static_cast<int>(y + s * 0.95f), c);
  canvas.fillTriangle(static_cast<int>(x + s * 0.65f), static_cast<int>(y), static_cast<int>(x + s),
                      static_cast<int>(y - s * 0.4f), static_cast<int>(x + s), static_cast<int>(y + s * 0.4f), c);
}

}  // namespace

void BoiseArrivalsPattern::begin(int width, int height) {
  beat_.reset();
  partying_ = false;
  width_ = width;
  height_ = height;
}

void BoiseArrivalsPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const PartyInfo& party = *frame.party;
  // Touchdown: off to gate B14.
  if (party.justLanded && !partying_) {
    partying_ = true;
    party_.begin(width_, height_);
  }
  if (partying_) {
    party_.render(canvas, frame);
    return;
  }

  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  canvas.fillScreen(TFT_BLACK);
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);

  // The board's header and its frame of lights.
  const float top = cy - R * 0.62f, bottom = cy + R * 0.62f;
  canvas.fillRoundRect(static_cast<int>(cx - R * 0.80f), static_cast<int>(top - R * 0.12f), static_cast<int>(R * 1.6f),
                       static_cast<int>(R * 0.22f), 10, hsv(kAmber, 0.9f, 0.55f + 0.3f * pulse));
  text(canvas, &fonts::FreeSansBold12pt7b, TFT_BLACK, "ARRIVALS  BOI", cx, top - R * 0.01f);
  for (int i = 0; i < 11; ++i) {
    const float x = cx - R * 0.75f + R * 1.5f * i / 10.0f;
    fastdraw::circle(canvas, x, bottom + R * 0.10f, 3.0f, hsv(kAmber, 0.5f, 0.3f + 0.7f * pulse));
  }

  char line[48];
  // Positions come from the phone page over Bluetooth (no hotspot needed),
  // or from the internet over Wi-Fi.
  if (!party.viaPhone && (!party.wifiSetUp || !party.wifiAllowed)) {
    text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, "Waiting for flights", cx, cy - 20);
    text(canvas, &fonts::FreeSans9pt7b, hsv(0.0f, 0.0f, 0.75f), "Open the phone page and", cx, cy + 12);
    text(canvas, &fonts::FreeSans9pt7b, hsv(0.0f, 0.0f, 0.75f), "turn on Follow flights", cx, cy + 34);
    return;
  }
  if (!party.viaPhone && !party.wifiConnected) {
    text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, "Joining Wi-Fi...", cx, cy - 8);
    text(canvas, &fonts::FreeSans9pt7b, hsv(0.0f, 0.0f, 0.75f), "Is the hotspot on?", cx, cy + 22);
    return;
  }

  // The flight: its call sign, or the next plane in.
  const bool following = party.flight[0] != '\0';
  std::snprintf(line, sizeof(line), "%s", following ? party.flight : (party.flightSeen ? party.plane.callSign : "ANY FLIGHT"));
  float y = cy - R * 0.36f;
  text(canvas, &fonts::FreeSansBold24pt7b, TFT_WHITE, line, cx, y);

  y += R * 0.24f;
  if (!party.flightSeen) {
    text(canvas, &fonts::FreeSansBold12pt7b, hsv(kAmber, 0.8f, 1.0f), "LOOKING...", cx, y);
    text(canvas, &fonts::FreeSans9pt7b, hsv(0.0f, 0.0f, 0.7f),
         following ? "Not in the air yet, or out of range" : "No plane landing right now", cx, y + 30);
  } else {
    const fx::Arrival& a = party.arrival;
    const bool final = a.leg == fx::Leg::Final || a.leg == fx::Leg::Landed;
    text(canvas, &fonts::FreeSansBold12pt7b, final ? hsv(0.33f, 0.7f, 1.0f) : hsv(kAmber, 0.8f, 1.0f),
         fx::legName(a.leg), cx, y);
    y += R * 0.17f;
    if (a.minutes >= 0.0f && a.leg != fx::Leg::Landed) {
      std::snprintf(line, sizeof(line), "%d mi  -  %d ft  -  %d min", static_cast<int>(a.miles),
                    static_cast<int>(a.heightFt / 100.0f) * 100, static_cast<int>(std::ceil(a.minutes)));
    } else {
      std::snprintf(line, sizeof(line), "%d mi from Boise", static_cast<int>(a.miles));
    }
    text(canvas, &fonts::FreeSans12pt7b, hsv(0.0f, 0.0f, 0.85f), line, cx, y);

    // The way in: the plane creeps toward BOI, the last 60 miles across.
    const float lx = cx - R * 0.62f, rx = cx + R * 0.62f, ly = cy + R * 0.30f;
    fastdraw::wideLine(canvas, lx, ly, rx, ly, 1.5f, hsv(0.62f, 0.3f, 0.45f));
    fastdraw::circle(canvas, lx, ly, 6.0f, hsv(0.33f, 0.7f, 0.7f + 0.3f * pulse));
    text(canvas, &fonts::FreeSansBold9pt7b, hsv(0.33f, 0.5f, 0.9f), "BOI", lx, ly + 18);
    const float u = a.miles > 60.0f ? 1.0f : a.miles / 60.0f;
    plane(canvas, lx + (rx - lx) * u, ly, R * 0.07f, TFT_WHITE);
  }

  if (party.viaPhone) {
    text(canvas, &fonts::FreeSans9pt7b, hsv(0.60f, 0.4f, 0.8f), "via phone", cx, bottom + R * 0.22f);
  }

  // Its gate, glowing on the beat.
  const float gy = cy + R * 0.48f;
  canvas.fillRoundRect(static_cast<int>(cx - R * 0.30f), static_cast<int>(gy - R * 0.08f), static_cast<int>(R * 0.60f),
                       static_cast<int>(R * 0.16f), 8, hsv(0.85f, 0.8f, 0.30f + 0.5f * pulse));
  text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, "GATE B14", cx, gy);
}
