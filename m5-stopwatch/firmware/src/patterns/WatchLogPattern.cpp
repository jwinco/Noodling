#include "app/Version.h"
#include "patterns/WatchLogPattern.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "os/AppKit.h"
#include "fx/slow.h"
#include "platform/Platform.h"

namespace {
constexpr float kRowPx = 21.0f;
constexpr int kRowChars = 34;  // fits the middle of the round screen in FreeSans9pt
}  // namespace

void WatchLogPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  page_ = startPage_;
  startPage_ = 0;
  scroll_ = 0.0f;
  refresh_ = 0.0f;
  wasDown_ = false;
  load();
}

void WatchLogPattern::load() {
  rows_ = 0;
  if (page_ == 0) {
    // The trail is oldest first, "t text;t text": turn it round, newest first.
    static char* raw = static_cast<char*>(platform::allocLarge(kTextSize, 1));  // PSRAM, not fast RAM
    if (raw == nullptr) return;
    platform::trailNow(raw, kTextSize);
    size_t used = 0;
    text_[0] = '\0';
    int end = static_cast<int>(std::strlen(raw));
    while (end > 0 && used + 2 < sizeof(text_)) {
      int start = end - 1;
      while (start > 0 && raw[start - 1] != ';') --start;
      const int n = end - start;
      if (used + n + 2 >= sizeof(text_)) break;
      std::memcpy(text_ + used, raw + start, n);
      used += n;
      text_[used++] = '\n';
      text_[used] = '\0';
      end = start - 1;
    }
    if (used == 0) std::snprintf(text_, sizeof(text_), "Nothing yet\n");
  } else if (page_ == 2) {
    // "frame:120/16/3,draw:..." as "frame: worst 120 ms, now 16, slow 3x".
    static const char* const said[] = {"Whole frame", "Drawing", "Making a sound", "Speaker on", "Speaker off",
                                       "Mic off", "Mic on"};
    size_t used = 0;
    text_[0] = '\0';
    for (int i = 0; i < static_cast<int>(fx::Slow::kCount); ++i) {
      const fx::SlowStat& s = fx::slowStats()[i];
      const int w = std::snprintf(text_ + used, sizeof(text_) - used, "%s\nworst %u ms, last %u, slow %u times\n", said[i],
                                  static_cast<unsigned>(s.worstMs), static_cast<unsigned>(s.lastMs),
                                  static_cast<unsigned>(s.over));
      if (w < 0 || used + w >= sizeof(text_)) break;
      used += static_cast<size_t>(w);
    }
    std::snprintf(text_ + used, sizeof(text_) - used, "(slow = over %u ms)\n", static_cast<unsigned>(fx::kSlowMs));
  } else {
    static char* raw = static_cast<char*>(platform::allocLarge(kTextSize, 1));
    if (raw == nullptr) return;
    if (!platform::loadText(kCrashKey, raw, kTextSize) || raw[0] == '\0') {
      std::snprintf(text_, sizeof(text_), "No crash saved\nThe " PUCK_WORD " saves one here\nwhen it restarts after\na crash or a freeze.\n");
    } else {
      // "ver=..|why=..|dump=..|trail=t a;t b": a line each, the trail's too.
      size_t used = 0;
      for (const char* p = raw; *p != '\0' && used + 2 < sizeof(text_); ++p) {
        text_[used++] = (*p == '|' || *p == ';') ? '\n' : *p;
      }
      text_[used++] = '\n';
      text_[used] = '\0';
    }
  }
  // Cut into rows that fit.
  const char* p = text_;
  while (*p != '\0' && rows_ < kMaxRows) {
    const char* nl = std::strchr(p, '\n');
    int len = nl != nullptr ? static_cast<int>(nl - p) : static_cast<int>(std::strlen(p));
    do {
      const int take = len > kRowChars ? kRowChars : len;
      rowAt_[rows_] = p;
      rowLen_[rows_] = take;
      ++rows_;
      p += take;
      len -= take;
    } while (len > 0 && rows_ < kMaxRows);
    if (nl == nullptr) break;
    p = nl + 1;
  }
}

void WatchLogPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f, R = canvas.height() * 0.5f;
  const int visible = static_cast<int>(R * 1.2f / kRowPx);

  // Touch: a tap swaps the page, a drag scrolls.
  const TouchInfo& t = frame.touch;
  if (t.down && !wasDown_) {
    downY_ = static_cast<float>(t.y);
    downScroll_ = scroll_;
    dragged_ = false;
  }
  if (t.down) {
    const float moved = downY_ - static_cast<float>(t.y);
    if (std::fabs(moved) > 20.0f) dragged_ = true;
    if (dragged_) scroll_ = downScroll_ + moved / kRowPx;
  }
  if (!t.down && wasDown_ && !dragged_) {
    page_ = (page_ + 1) % kPages;
    scroll_ = 0.0f;
    load();
  }
  wasDown_ = t.down;
  const float most = static_cast<float>(rows_ > visible ? rows_ - visible : 0);
  if (scroll_ < 0.0f) scroll_ = 0.0f;
  if (scroll_ > most) scroll_ = most;

  if (page_ != 1 && !t.down) {
    refresh_ -= frame.dt;
    if (refresh_ <= 0.0f) {
      refresh_ = 0.5f;
      load();
    }
  }

  canvas.fillScreen(TFT_BLACK);
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.5f, 0.5f, 1.0f), page_ == 0 ? PUCK_CAP " log: now" : page_ == 1 ? PUCK_CAP " log: last crash" : "Speed check",
           cx, cy - R * 0.78f);
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.6f),
           page_ == 0 ? "newest first - tap for last crash" : page_ == 1 ? "tap for speed - drag to scroll" : "tap for now - drag to scroll", cx, cy - R * 0.66f);
  canvas.setFont(&fonts::FreeSans9pt7b);
  canvas.setTextDatum(textdatum_t::middle_center);
  const int first = static_cast<int>(scroll_);
  char line[kRowChars + 1];
  for (int i = 0; i < visible && first + i < rows_; ++i) {
    const int r = first + i;
    std::memcpy(line, rowAt_[r], rowLen_[r]);
    line[rowLen_[r]] = '\0';
    const bool warn = std::strstr(line, "crash") != nullptr || std::strstr(line, "froze") != nullptr ||
                      std::strncmp(line, "why=", 4) == 0 || std::strncmp(line, "dump=", 5) == 0;
    canvas.setTextColor(warn ? os::hsv(0.08f, 0.7f, 1.0f) : os::hsv(0.6f, 0.05f, 0.9f));
    canvas.drawString(line, static_cast<int>(cx), static_cast<int>(cy - R * 0.5f + i * kRowPx));
  }
  if (rows_ > visible) {  // where in the list
    const float share = scroll_ / (most > 0.0f ? most : 1.0f);
    canvas.fillCircle(static_cast<int>(cx + R * 0.86f), static_cast<int>(cy - R * 0.4f + share * R * 0.8f), 5,
                      os::hsv(0.5f, 0.4f, 0.8f));
  }
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.5f), "hold A to go back", cx, cy + R * 0.86f);
}
