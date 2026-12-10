#include "patterns/EarGuardPattern.h"

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kPi;

constexpr int kSegments = 36;
constexpr float kLowDb = 60.0f, kHighDb = 120.0f;

uint16_t hsv(float h, float s, float v) { return fx::hsv565(h, s, v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v)); }

// The colour for a level: blue fine, amber loud, red damaging.
float hueFor(float db) {
  if (db < 85.0f) return 0.55f;
  if (db < 100.0f) return 0.09f;
  return 0.98f;
}

}  // namespace

void EarGuardPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
}

void EarGuardPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  const fx::EarGuard& ears = *frame.party->ears;
  const float level = ears.level();

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  canvas.fillScreen(TFT_BLACK);

  // The gauge: three quarters of a circle, open at the bottom.
  const float start = kPi * 0.75f, span = kPi * 1.5f;
  for (int i = 0; i < kSegments; ++i) {
    const float db = kLowDb + (kHighDb - kLowDb) * (i + 0.5f) / kSegments;
    const bool lit = db <= level;
    const float a = start + span * (i + 0.15f) / kSegments;
    const float b = start + span * (i + 0.85f) / kSegments;
    const float v = lit ? 0.75f + 0.25f * pulse : 0.14f;
    const uint16_t c = hsv(hueFor(db), lit ? 0.85f : 0.6f, v);
    for (float r = R * 0.78f; r < R * 0.93f; r += 2.0f) {
      fastdraw::wideLine(canvas, cx + r * std::cos(a), cy + r * std::sin(a), cx + r * std::cos(b), cy + r * std::sin(b), 2.5f, c);
    }
  }

  // The level.
  char text[40];
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(1.6f + 0.08f * pulse);
  canvas.setTextColor(hsv(hueFor(level), 0.5f, 1.0f));
  std::snprintf(text, sizeof(text), "%d", static_cast<int>(std::lround(level < 0.0f ? 0.0f : level)));
  canvas.drawString(text, static_cast<int>(cx), static_cast<int>(cy - R * 0.18f));
  canvas.setTextSize(1);
  canvas.setFont(&fonts::FreeSans12pt7b);
  canvas.setTextColor(hsv(0.0f, 0.0f, 0.75f));
  canvas.drawString(frame.party->earAlerts ? "dB" : "dB (rough)", static_cast<int>(cx), static_cast<int>(cy + R * 0.02f));

  // Tonight's dose, as a bar.
  const float dose = ears.dose();
  const float bw = R * 0.9f, bh = R * 0.07f, bx = cx - bw * 0.5f, by = cy + R * 0.16f;
  canvas.fillRoundRect(static_cast<int>(bx), static_cast<int>(by), static_cast<int>(bw), static_cast<int>(bh), 6,
                       hsv(0.0f, 0.0f, 0.18f));
  const float filled = dose > 1.0f ? 1.0f : dose;
  if (filled > 0.01f) {
    canvas.fillRoundRect(static_cast<int>(bx), static_cast<int>(by), static_cast<int>(bw * filled), static_cast<int>(bh), 6,
                         hsv(dose < 0.5f ? 0.55f : (dose < 1.0f ? 0.09f : 0.98f), 0.85f, 0.9f));
  }
  canvas.setFont(&fonts::FreeSans9pt7b);
  canvas.setTextColor(hsv(0.0f, 0.0f, 0.85f));
  std::snprintf(text, sizeof(text), "Tonight's dose: %d%%", static_cast<int>(dose * 100.0f));
  canvas.drawString(text, static_cast<int>(cx), static_cast<int>(by + bh + 18));

  const float left = ears.minutesLeft();
  if (dose >= 1.0f) {
    std::snprintf(text, sizeof(text), "Earplugs in, or take a break");
  } else if (left < 600.0f) {
    std::snprintf(text, sizeof(text), "Safe for about %d more min here", static_cast<int>(left));
  } else {
    std::snprintf(text, sizeof(text), "Your ears are fine");
  }
  canvas.drawString(text, static_cast<int>(cx), static_cast<int>(by + bh + 42));
}
