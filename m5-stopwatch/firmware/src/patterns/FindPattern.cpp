#include "patterns/FindPattern.h"
#include "app/Version.h"

#include <cmath>
#include <cstdio>

#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"

using shapes::kPi;

void FindPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  shown_ = 0.0f;
  sample_ = 0.0f;
  shouted_ = 10.0f;
  for (float& h : history_) h = -100.0f;
}

void FindPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const fx::Crew& crew = *party.crew;
  shouted_ += frame.dt;

  canvas.fillScreen(TFT_BLACK);
  if (crew.count() == 0) {
    os::text(canvas, &fonts::FreeSansBold18pt7b, TFT_WHITE, "Find", cx, cy - R * 0.25f);
    os::text(canvas, &fonts::FreeSans12pt7b, os::hsv(0.0f, 0.0f, 0.75f), "No crew nearby", cx, cy + R * 0.02f);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.6f), "Everyone needs the same crew code", cx,
             cy + R * 0.22f);
    return;
  }

  // Who to show: help first, then fallen or lost watches, then the rest.
  int order[fx::Crew::kMaxMembers];
  int n = 0;
  for (int pass = 0; pass < 3; ++pass) {
    for (int i = 0; i < crew.count(); ++i) {
      const fx::CrewMember& m = crew.member(i);
      const int rank = m.help ? 0 : (m.lost ? 1 : 2);
      if (rank == pass) order[n++] = i;
    }
  }
  if (touches_.tap()) {
    const float x = touches_.x() - cx, y = touches_.y() - cy;
    if (y > R * 0.45f) {
      party.shoutMember = order[pick_ % n];
      shouted_ = 0.0f;
    } else if (std::fabs(x) > R * 0.35f) {
      pick_ = (pick_ + (x > 0 ? 1 : n - 1)) % n;
      for (float& h : history_) h = -100.0f;
    }
  }
  pick_ %= n;
  const fx::CrewMember& m = crew.member(order[pick_]);

  // Warmer or colder: the signal now against a few seconds ago.
  sample_ += frame.dt;
  if (sample_ >= 0.5f) {
    sample_ = 0.0f;
    for (int i = 7; i > 0; --i) history_[i] = history_[i - 1];
    history_[0] = m.rssi;
  }
  const float trend = history_[7] > -99.0f ? m.rssi - history_[7] : 0.0f;

  // The dial: cold blue on the left round to hot red on the right.
  const float heat = std::fmin(std::fmax((m.rssi + 95.0f) / 50.0f, 0.0f), 1.0f);
  shown_ += (heat - shown_) * (1.0f - std::exp(-frame.dt / 0.4f));
  constexpr int kSegments = 30;
  for (int i = 0; i < kSegments; ++i) {
    const float u = (i + 0.5f) / kSegments;
    const float a0 = 150.0f + 240.0f * i / kSegments, a1 = a0 + 240.0f / kSegments - 2.0f;
    const bool lit = u <= shown_;
    const float hue = 0.62f - 0.62f * u;
    canvas.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.92f), static_cast<int>(R * 0.76f),
                   a0, a1, lit ? os::hsv(hue, 0.9f, 0.75f + 0.25f * pulse) : os::hsv(hue, 0.5f, 0.15f));
  }

  char line[40];
  const char* word = heat > 0.85f ? "RIGHT HERE" : heat > 0.6f ? "HOT" : heat > 0.35f ? "WARM" : "COLD";
  const float hue = 0.62f - 0.62f * shown_;
  os::text(canvas, &fonts::FreeSansBold18pt7b, TFT_WHITE, m.name, cx, cy - R * 0.38f);
  os::text(canvas, &fonts::FreeSansBold24pt7b, os::hsv(hue, 0.8f, 1.0f), word, cx, cy - R * 0.08f);
  const char* how = trend > 3.0f ? "getting warmer" : trend < -3.0f ? "getting colder" : "walk around";
  os::text(canvas, &fonts::FreeSans12pt7b, os::hsv(0.0f, 0.0f, 0.8f), how, cx, cy + R * 0.13f);
  if (m.help || m.lost) {
    os::pill(canvas, cx, cy + R * 0.30f, R * 0.7f, R * 0.14f, os::hsv(m.help ? 0.0f : 0.08f, 1.0f, 0.9f), TFT_WHITE,
             m.help ? "NEEDS HELP" : PUCK_UPPER " LOST", &fonts::FreeSansBold9pt7b);
  } else if (m.fun > 0) {
    std::snprintf(line, sizeof(line), "fun level %d", m.fun);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.83f, 0.5f, 0.9f), line, cx, cy + R * 0.30f);
  }
  if (n > 1) {
    os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.0f, 0.0f, 0.6f), "<", cx - R * 0.62f, cy - R * 0.1f);
    os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.0f, 0.0f, 0.6f), ">", cx + R * 0.62f, cy - R * 0.1f);
  }
  os::pill(canvas, cx, cy + R * 0.58f, R * 0.62f, R * 0.2f,
           shouted_ < 3.0f ? os::hsv(0.83f, 0.9f, 1.0f) : os::hsv(0.83f, 0.8f, 0.45f + 0.3f * pulse), TFT_WHITE,
           shouted_ < 3.0f ? "SHOUTING" : "SHOUT");
}
