#include "patterns/SetTimesPattern.h"

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr int kTicks = 60;

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s, v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}

void centred(M5Canvas& canvas, const lgfx::IFont* font, uint16_t colour, const char* text, float x, float y) {
  canvas.setFont(font);
  canvas.setTextColor(colour);
  canvas.drawString(text, static_cast<int>(x), static_cast<int>(y));
}

// "in 12 min" or "in 1 h 5 min".
void untilText(int minutes, char* out, size_t size) {
  if (minutes < 60) {
    std::snprintf(out, size, "in %d min", minutes);
  } else {
    std::snprintf(out, size, "in %d h %d min", minutes / 60, minutes % 60);
  }
}

}  // namespace

void SetTimesPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  chase_ = 0.0f;
}

void SetTimesPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  chase_ += frame.dt * 0.5f;  // steady
  const PartyInfo& party = *frame.party;
  const fx::SetTimes& sets = *party.sets;

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  canvas.fillScreen(TFT_BLACK);
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);

  const fx::Set* now[2];
  const fx::Set* next[2];
  const int onNow = party.timeKnown ? sets.onNow(party.minuteOfWeek, now, 2) : 0;
  const int upNext = party.timeKnown ? sets.upNext(party.minuteOfWeek, next, 2) : 0;

  // The ring: how far through the wait for the next set, ticks lit to there.
  float done = 0.0f;
  if (upNext > 0) {
    const int wait = fx::minutesUntil(party.minuteOfWeek, next[0]->start);
    done = wait >= 60 ? 0.0f : 1.0f - wait / 60.0f;  // the last hour counts down
  }
  for (int i = 0; i < kTicks; ++i) {
    const float u = static_cast<float>(i) / kTicks;
    const float a = -kPi * 0.5f + kTwoPi * u;
    const bool lit = u < done;
    float chase = chase_ - u * 4.0f;
    chase -= std::floor(chase);
    const float v = lit ? 0.7f + 0.3f * pulse : 0.15f + 0.25f * std::pow(chase, 8.0f);
    fastdraw::wideLine(canvas, cx + R * 0.84f * std::cos(a), cy + R * 0.84f * std::sin(a), cx + R * 0.94f * std::cos(a),
                        cy + R * 0.94f * std::sin(a), i % 5 == 0 ? 4.0f : 2.5f, hsv(0.85f - 0.3f * u, 0.7f, v));
  }

  char text[48];
  if (!party.timeKnown) {
    centred(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, "Set the time", cx, cy - 14);
    centred(canvas, &fonts::FreeSans12pt7b, hsv(0.0f, 0.0f, 0.7f), "from the phone page", cx, cy + 16);
    return;
  }
  // The clock.
  const int h12 = party.hour % 12 == 0 ? 12 : party.hour % 12;
  std::snprintf(text, sizeof(text), "%d:%02d", h12, party.minute);
  centred(canvas, &fonts::FreeSansBold18pt7b, hsv(0.12f, 0.3f, 0.85f + 0.15f * pulse), text, cx, cy - R * 0.62f);

  if (sets.count() == 0) {
    centred(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, "No set times yet", cx, cy - 14);
    centred(canvas, &fonts::FreeSans12pt7b, hsv(0.0f, 0.0f, 0.7f), "Load them on the phone page", cx, cy + 16);
    return;
  }

  // On now.
  float y = cy - R * 0.38f;
  centred(canvas, &fonts::FreeSansBold9pt7b, hsv(0.92f, 0.7f, 1.0f), "ON NOW", cx, y);
  y += R * 0.15f;
  if (onNow == 0) {
    centred(canvas, &fonts::FreeSans12pt7b, hsv(0.0f, 0.0f, 0.6f), "nobody - go get water", cx, y);
  }
  for (int i = 0; i < onNow; ++i) {
    centred(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, now[i]->artist, cx, y);
    if (now[i]->stage[0] != '\0') {
      centred(canvas, &fonts::FreeSans9pt7b, hsv(0.92f, 0.3f, 0.8f), now[i]->stage, cx, y + 22);
    }
    y += R * 0.20f;
  }

  // Up next.
  y = cy + R * 0.18f;
  centred(canvas, &fonts::FreeSansBold9pt7b, hsv(0.55f, 0.7f, 1.0f), "UP NEXT", cx, y);
  y += R * 0.15f;
  for (int i = 0; i < upNext; ++i) {
    centred(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, next[i]->artist, cx, y);
    char when[24];
    untilText(fx::minutesUntil(party.minuteOfWeek, next[i]->start), when, sizeof(when));
    if (next[i]->stage[0] != '\0') {
      std::snprintf(text, sizeof(text), "%s  -  %s", when, next[i]->stage);
    } else {
      std::snprintf(text, sizeof(text), "%s", when);
    }
    centred(canvas, &fonts::FreeSans9pt7b, hsv(0.55f, 0.3f, 0.85f), text, cx, y + 22);
    y += R * 0.20f;
  }
}
