#include "patterns/TimersPattern.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr int kRows = 4;
constexpr float kDialMinutes = 120.0f;  // once round the dial

// Where a number of minutes sits round the dial: 0 at the top, clockwise.
float angleOf(float minutes) { return -kPi * 0.5f + kTwoPi * std::fmod(minutes, kDialMinutes) / kDialMinutes; }

void label(int minutes, char* out, size_t size) {
  if (minutes < 60) {
    std::snprintf(out, size, "%d", minutes);
  } else {
    std::snprintf(out, size, minutes % 60 == 0 ? "%dh" : "%d:%02d", minutes / 60, minutes % 60);
  }
}

}  // namespace

void TimersPattern::begin(int width, int height) {
  width_ = width;
  height_ = height;
  beat_.reset();
  touches_.reset();
  touches_.longPressIsTap = false;  // a hold does something here (update 56)
  state_ = State::List;
  page_ = 0;
}

void TimersPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse();
  if (state_ == State::Name) {
    nameEdit_.update(frame.dt, frame.touch);
    if (frame.button == -1) {
      state_ = State::List;
    } else if (frame.button == 1) {
      std::snprintf(name_, sizeof(name_), "%.10s", nameEdit_.text());
      if (name_[0] == '\0') std::snprintf(name_, sizeof(name_), "Timer %d", frame.party->timers->count() + 1);
      state_ = State::Time;
      minutes_ = 60.0f;
      touches_.reset();
    }
    nameEdit_.render(canvas);
    os::text(canvas, &fonts::FreeSansBold9pt7b, os::hsv(0.12f, 0.8f, 1.0f), "TIMER NAME", canvas.width() * 0.5f,
             canvas.height() * 0.08f);
    return;
  }
  touches_.update(frame.dt, frame.touch);
  if (state_ == State::Time) {
    renderTime(canvas, frame, pulse);
  } else {
    renderList(canvas, frame, pulse);
  }
}

void TimersPattern::renderList(M5Canvas& canvas, const FrameInfo& frame, float pulse) {
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  fx::TimerList& timers = *party.timers;
  int order[fx::TimerList::kMax];
  timers.order(order);
  const int pages = (timers.count() + kRows - 1) / kRows;
  if (page_ >= pages) page_ = 0;
  const float top = cy - R * 0.38f, rowH = R * 0.24f;

  // Which row a touch is on, or -1.
  auto rowAt = [&](int y) {
    const int r = static_cast<int>(std::floor((y - (top - rowH / 2)) / rowH));
    const int i = page_ * kRows + r;
    return r >= 0 && r < kRows && i < timers.count() ? order[i] : -1;
  };
  if (touches_.hold()) {
    const int i = rowAt(touches_.y());
    if (i >= 0) {
      timers.remove(i);
      party.timersChanged = true;
    }
  } else if (touches_.tap()) {
    const int i = rowAt(touches_.y());
    if (touches_.y() > cy + R * 0.58f) {
      if (timers.count() < fx::TimerList::kMax) {
        nameEdit_.open(width_, height_);
        state_ = State::Name;
      }
    } else if (touches_.y() < top - rowH * 0.6f && pages > 1) {
      page_ = (page_ + 1) % pages;
    } else if (i >= 0) {
      if (timers.timer(i).done) {
        timers.remove(i);
      } else {
        timers.togglePause(i);
      }
      party.timersChanged = true;
    }
  }

  canvas.fillScreen(TFT_BLACK);
  char line[32];
  if (pages > 1) {
    std::snprintf(line, sizeof(line), "Timers  %d/%d", page_ + 1, pages);
  } else {
    std::snprintf(line, sizeof(line), "Timers");
  }
  os::text(canvas, &fonts::FreeSansBold18pt7b, TFT_WHITE, line, cx, cy - R * 0.66f);
  if (timers.count() == 0) {
    os::text(canvas, &fonts::FreeSans12pt7b, os::hsv(0.0f, 0.0f, 0.7f), "No timers yet", cx, cy - R * 0.1f);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.55f), "Tap + to add one", cx, cy + R * 0.08f);
  }
  const float t = frame.timeMs * 0.001f;
  for (int r = 0; r < kRows; ++r) {
    const int k = page_ * kRows + r;
    if (k >= timers.count()) break;
    const fx::Timer& tm = timers.timer(order[k]);
    const float y = top + r * rowH;
    const float w = R * 1.5f, h = rowH * 0.84f;
    const float hue = 0.12f + 0.08f * r;
    const bool flash = tm.done && std::fmod(t, 0.6f) < 0.3f;
    // A bar across the row empties as the time runs out.
    const float left = tm.total > 0 ? tm.left / tm.total : 0.0f;
    canvas.fillRoundRect(static_cast<int>(cx - w / 2), static_cast<int>(y - h / 2), static_cast<int>(w),
                         static_cast<int>(h), static_cast<int>(h / 2),
                         flash ? os::hsv(0.0f, 0.9f, 0.9f) : os::hsv(hue, 0.5f, 0.16f));
    if (!tm.done && left > 0.0f) {
      canvas.fillRoundRect(static_cast<int>(cx - w / 2), static_cast<int>(y - h / 2), static_cast<int>(w * left),
                           static_cast<int>(h), static_cast<int>(h / 2),
                           os::hsv(hue, 0.8f, (tm.running ? 0.40f : 0.22f) + 0.12f * pulse));
    }
    os::text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, tm.name, cx - w / 2 + h * 0.5f, y,
             textdatum_t::middle_left);
    if (tm.done) {
      std::snprintf(line, sizeof(line), "DONE");
    } else {
      fx::formatDuration(static_cast<int>(std::ceil(tm.left)), line, sizeof(line));
      if (!tm.running) std::strncat(line, " II", sizeof(line) - std::strlen(line) - 1);
    }
    os::text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, line, cx + w / 2 - h * 0.5f, y,
             textdatum_t::middle_right);
  }
  if (timers.count() > 0) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.5f), "tap: pause   hold: delete", cx,
             cy + R * 0.52f);
  }
  if (timers.count() < fx::TimerList::kMax) {
    os::pill(canvas, cx, cy + R * 0.74f, R * 0.36f, R * 0.2f, os::hsv(0.12f, 0.9f, 0.6f + 0.3f * pulse), TFT_BLACK,
             "+", &fonts::FreeSansBold18pt7b);
  }
}

void TimersPattern::renderTime(M5Canvas& canvas, const FrameInfo& frame, float pulse) {
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const TouchInfo& touch = frame.touch;

  // Turning the dial: the finger near the edge, going round.
  const float dx = touch.x - cx, dy = touch.y - cy;
  const float dist = std::sqrt(dx * dx + dy * dy);
  if (touch.down && dist > R * 0.55f) {
    const float a = std::atan2(dy, dx);
    if (turning_) {
      float d = a - lastAngle_;
      if (d > kPi) d -= kTwoPi;
      if (d < -kPi) d += kTwoPi;
      minutes_ += d / kTwoPi * kDialMinutes;
      if (minutes_ < 1.0f) minutes_ = 1.0f;
      if (minutes_ > fx::kTimerMaxMinutes) minutes_ = fx::kTimerMaxMinutes;
    } else {
      // A finger landing on one of the times picks it.
      for (int i = 0; i < fx::kTimerPresetCount; ++i) {
        const int m = fx::kTimerPresets[i];
        const float pa = angleOf(static_cast<float>(m));
        const float px = cx + R * 0.80f * std::cos(pa), py = cy + R * 0.80f * std::sin(pa);
        if ((touch.x - px) * (touch.x - px) + (touch.y - py) * (touch.y - py) < R * R * 0.012f) {
          minutes_ = static_cast<float>(m);
        }
      }
    }
    turning_ = true;
    lastAngle_ = a;
  } else if (!touch.down && turning_) {
    turning_ = false;
    // Let go near one of the times: it snaps to it.
    for (int m : fx::kTimerPresets) {
      if (std::fabs(minutes_ - m) < 2.0f) minutes_ = static_cast<float>(m);
    }
    minutes_ = std::round(minutes_);
  }
  bool start = frame.button == 1;
  if (touches_.tap() && dist < R * 0.55f && touches_.y() > cy + R * 0.12f) start = true;
  if (frame.button == -1) {
    state_ = State::List;
    return;
  }
  if (start) {
    party.timers->add(name_, static_cast<int>(std::round(minutes_)) * 60);
    party.timersChanged = true;
    state_ = State::List;
  }

  canvas.fillScreen(TFT_BLACK);
  // The dial: the time so far lit round the edge, laps stacked inward.
  const float full = minutes_ / kDialMinutes;
  const int laps = static_cast<int>(full);
  const float a1 = 360.0f * (full - laps);
  canvas.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.94f), static_cast<int>(R * 0.66f),
                 0, 360, os::hsv(0.12f, 0.4f, laps > 0 ? 0.45f : 0.14f));
  if (a1 > 0.5f) {
    canvas.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.94f),
                   static_cast<int>(R * 0.66f), 270.0f, 270.0f + a1, os::hsv(0.10f, 0.9f, 0.75f + 0.25f * pulse));
  }
  char text[16];
  for (int m : fx::kTimerPresets) {
    const float pa = angleOf(static_cast<float>(m));
    const bool on = std::fabs(minutes_ - m) < 0.5f;
    fastdraw::circle(canvas, cx + R * 0.80f * std::cos(pa), cy + R * 0.80f * std::sin(pa), R * 0.085f,
                            on ? TFT_WHITE : os::hsv(0.12f, 0.6f, 0.22f));
    label(m, text, sizeof(text));
    os::text(canvas, &fonts::FreeSansBold9pt7b, on ? TFT_BLACK : TFT_WHITE, text, cx + R * 0.80f * std::cos(pa),
             cy + R * 0.80f * std::sin(pa));
  }
  // A knob where the finger turns it.
  const float ka = angleOf(minutes_);
  fastdraw::circle(canvas, cx + R * 0.66f * std::cos(ka), cy + R * 0.66f * std::sin(ka), R * 0.05f, TFT_WHITE);

  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.12f, 0.7f, 1.0f), name_, cx, cy - R * 0.30f);
  const int whole = static_cast<int>(std::round(minutes_));
  std::snprintf(text, sizeof(text), "%d:%02d", whole / 60, whole % 60);
  os::text(canvas, &fonts::FreeSansBold24pt7b, TFT_WHITE, text, cx, cy - R * 0.06f);
  os::pill(canvas, cx, cy + R * 0.28f, R * 0.56f, R * 0.18f, os::hsv(0.33f, 0.8f, 0.55f + 0.3f * pulse), TFT_WHITE,
           "START");
}
