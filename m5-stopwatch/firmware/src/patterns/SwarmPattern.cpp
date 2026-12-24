#include "app/Version.h"
#include "patterns/SwarmPattern.h"

#include <cmath>
#include <cstdio>

#include "fx/swarm.h"
#include "patterns/PartyInfo.h"

namespace {

// Each button's colour; Colour's turns.
constexpr float kHues[fx::kBasicCueCount] = {0.92f, 0.55f, 0.0f, 0.07f, 0.13f, 0.0f};

float colourHue(float time) { return time * 0.08f - std::floor(time * 0.08f); }

}  // namespace

void SwarmPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  sentAge_ = 10.0f;
}

void SwarmPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  time_ += frame.dt;
  sentAge_ += frame.dt;
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const float w = R * 0.66f, h = R * 0.27f;

  auto spot = [&](int i, float* x, float* y) {
    *x = cx + (i % 2 == 0 ? -1.0f : 1.0f) * R * 0.36f;
    *y = cy + (-0.28f + 0.33f * static_cast<float>(i / 2)) * R;
  };

  if (touches_.tap()) {
    for (int i = 0; i < fx::kBasicCueCount; ++i) {
      float x, y;
      spot(i, &x, &y);
      const float dx = touches_.x() - x, dy = touches_.y() - y;
      if (std::fabs(dx) <= w / 2 && std::fabs(dy) <= h / 2) {
        party.sendCue = i + 1;
        party.sendCueHue = static_cast<int>(colourHue(time_) * 255.0f);
        sent_ = i + 1;
        sentAge_ = 0.0f;
      }
    }
  }

  canvas.fillScreen(os::hsv(0.13f, 0.6f, 0.03f * pulse));
  os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.13f, 0.75f, 1.0f), "SWARM", cx, cy - R * 0.72f);
  char line[40];
  const int size = party.crew != nullptr ? party.crew->size() : 1;
  if (size <= 1) {
    std::snprintf(line, sizeof(line), "No crew in range yet");
  } else {
    std::snprintf(line, sizeof(line), "%d " PUCK_WORDS ", all at once", size);
  }
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.7f), line, cx, cy - R * 0.53f);

  for (int i = 0; i < fx::kBasicCueCount; ++i) {
    float x, y;
    spot(i, &x, &y);
    const fx::Cue cue = static_cast<fx::Cue>(i + 1);
    const float hue = cue == fx::Cue::Colour ? colourHue(time_) : kHues[i];
    const bool justSent = sent_ == i + 1 && sentAge_ < 1.5f;
    const float sat = cue == fx::Cue::Pulse || cue == fx::Cue::Countdown ? 0.35f : 0.85f;
    const uint16_t fill = justSent ? os::hsv(0.33f, 0.8f, 0.85f) : os::hsv(hue, sat, 0.45f + 0.35f * pulse);
    os::pill(canvas, x, y, w, h, fill, TFT_WHITE, justSent ? "SENT" : fx::cueName(cue),
             &fonts::FreeSansBold12pt7b);
  }
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.55f), "Tap one: every crew " PUCK_WORD " does it", cx,
           cy + R * 0.76f);
}
