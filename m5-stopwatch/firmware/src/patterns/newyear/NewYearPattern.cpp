#include "patterns/newyear/NewYearPattern.h"

#include "app/Version.h"

#include <cmath>
#include <cstdio>

#include "fx/newyear.h"
#include "patterns/PartyInfo.h"
#include "patterns/newyear/NewYearDraw.h"
#include "patterns/newyear/NewYearScenes.h"
#include "patterns/rampage/xmas.h"

using namespace xmas;

namespace {
constexpr float kPracticeLead = 13.0f;   // seconds of countdown in a practice run
constexpr float kPracticeCheer = 26.0f;  // then this long celebrating
}  // namespace

void NewYearPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  time_ = 0.0f;
  practice_ = -1.0f;
}

void NewYearPattern::render(M5Canvas& c, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  time_ += frame.dt;
  const float pulse = beat_.pulse();
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const PartyInfo* party = frame.party;
  const bool known = party != nullptr && party->timeKnown;
  const int year = known ? party->newYearYear : 2027;

  // A tap starts a practice run, or stops one.
  if (touches_.tap()) practice_ = practice_ < 0.0f ? 0.0f : -1.0f;
  if (practice_ >= 0.0f) {
    practice_ += frame.dt;
    if (practice_ < kPracticeLead) {
      const float left = kPracticeLead - practice_;
      const int whole = static_cast<int>(std::ceil(left));
      if (whole <= 10) {
        newyear::drawFinalCount(c, whole, 1.0f - (left - (whole - 1)), year, pulse);
      } else {
        drawCountdown(c, frame, whole, year, pulse);
      }
      word(c, "PRACTICE", cx, cy - R * 0.62f, 1.0f, white(0.5f), &fonts::FreeSansBold9pt7b);
    } else if (practice_ < kPracticeLead + kPracticeCheer) {
      newyear::drawCheer(c, practice_ - kPracticeLead, year, pulse);
    } else {
      practice_ = -1.0f;
    }
    if (practice_ >= 0.0f) return;
  }

  if (!known) {
    c.fillScreen(TFT_BLACK);
    loudWord(c, "NEW YEAR'S EVE", cx, cy - R * 0.3f, 0.6f * R / 233.0f, gold(), TFT_BLACK);
    word(c, "The " PUCK_WORD " doesn't know the time.", cx, cy + R * 0.05f, 1.0f, white(0.8f), &fonts::FreeSans9pt7b);
    word(c, "Open the phone page once to set it.", cx, cy + R * 0.18f, 1.0f, white(0.8f), &fonts::FreeSans9pt7b);
    word(c, "Tap to practise", cx, cy + R * 0.6f, 1.0f, white(0.5f), &fonts::FreeSans9pt7b);
    return;
  }

  const fx::NewYearStatus s = fx::newYearStatus(party->localSeconds);
  if (s.phase == fx::NewYearStatus::Phase::Celebrating) {
    newyear::drawCheer(c, static_cast<float>(s.sinceMidnight) + party->newYearFrac, s.year, pulse);
  } else if (s.secondsLeft <= 10) {
    newyear::drawFinalCount(c, static_cast<int>(s.secondsLeft), party->newYearFrac, s.year, pulse);
  } else {
    drawCountdown(c, frame, s.secondsLeft, s.year, pulse);
  }
}

// Hours, minutes and seconds to go, big, with a ring of sixty lights for the
// minute running out and sparkles on the beat. The last minute is just the
// seconds, getting hotter.
void NewYearPattern::drawCountdown(M5Canvas& c, const FrameInfo& frame, int64_t left, int year, float pulse) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  c.fillScreen(TFT_BLACK);
  // Update 72: ChatGPT's midnight clock, dimmed, behind the time.
  nyscene::drawStill(c, nyscene::kClock, time_, pulse, 0.3f);
  const int sec = static_cast<int>(left % 60);
  const float heat = left < 60 ? (60 - left) / 60.0f : 0.0f;
  for (int i = 0; i < 60; ++i) {
    const float a = kTwoPi * i / 60.0f - kTwoPi / 4.0f;
    const bool on = i < (sec == 0 ? 60 : sec);
    const float sparkle = on && rnd(i + beat_.count() * 61) > 0.8f ? pulse : 0.0f;
    c.fillCircle(px(cx + R * 0.86f * std::cos(a)), px(cy + R * 0.86f * std::sin(a)), on ? 3 + px(3.0f * sparkle) : 1,
                 on ? hsv(0.13f - 0.13f * heat + 0.5f * sparkle, 0.8f - 0.6f * sparkle, 0.55f + 0.45f * pulse)
                    : white(0.15f));
  }
  char text[24];
  std::snprintf(text, sizeof(text), "%d", year);
  loudWord(c, "COUNTDOWN TO", cx, cy - R * 0.5f, 0.5f * R / 233.0f, white(0.85f), TFT_BLACK);
  loudWord(c, text, cx, cy - R * 0.3f, (0.95f + 0.08f * pulse) * R / 233.0f, gold(), hsv(0.08f, 0.9f, 0.3f));
  fx::formatNewYear(left, text, sizeof(text));
  c.setFont(&fonts::FreeSansBold24pt7b);
  c.setTextSize(1);
  const float wide = static_cast<float>(c.textWidth(text));
  float scale = R * 1.45f / (wide > 1.0f ? wide : 1.0f);
  if (scale > (left < 60 ? 3.0f : 1.6f) * R / 233.0f) scale = (left < 60 ? 3.0f : 1.6f) * R / 233.0f;
  loudWord(c, text, cx, cy + R * (left < 60 ? 0.12f : 0.06f), scale * (1.0f + 0.05f * pulse),
           hsv(0.55f - 0.55f * heat, 0.35f + 0.5f * heat, 1.0f), TFT_BLACK);
  if (frame.party != nullptr) {
    const fx::LocalTime& t = frame.party->local;
    if (frame.party->clock24) {
      std::snprintf(text, sizeof(text), "Now %02d:%02d:%02d", t.hour, t.minute, t.second);
    } else {
      std::snprintf(text, sizeof(text), "Now %d:%02d:%02d %s", t.hour % 12 == 0 ? 12 : t.hour % 12, t.minute, t.second,
                    t.hour < 12 ? "AM" : "PM");
    }
    if (left >= 60) word(c, text, cx, cy + R * 0.38f, 1.0f, white(0.6f), &fonts::FreeSans9pt7b);
  }
  word(c, "Tap to practise", cx, cy + R * 0.6f, 1.0f, white(0.4f), &fonts::FreeSans9pt7b);
}
