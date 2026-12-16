#include "patterns/MollyMeditatePattern.h"

#ifdef TOTEM_MOLLY

#include <cmath>
#include <cstdio>

#include "fx/chirp.h"
#include "fx/color.h"
#include "fx/rampage.h"
#include "os/Looks.h"
#include "patterns/PartyInfo.h"
#include "patterns/fastdraw.h"
#include "patterns/registry.h"
#include "patterns/shapes.h"
#include "platform/Platform.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr char kSaveKey[] = "meditate";
constexpr char kLengthKey[] = "medMin";
constexpr uint8_t kBellVolume = 140;  // of 255
constexpr float kPromptEvery = 45.0f;  // seconds
constexpr float kTeal = 0.48f;          // Molly likes teal
constexpr float kLilac = 0.78f;

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s, v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}

// Text with a soft dark edge, so it reads over the painting.
void label(M5Canvas& canvas, const char* text, float x, float y, uint16_t colour) {
  const int ix = static_cast<int>(x), iy = static_cast<int>(y);
  canvas.setTextColor(TFT_BLACK);
  for (int dy = -2; dy <= 2; dy += 2) {
    for (int dx = -2; dx <= 2; dx += 2) {
      if (dx != 0 || dy != 0) canvas.drawString(text, ix + dx, iy + dy);
    }
  }
  canvas.setTextColor(colour);
  canvas.drawString(text, ix, iy);
}

// Today as a day number, or -1 while the watch doesn't know the date.
int64_t today(const FrameInfo& frame) {
  if (frame.party == nullptr || !frame.party->timeKnown) return -1;
  const fx::LocalTime& t = frame.party->local;
  return fx::daysFromCivil(t.year, t.month, t.day);
}

// Her living art background, or the Moon if she chose a plain colour.
int pieceFor(const FrameInfo* frame) {
  if (frame == nullptr || frame->party == nullptr) return 0;
  const int b = frame->party->backdrop;
  if (b < 0 || b >= os::kBackdropCount) return 0;
  const int art = os::kBackdrops[b].art;
  return art >= 0 ? art : 0;
}

}  // namespace

void MollyMeditatePattern::load() {
  if (loaded_) return;
  loaded_ = true;
  char text[64];
  if (platform::loadText(kSaveKey, text, sizeof(text))) fx::parseMeditationLog(text, log_);
  const int m = platform::loadSetting(kLengthKey, 10);
  minutes_ = fx::meditationNextLength(m < 1 ? 1 : (m > fx::kMeditationMaxMinutes ? fx::kMeditationMaxMinutes : m), 0);
}

void MollyMeditatePattern::begin(int width, int height) {
  load();
  // Another show (or the menus' background) may have opened its own
  // painting in the memory the pieces share: open ours again.
  art_ = -1;
  (void)width;
  (void)height;
  // A sitting carries on if she looked at the menus; a finished one is put away.
  if (state_ == State::Done) state_ = State::Choosing;
  since_ = 0.0f;
  held_ = 0.0f;
  wasDown_ = true;
  holdUsed_ = true;
}

float MollyMeditatePattern::secondsLeft(uint32_t nowMs) const {
  if (state_ == State::Paused) return pausedLeft_;
  if (state_ != State::Running) return minutes_ * 60.0f;
  const int32_t ms = static_cast<int32_t>(endMs_ - nowMs);
  return ms > 0 ? ms * 0.001f : 0.0f;
}

void MollyMeditatePattern::start(uint32_t nowMs, bool bell) {
  (void)bell;
  state_ = State::Running;
  endMs_ = nowMs + static_cast<uint32_t>(minutes_) * 60000u;
  promptBase_ = static_cast<int>(nowMs / 977u);
  since_ = 0.0f;
  platform::saveSetting(kLengthKey, minutes_);
}

void MollyMeditatePattern::ring(bool end, const FrameInfo& frame) {
  if (frame.party == nullptr || !frame.party->meditationBell || frame.party->silent) return;
  if (!bellsMade_) {
    fx::renderBowl(startBell_, kStartBellSamples, 2.0f, 0.0f);
    fx::renderBowl(endBell_, kEndBellSamples, 4.0f, 1.0f);
    bellsMade_ = true;
  }
  if (end) {
    platform::playSound(endBell_, kEndBellSamples, fx::kChirpRate, kBellVolume);
  } else {
    platform::playSound(startBell_, kStartBellSamples, fx::kChirpRate, kBellVolume);
  }
}

void MollyMeditatePattern::finish(const FrameInfo& frame, bool early) {
  const float total = minutes_ * 60.0f;
  const float left = early ? secondsLeft(frame.timeMs) : 0.0f;
  satSeconds_ = static_cast<int>(total - left + 0.5f);
  counted_ = fx::meditationRecord(log_, today(frame), satSeconds_);
  if (counted_) {
    char text[64];
    fx::formatMeditationLog(log_, text, sizeof(text));
    platform::saveText(kSaveKey, text);
  }
  state_ = State::Done;
  since_ = 0.0f;
  ring(true, frame);
}

void MollyMeditatePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float dt = frame.dt < 0.1f ? frame.dt : 0.1f;
  const float t = frame.timeMs * 0.001f;
  since_ += dt;

  // The timer runs on the app's clock, so it kept going while she was away.
  if (state_ == State::Running && secondsLeft(frame.timeMs) <= 0.0f) finish(frame, false);

  // Touch: a tap (let go within half a second) chooses, starts or pauses;
  // a 2 second hold while sitting finishes and records it.
  const bool down = frame.touch.down;
  if (down && !wasDown_) {
    held_ = 0.0f;
    holdUsed_ = false;
  }
  if (down) {
    held_ += dt;
    touchX_ = frame.touch.x;  // the finger's place is not kept once it lifts
  }
  const bool sitting = state_ == State::Running || state_ == State::Paused;
  if (down && sitting && !holdUsed_ && held_ >= kHoldToFinish) {
    holdUsed_ = true;
    finish(frame, true);
  }
  if (!down && wasDown_ && !holdUsed_ && held_ < 0.5f) {
    const float x = touchX_ - cx;
    const bool middle = std::fabs(x) < R * 0.35f;
    switch (state_) {
      case State::Choosing:
        if (middle) {
          start(frame.timeMs, true);
          ring(false, frame);
        } else {
          minutes_ = fx::meditationNextLength(minutes_, x > 0 ? 1 : -1);
        }
        break;
      case State::Running:
        pausedLeft_ = secondsLeft(frame.timeMs);
        state_ = State::Paused;
        since_ = 0.0f;
        break;
      case State::Paused:
        endMs_ = frame.timeMs + static_cast<uint32_t>(pausedLeft_ * 1000.0f);
        state_ = State::Running;
        since_ = 0.0f;
        break;
      case State::Done:
        if (since_ > 1.0f) {
          state_ = State::Choosing;
          since_ = 0.0f;
        }
        break;
    }
  }
  wasDown_ = down;

  // The living art, glowing 60 times a minute.
  const int piece = pieceFor(&frame);
  Pattern* art = meditationArt(piece);
  if (art != nullptr) {
    if (art_ != piece) {
      art->begin(canvas.width(), canvas.height());
      art_ = piece;
    }
    art->render(canvas, frame);
  } else {
    canvas.fillScreen(TFT_BLACK);
  }

  const float total = minutes_ * 60.0f;
  const float left = secondsLeft(frame.timeMs);
  const float done = state_ == State::Choosing ? 0.0f : (state_ == State::Done ? 1.0f : 1.0f - left / total);

  // The ring round the edge: what's left of the time lit in teal, what's
  // gone faint. It breathes gently with the glow.
  if (state_ != State::Choosing) {
    constexpr int kTicks = 120;
    const float glow = 0.5f + 0.5f * std::cos(t * kTwoPi);
    // At the end the whole ring swells with light and slowly settles.
    const float swell = state_ == State::Done
                            ? std::exp(-since_ / 6.0f) * std::sin(std::fmin(since_, 1.5f) / 1.5f * kPi * 0.5f)
                            : 0.0f;
    for (int i = 0; i < kTicks; ++i) {
      const float u = static_cast<float>(i) / kTicks;
      const float a = -kPi * 0.5f + kTwoPi * u;
      const bool gone = u < done;
      const float r0 = R * 0.90f, r1 = R * 0.97f;
      fastdraw::wideLine(canvas, cx + r0 * std::cos(a), cy + r0 * std::sin(a), cx + r1 * std::cos(a), cy + r1 * std::sin(a),
                         2.5f,
                         state_ == State::Done ? hsv(kTeal + 0.3f * u, 0.5f - 0.3f * swell, 0.25f + 0.75f * swell)
                         : gone                ? hsv(kTeal, 0.4f, 0.16f)
                                               : hsv(kTeal + 0.3f * u, 0.55f, 0.62f + 0.18f * glow));
    }
  }

  // Holding to finish: a bright arc fills round the ring.
  if (down && sitting && !holdUsed_ && held_ > 0.3f) {
    const float k = (held_ - 0.3f) / (kHoldToFinish - 0.3f);
    const int n = static_cast<int>(90 * (k > 1.0f ? 1.0f : k));
    for (int i = 0; i < n; ++i) {
      const float a = -kPi * 0.5f + kTwoPi * i / 90.0f;
      fastdraw::circle(canvas, cx + R * 0.80f * std::cos(a), cy + R * 0.80f * std::sin(a), 4.0f, hsv(0.12f, 0.25f, 1.0f));
    }
  }

  // The end: a lotus opens over the painting.
  if (state_ == State::Done) {
    const float bloom = std::fmin(since_ / 3.0f, 1.0f);
    const float size = R * 0.30f;
    shapes::fillLotus(canvas, cx, cy - R * 0.08f, 10, size * (0.4f + 0.6f * bloom), t * 0.05f, hsv(0.92f, 0.45f, 0.80f));
    shapes::fillLotus(canvas, cx, cy - R * 0.08f, 10, size * (0.28f + 0.42f * bloom), t * 0.05f + kPi / 10,
                      hsv(0.95f, 0.30f, 0.95f));
  }

  drawText(canvas, frame, cx, cy, R, t);
}

void MollyMeditatePattern::drawText(M5Canvas& canvas, const FrameInfo& frame, float cx, float cy, float R, float t) {
  char text[40];
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);
  const int streak = fx::meditationStreak(log_, today(frame));
  const int minutesAll = fx::meditationMinutes(log_);
  const uint16_t soft = hsv(kLilac, 0.18f, 0.95f);
  const uint16_t teal = hsv(kTeal, 0.45f, 0.95f);

  if (state_ == State::Choosing) {
    canvas.setFont(&fonts::FreeSans12pt7b);
    label(canvas, "Meditate", cx, cy - R * 0.62f, teal);
    std::snprintf(text, sizeof(text), "%d", minutes_);
    canvas.setFont(&fonts::FreeSansBold24pt7b);
    canvas.setTextSize(1.8f);
    label(canvas, text, cx, cy - R * 0.10f, TFT_WHITE);
    canvas.setTextSize(1);
    canvas.setFont(&fonts::FreeSans12pt7b);
    label(canvas, minutes_ == 1 ? "minute" : "minutes", cx, cy + R * 0.17f, soft);
    canvas.setFont(&fonts::FreeSansBold18pt7b);
    label(canvas, "<", cx - R * 0.64f, cy - R * 0.05f, soft);
    label(canvas, ">", cx + R * 0.64f, cy - R * 0.05f, soft);
    canvas.setFont(&fonts::FreeSans9pt7b);
    label(canvas, "tap the middle to begin", cx, cy + R * 0.36f, soft);
    if (log_.sittings > 0) {
      if (streak > 0) {
        std::snprintf(text, sizeof(text), streak == 1 ? "%d day" : "%d days in a row", streak);
      } else {
        std::snprintf(text, sizeof(text), "welcome back");
      }
      label(canvas, text, cx, cy + R * 0.55f, teal);
      std::snprintf(text, sizeof(text), "%d min in all", minutesAll);
      label(canvas, text, cx, cy + R * 0.68f, soft);
    }
    return;
  }

  if (state_ == State::Done) {
    canvas.setFont(&fonts::FreeSansBold18pt7b);
    label(canvas, "Namaste", cx, cy + R * 0.34f, TFT_WHITE);
    canvas.setFont(&fonts::FreeSans9pt7b);
    if (counted_) {
      const int m = satSeconds_ / 60;
      if (m >= 1) {
        std::snprintf(text, sizeof(text), "%d min sat", m);
      } else {
        std::snprintf(text, sizeof(text), "%d sec sat", satSeconds_);
      }
      label(canvas, text, cx, cy + R * 0.52f, soft);
      if (streak > 0) {
        if (streak == 1) {
          std::snprintf(text, sizeof(text), "a new streak begins");
        } else {
          std::snprintf(text, sizeof(text), "%d days in a row", streak);
        }
        label(canvas, text, cx, cy + R * 0.64f, teal);
      }
    } else {
      label(canvas, "too short to count", cx, cy + R * 0.52f, soft);
    }
    return;
  }

  // Sitting: the time left, and a prompt that fades in and out.
  const float left = secondsLeft(frame.timeMs);
  const int secs = static_cast<int>(std::ceil(left));
  std::snprintf(text, sizeof(text), "%d:%02d", secs / 60, secs % 60);
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  label(canvas, text, cx, cy - R * 0.02f, hsv(kLilac, 0.15f, 0.92f));

  canvas.setFont(&fonts::FreeSans12pt7b);
  if (state_ == State::Paused) {
    label(canvas, "paused", cx, cy + R * 0.40f, soft);
    canvas.setFont(&fonts::FreeSans9pt7b);
    label(canvas, "tap to go on, hold to finish", cx, cy + R * 0.56f, soft);
    return;
  }
  const float sat = minutes_ * 60.0f - left;
  if (sat < 6.0f) {
    canvas.setFont(&fonts::FreeSans9pt7b);
    label(canvas, "tap to pause, hold to finish", cx, cy + R * 0.56f, hsv(kLilac, 0.15f, 0.8f * (1.0f - sat / 6.0f)));
    return;
  }
  const int n = static_cast<int>((sat - 6.0f) / kPromptEvery);
  const float into = std::fmod(sat - 6.0f, kPromptEvery);
  const float fade = std::fmin(std::fmin(into / 3.0f, (kPromptEvery - into) / 3.0f), 1.0f);
  (void)t;
  if (fade > 0.02f) {
    canvas.setTextColor(hsv(kLilac, 0.18f, 0.95f * fade));
    canvas.drawString(fx::meditationPrompt(promptBase_ + n), static_cast<int>(cx), static_cast<int>(cy + R * 0.48f));
  }
}

#endif  // TOTEM_MOLLY
