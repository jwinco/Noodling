#include "patterns/BounceSeshPattern.h"

#include <cmath>
#include <cstdio>

#include "fx/party.h"
#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr float kHue = 0.90f;  // hot pink
constexpr int kRows = 3;

void dateOf(int64_t start, char* out, size_t size) {
  if (start <= 0) {
    std::snprintf(out, size, "(no date)");
    return;
  }
  const fx::LocalTime t = fx::localTimeOf(start);
  std::snprintf(out, size, "%.3s %s %d  %d:%02d", fx::weekdayName(t.weekday), fx::monthName(t.month), t.day, t.hour,
                t.minute);
}

void yellowFace(M5Canvas& c, float x, float y, float r) {
  fastdraw::circle(c, x, y, r, os::hsv(0.14f, 0.9f, 1.0f));
  fastdraw::circle(c, x - r * 0.35f, y - r * 0.25f, r * 0.13f, TFT_BLACK);
  fastdraw::circle(c, x + r * 0.35f, y - r * 0.25f, r * 0.13f, TFT_BLACK);
}

}  // namespace

void BounceSeshPattern::drawEmoji(M5Canvas& c, int emoji, float x, float y, float r) {
  switch (emoji) {
    case 0: {  // heart
      const uint16_t red = os::hsv(0.98f, 0.9f, 1.0f);
      fastdraw::circle(c, x - r * 0.45f, y - r * 0.25f, r * 0.5f, red);
      fastdraw::circle(c, x + r * 0.45f, y - r * 0.25f, r * 0.5f, red);
      c.fillTriangle(static_cast<int>(x - r * 0.93f), static_cast<int>(y - r * 0.1f), static_cast<int>(x + r * 0.93f),
                     static_cast<int>(y - r * 0.1f), static_cast<int>(x), static_cast<int>(y + r * 0.9f), red);
      break;
    }
    case 1: {  // fire
      shapes::fillPetal(c, x, y + r * 0.9f, -kPi * 0.5f, r * 1.8f, r * 1.3f, os::hsv(0.04f, 1.0f, 1.0f), 0.8f, 0.8f);
      shapes::fillPetal(c, x, y + r * 0.9f, -kPi * 0.5f, r * 1.1f, r * 0.7f, os::hsv(0.13f, 1.0f, 1.0f), 0.8f, 0.8f);
      break;
    }
    case 2: {  // star
      const uint16_t gold = os::hsv(0.14f, 0.9f, 1.0f);
      for (int i = 0; i < 5; ++i) {
        const float a = -kPi * 0.5f + kTwoPi * i / 5;
        c.fillTriangle(static_cast<int>(x + r * std::cos(a)), static_cast<int>(y + r * std::sin(a)),
                       static_cast<int>(x + r * 0.4f * std::cos(a + 1.257f)),
                       static_cast<int>(y + r * 0.4f * std::sin(a + 1.257f)),
                       static_cast<int>(x + r * 0.4f * std::cos(a - 1.257f)),
                       static_cast<int>(y + r * 0.4f * std::sin(a - 1.257f)), gold);
      }
      fastdraw::circle(c, x, y, r * 0.42f, gold);
      break;
    }
    case 3:  // laugh
      yellowFace(c, x, y, r);
      c.fillArc(static_cast<int>(x), static_cast<int>(y + r * 0.05f), static_cast<int>(r * 0.6f), 0, 0, 180,
                TFT_BLACK);
      break;
    case 4:  // wow
      yellowFace(c, x, y, r);
      fastdraw::circle(c, x, y + r * 0.4f, r * 0.24f, TFT_BLACK);
      break;
    case 5: {  // sweat drop
      const uint16_t blue = os::hsv(0.57f, 0.8f, 1.0f);
      fastdraw::circle(c, x, y + r * 0.3f, r * 0.6f, blue);
      c.fillTriangle(static_cast<int>(x - r * 0.57f), static_cast<int>(y + r * 0.15f), static_cast<int>(x + r * 0.57f),
                     static_cast<int>(y + r * 0.15f), static_cast<int>(x), static_cast<int>(y - r), blue);
      break;
    }
    case 6: {  // crown
      const uint16_t gold = os::hsv(0.12f, 0.9f, 1.0f);
      c.fillRect(static_cast<int>(x - r * 0.8f), static_cast<int>(y + r * 0.1f), static_cast<int>(r * 1.6f),
                 static_cast<int>(r * 0.5f), gold);
      for (int i = 0; i < 3; ++i) {
        const float px = x - r * 0.8f + r * 0.8f * i;
        c.fillTriangle(static_cast<int>(px - r * 0.35f), static_cast<int>(y + r * 0.15f),
                       static_cast<int>(px + r * 0.35f), static_cast<int>(y + r * 0.15f), static_cast<int>(px),
                       static_cast<int>(y - r * 0.7f), gold);
        fastdraw::circle(c, px, y - r * 0.7f, r * 0.13f, gold);
      }
      break;
    }
    case 7:  // 100
      os::text(c, &fonts::FreeSansBold12pt7b, os::hsv(0.99f, 0.9f, 1.0f), "100", x, y - r * 0.1f);
      c.fillRect(static_cast<int>(x - r * 0.9f), static_cast<int>(y + r * 0.45f), static_cast<int>(r * 1.8f),
                 static_cast<int>(r * 0.12f), os::hsv(0.99f, 0.9f, 1.0f));
      break;
    default:
      break;
  }
}

void BounceSeshPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  touches_.longPressIsTap = false;  // a hold does something here (update 56)
  if (state_ != State::Live) state_ = State::Ready;
  page_ = 0;
}

void BounceSeshPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.holdTime = state_ == State::Live ? 1.0f : 0.8f;
  touches_.update(frame.dt, frame.touch);
  const float pulse = beat_.pulse();
  if (frame.party == nullptr || frame.party->bounces == nullptr) return;
  switch (state_) {
    case State::Ready: renderReady(canvas, frame, pulse); break;
    case State::Live: renderLive(canvas, frame, pulse); break;
    case State::Summary: renderSummary(canvas, frame, pulse); break;
    case State::History: renderHistory(canvas, frame, pulse); break;
  }
}

void BounceSeshPattern::renderReady(M5Canvas& c, const FrameInfo& f, float pulse) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const fx::BounceLog& log = *f.party->bounces;
  if (touches_.tap()) {
    if (os::inside({true, touches_.x(), touches_.y()}, cx, cy + R * 0.08f, R * 0.9f, R * 0.32f)) {
      counter_.reset();
      start_ = f.party->timeKnown ? f.party->localSeconds : 0;
      flash_ = 0.0f;
      state_ = State::Live;
    } else if (log.count() > 0 && touches_.y() > cy + R * 0.5f) {
      page_ = 0;
      state_ = State::History;
    }
  }
  c.fillScreen(os::hsv(kHue, 0.8f, 0.05f * pulse));
  c.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.99f),
            static_cast<int>(R * (0.94f - 0.03f * pulse)), 0, 360, os::hsv(kHue, 0.9f, 0.45f + 0.4f * pulse));
  os::text(c, &fonts::FreeSansBold18pt7b, TFT_WHITE, "BOUNCE", cx, cy - R * 0.56f);
  os::text(c, &fonts::FreeSansBold18pt7b, os::hsv(kHue, 0.7f, 1.0f), "SESH", cx, cy - R * 0.34f);
  os::pill(c, cx, cy + R * 0.08f, R * 0.9f, R * 0.32f, os::hsv(kHue, 0.9f, 0.7f + 0.3f * pulse), TFT_WHITE, "START",
           &fonts::FreeSansBold18pt7b);
  char line[48];
  if (log.count() > 0) {
    std::snprintf(line, sizeof(line), "%d sesh  -  best %d/10  -  %d total", log.count(), log.bestRating(),
                  log.totalCount());
    os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.75f), line, cx, cy + R * 0.40f);
    os::pill(c, cx, cy + R * 0.66f, R * 0.66f, R * 0.2f, os::hsv(kHue, 0.4f, 0.3f), TFT_WHITE, "History",
             &fonts::FreeSansBold9pt7b);
  } else {
    os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.75f), "No sessions yet", cx, cy + R * 0.44f);
  }
}

void BounceSeshPattern::renderLive(M5Canvas& c, const FrameInfo& f, float pulse) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  counter_.update(f.dt, f.gravity);
  if (counter_.bounced()) flash_ = 1.0f;
  flash_ = flash_ > 0.0f ? flash_ - f.dt * 5.0f : 0.0f;
  if (touches_.hold() || f.button != 0) {
    fx::BounceSession s = fx::finishSession(counter_, start_);
    if (s.count > 0) {
      f.party->bounces->add(s);
      f.party->bounceAdded = true;
      viewing_ = 0;
      back_ = State::Ready;
      state_ = State::Summary;
    } else {
      state_ = State::Ready;
    }
    return;
  }
  const float live = counter_.liveIntensity() / 10.0f;
  const float hue = kHue - 0.1f + 0.15f * live;
  c.fillScreen(os::hsv(hue, 0.9f, 0.10f * flash_ + 0.04f * pulse));
  // The ring fills with the live intensity and flashes on each bounce.
  c.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.98f), static_cast<int>(R * 0.86f),
            0, 360, os::hsv(hue, 0.5f, 0.15f));
  if (live > 0.01f) {
    c.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * (0.98f + 0.02f * flash_)),
              static_cast<int>(R * (0.86f - 0.04f * flash_)), 270.0f, 270.0f + 360.0f * live,
              os::hsv(hue, 0.9f - 0.5f * flash_, 0.7f + 0.3f * flash_));
  }
  char line[32];
  std::snprintf(line, sizeof(line), "%d", counter_.count());
  c.setFont(&fonts::FreeSansBold24pt7b);
  c.setTextSize(1.6f + 0.15f * flash_);
  c.setTextDatum(textdatum_t::middle_center);
  c.setTextColor(TFT_WHITE);
  c.drawString(line, static_cast<int>(cx), static_cast<int>(cy - R * 0.12f));
  c.setTextSize(1);
  fx::formatDuration(static_cast<int>(counter_.seconds()), line, sizeof(line));
  os::text(c, &fonts::FreeSansBold12pt7b, os::hsv(hue, 0.3f, 1.0f), line, cx, cy + R * 0.22f);
  std::snprintf(line, sizeof(line), counter_.paused() ? "paused" : "%d / min", static_cast<int>(counter_.pace()));
  os::text(c, &fonts::FreeSans12pt7b, os::hsv(0.0f, 0.0f, 0.8f), line, cx, cy + R * 0.40f);
  os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.5f), "hold to stop", cx, cy + R * 0.62f);
  const float h = touches_.holding();
  if (h > 0.0f) {
    c.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.84f), static_cast<int>(R * 0.80f),
              270.0f, 270.0f + 360.0f * h, TFT_WHITE);
  }
}

void BounceSeshPattern::renderSummary(M5Canvas& c, const FrameInfo& f, float pulse) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  fx::BounceLog& log = *f.party->bounces;
  if (viewing_ >= log.count()) {
    state_ = State::Ready;
    return;
  }
  fx::BounceSession& s = log.session(viewing_);
  const float rowY = cy + R * 0.40f, step = R * 0.2f;
  if (touches_.tap()) {
    if (std::fabs(touches_.y() - rowY) < step * 0.6f) {
      const int i = static_cast<int>(std::floor((touches_.x() - (cx - step * 4.0f)) / step));
      if (i >= 0 && i < fx::kBounceEmojiCount) {
        s.emoji = s.emoji == i ? -1 : i;
        f.party->bounceSaved = viewing_;
      }
    } else if (touches_.y() > cy + R * 0.55f) {
      state_ = back_;
    }
  }
  if (f.button != 0) state_ = back_;

  const float hue = 0.62f + 0.03f * s.rating;
  c.fillScreen(os::hsv(hue, 0.8f, 0.04f * pulse));
  char line[48];
  dateOf(s.start, line, sizeof(line));
  os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.6f), line, cx, cy - R * 0.74f);
  std::snprintf(line, sizeof(line), "%d/10", s.rating);
  c.setFont(&fonts::FreeSansBold24pt7b);
  c.setTextSize(1.0f + 0.08f * pulse);
  c.setTextDatum(textdatum_t::middle_center);
  c.setTextColor(os::hsv(hue, 0.5f, 1.0f));
  c.drawString(line, static_cast<int>(cx), static_cast<int>(cy - R * 0.50f));
  c.setTextSize(1);
  os::text(c, &fonts::FreeSansBold12pt7b, TFT_WHITE, fx::ratingWord(s.rating), cx, cy - R * 0.28f);
  char time[16];
  fx::formatDuration(s.seconds, time, sizeof(time));
  std::snprintf(line, sizeof(line), "%d bounces in %s", s.count, time);
  os::text(c, &fonts::FreeSans9pt7b, TFT_WHITE, line, cx, cy - R * 0.10f);
  std::snprintf(line, sizeof(line), "pace %d/min, top %d", s.averagePace, s.topPace);
  os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.8f), line, cx, cy + R * 0.02f);
  std::snprintf(line, sizeof(line), "power %d  rhythm %d  run %ds", s.intensity, s.rhythm, s.longestRun);
  os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.8f), line, cx, cy + R * 0.14f);
  if (s.comment[0] != '\0') {
    os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.14f, 0.5f, 1.0f), s.comment, cx, cy + R * 0.26f);
  }
  for (int i = 0; i < fx::kBounceEmojiCount; ++i) {
    const float x = cx - step * 3.5f + step * i;
    if (s.emoji == i) fastdraw::circle(c, x, rowY, step * 0.52f, os::hsv(hue, 0.5f, 0.45f + 0.3f * pulse));
    drawEmoji(c, i, x, rowY, step * 0.36f);
  }
  os::pill(c, cx, cy + R * 0.68f, R * 0.5f, R * 0.18f, os::hsv(hue, 0.5f, 0.4f), TFT_WHITE, "Done",
           &fonts::FreeSansBold9pt7b);
}

void BounceSeshPattern::renderHistory(M5Canvas& c, const FrameInfo& f, float pulse) {
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const fx::BounceLog& log = *f.party->bounces;
  const int pages = (log.count() + kRows - 1) / kRows;
  if (page_ >= pages) page_ = 0;
  const float top = cy - R * 0.30f, rowH = R * 0.30f;
  if (f.button == -1) {
    state_ = State::Ready;
    return;
  }
  if (f.button == 1 && pages > 1) page_ = (page_ + 1) % pages;
  if (touches_.tap()) {
    const int r = static_cast<int>(std::floor((touches_.y() - (top - rowH / 2)) / rowH));
    const int i = page_ * kRows + r;
    if (touches_.y() < top - rowH * 0.5f) {
      if (pages > 1) page_ = (page_ + 1) % pages;
    } else if (r >= 0 && r < kRows && i < log.count()) {
      viewing_ = i;
      back_ = State::History;
      state_ = State::Summary;
      return;
    } else if (touches_.y() > cy + R * 0.6f) {
      state_ = State::Ready;
      return;
    }
  }
  c.fillScreen(os::hsv(kHue, 0.8f, 0.03f * pulse));
  char line[48];
  std::snprintf(line, sizeof(line), pages > 1 ? "History  %d/%d" : "History", page_ + 1, pages);
  os::text(c, &fonts::FreeSansBold12pt7b, TFT_WHITE, line, cx, cy - R * 0.62f);
  for (int r = 0; r < kRows; ++r) {
    const int i = page_ * kRows + r;
    if (i >= log.count()) break;
    const fx::BounceSession& s = log.session(i);
    const float y = top + r * rowH;
    const float w = R * 1.6f, h = rowH * 0.86f;
    c.fillRoundRect(static_cast<int>(cx - w / 2), static_cast<int>(y - h / 2), static_cast<int>(w),
                    static_cast<int>(h), static_cast<int>(h * 0.3f),
                    os::hsv(0.62f + 0.03f * s.rating, 0.6f, 0.22f + 0.06f * pulse));
    dateOf(s.start, line, sizeof(line));
    os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.75f), line, cx - w / 2 + h * 0.3f, y - h * 0.2f,
             textdatum_t::middle_left);
    char time[16];
    fx::formatDuration(s.seconds, time, sizeof(time));
    std::snprintf(line, sizeof(line), "%d/10  %d in %s", s.rating, s.count, time);
    os::text(c, &fonts::FreeSansBold9pt7b, TFT_WHITE, line, cx - w / 2 + h * 0.3f, y + h * 0.22f,
             textdatum_t::middle_left);
    if (s.emoji >= 0) drawEmoji(c, s.emoji, cx + w / 2 - h * 0.45f, y, h * 0.3f);
  }
  os::pill(c, cx, cy + R * 0.74f, R * 0.5f, R * 0.18f, os::hsv(kHue, 0.4f, 0.3f), TFT_WHITE, "Back",
           &fonts::FreeSansBold9pt7b);
}
