#include "app/Version.h"
#include "patterns/CrewPattern.h"

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kTwoPi;

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s, v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}

// Where round the dial a friend sits, from their radio address.
float spotFor(const uint8_t id[6]) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < 6; ++i) h = (h ^ id[i]) * 16777619u;
  return static_cast<float>(h % 360) / 360.0f;
}

}  // namespace

void CrewPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  sweep_ = 0.0f;
  wasDown_ = true;  // a finger already down is not a tap
  sinceCall_ = 10.0f;
}

void CrewPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  sweep_ += frame.dt * 1.2f;  // steady
  sinceCall_ += frame.dt;

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const fx::Crew& crew = *party.crew;

  // Taps: the top calls the crew, the bottom turns sync on or off.
  if (frame.touch.down && !wasDown_) {
    if (frame.touch.y < cy - R * 0.45f) {
      party.callCrew = true;
      sinceCall_ = 0.0f;
    } else if (frame.touch.y > cy + R * 0.45f) {
      party.toggleSync = true;
    }
  }
  wasDown_ = frame.touch.down;

  canvas.fillScreen(TFT_BLACK);

  // The rings: right here, close, nearby, far. They pulse on the beat.
  const float rings[] = {0.22f, 0.44f, 0.66f, 0.88f};
  for (int i = 0; i < 4; ++i) {
    canvas.drawCircle(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * rings[i]),
                      hsv(0.45f, 0.8f, 0.25f + 0.35f * pulse));
  }
  // The sweep, with a fading trail behind it.
  for (int k = 0; k < 14; ++k) {
    const float a = sweep_ - k * 0.045f;
    fastdraw::wideLine(canvas, cx, cy, cx + R * 0.88f * std::cos(a), cy + R * 0.88f * std::sin(a), 2.0f,
                        hsv(0.45f, 0.8f, (0.75f - 0.05f * k) * (0.7f + 0.3f * pulse)));
  }

  // Friends: nearer the middle the stronger their signal.
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);
  for (int i = 0; i < crew.count(); ++i) {
    const fx::CrewMember& m = crew.member(i);
    const float near = (m.rssi + 95.0f) / 50.0f;  // -45 dBm right here, -95 far
    const float r = R * (0.88f - 0.70f * (near < 0.0f ? 0.0f : (near > 1.0f ? 1.0f : near)));
    const float a = kTwoPi * spotFor(m.id);
    const float x = cx + r * std::cos(a), y = cy + r * std::sin(a);
    // Brightest just after the sweep passes over them.
    float behind = std::fmod(sweep_ - a, kTwoPi);
    if (behind < 0.0f) behind += kTwoPi;
    const float lit = std::exp(-behind * 1.5f);
    const float hue = 0.83f + 0.08f * i;
    fastdraw::circle(canvas, x, y, 13.0f + 5.0f * pulse, hsv(hue, 0.7f, 0.25f + 0.3f * lit));
    fastdraw::circle(canvas, x, y, 7.0f + 2.0f * pulse, hsv(hue, 0.4f, 0.7f + 0.3f * lit));
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    canvas.setTextColor(TFT_WHITE);
    const float ly = y < cy ? y - 26.0f : y + 26.0f;
    canvas.drawString(m.name, static_cast<int>(x), static_cast<int>(ly));
    canvas.setFont(&fonts::FreeSans9pt7b);
    canvas.setTextColor(hsv(hue, 0.4f, 0.9f));
    canvas.drawString(fx::closenessName(fx::closenessOf(m.rssi)), static_cast<int>(x),
                      static_cast<int>(ly + (y < cy ? -20.0f : 20.0f)));
  }

  // Me in the middle.
  fastdraw::circle(canvas, cx, cy, 10.0f + 4.0f * pulse, hsv(0.45f, 0.5f, 1.0f));
  canvas.setFont(&fonts::FreeSans9pt7b);
  canvas.setTextColor(hsv(0.45f, 0.3f, 0.9f));
  canvas.drawString(frame.name, static_cast<int>(cx), static_cast<int>(cy + 26));

  if (crew.count() == 0) {
    canvas.setFont(&fonts::FreeSans12pt7b);
    canvas.setTextColor(hsv(0.45f, 0.3f, 0.6f + 0.4f * std::sin(frame.timeMs * 0.003f) * 0.5f + 0.2f));
    canvas.drawString("Looking for the crew...", static_cast<int>(cx), static_cast<int>(cy - R * 0.30f));

    // The radio check: says whether the radio hears nothing at all (a radio
    // problem) or hears watches with another code (the codes differ).
    char line[64];
    canvas.setFont(&fonts::FreeSans9pt7b);
    canvas.setTextColor(hsv(0.45f, 0.2f, 0.75f));
    std::snprintf(line, sizeof(line), "Crew code: %s", party.crewCode);
    canvas.drawString(line, static_cast<int>(cx), static_cast<int>(cy + R * 0.25f));
    if (!party.radioOn) {
      std::snprintf(line, sizeof(line), "Radio is off");
    } else if (party.radioFailed > 0) {
      std::snprintf(line, sizeof(line), "Ch %d - sent %lu, out %lu, %lu failed", party.radioChannel,
                    static_cast<unsigned long>(party.radioSent), static_cast<unsigned long>(party.radioOut),
                    static_cast<unsigned long>(party.radioFailed));
    } else {
      std::snprintf(line, sizeof(line), "Ch %d - sent %lu, out %lu - %s", party.radioChannel,
                    static_cast<unsigned long>(party.radioSent), static_cast<unsigned long>(party.radioOut),
                    party.radioAwake ? "awake" : "dozing");
    }
    canvas.drawString(line, static_cast<int>(cx), static_cast<int>(cy + R * 0.34f));
    uint16_t verdictColor = hsv(0.12f, 0.6f, 0.95f);
    if (!party.radioOn) {
      std::snprintf(line, sizeof(line), "Turn on Crew sync or Crew messages");
    } else if (party.radioHeard == 0) {
      std::snprintf(line, sizeof(line), "Heard nothing from any " PUCK_WORD " yet");
    } else if (party.radioOtherCrews > 0) {
      std::snprintf(line, sizeof(line), "Heard %lu from a different code",
                    static_cast<unsigned long>(party.radioOtherCrews));
    } else if (party.radioUnreadable > 0) {
      std::snprintf(line, sizeof(line), "Heard %lu it can't read",
                    static_cast<unsigned long>(party.radioUnreadable));
    } else {
      std::snprintf(line, sizeof(line), "Heard %lu", static_cast<unsigned long>(party.radioHeard));
      verdictColor = hsv(0.45f, 0.5f, 0.9f);
    }
    canvas.setTextColor(verdictColor);
    canvas.drawString(line, static_cast<int>(cx), static_cast<int>(cy + R * 0.43f));
  }

  // The two buttons.
  const bool calling = sinceCall_ < 3.0f;
  canvas.fillRoundRect(static_cast<int>(cx - R * 0.34f), static_cast<int>(cy - R * 0.80f), static_cast<int>(R * 0.68f),
                       static_cast<int>(R * 0.20f), 18, calling ? hsv(0.83f, 0.8f, 0.9f) : hsv(0.83f, 0.7f, 0.35f));
  canvas.setFont(&fonts::FreeSansBold12pt7b);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(calling ? "CALLING..." : "CALL CREW", static_cast<int>(cx), static_cast<int>(cy - R * 0.70f));

  const bool sync = crew.sync();
  canvas.fillRoundRect(static_cast<int>(cx - R * 0.34f), static_cast<int>(cy + R * 0.60f), static_cast<int>(R * 0.68f),
                       static_cast<int>(R * 0.20f), 18, sync ? hsv(0.45f, 0.8f, 0.55f + 0.3f * pulse) : hsv(0.6f, 0.2f, 0.25f));
  canvas.drawString(sync ? "SYNC ON" : "SYNC OFF", static_cast<int>(cx), static_cast<int>(cy + R * 0.70f));
}
