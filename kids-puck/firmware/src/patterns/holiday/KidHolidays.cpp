#include "patterns/holiday/KidHolidays.h"

#include <cmath>
#include <cstdio>

#include "app/Sound.h"
#include "fx/color.h"
#include "os/AppKit.h"
#include "patterns/PartyInfo.h"
#include "patterns/fastdraw.h"
#include "patterns/holiday/HolidayArt.h"

namespace {

constexpr float kPi = 3.14159265f;
using fx::Holiday;

uint16_t hsv(float h, float s, float v) { return fx::hsv565(h - std::floor(h), s, v); }

float ease(float k) { return k >= 1.0f ? 1.0f : 1.0f - (1.0f - k) * (1.0f - k) * (1.0f - k); }

// A little crescent moon: one sleep.
void moon(M5Canvas& c, float x, float y, float r, uint16_t back) {
  fastdraw::circle(c, x, y, r, hsv(0.13f, 0.35f, 1.0f));
  fastdraw::circle(c, x + r * 0.5f, y - r * 0.35f, r * 0.85f, back);
}

// Arrows at the sides: tap here for the next one.
void arrows(M5Canvas& c, float cx, float cy, float R, float t) {
  const uint16_t col = hsv(0.6f, 0.15f, 0.55f + 0.2f * std::sin(t * 3.0f));
  const float x = R * 0.86f, h = R * 0.07f;
  c.fillTriangle(fastdraw::px(cx - x), fastdraw::px(cy), fastdraw::px(cx - x + h), fastdraw::px(cy - h),
                 fastdraw::px(cx - x + h), fastdraw::px(cy + h), col);
  c.fillTriangle(fastdraw::px(cx + x), fastdraw::px(cy), fastdraw::px(cx + x - h), fastdraw::px(cy - h),
                 fastdraw::px(cx + x - h), fastdraw::px(cy + h), col);
}

// Which side a tap landed: -1 left, +1 right, 0 the middle.
int side(float x, float cx, float R) { return x < cx - R * 0.42f ? -1 : (x > cx + R * 0.42f ? 1 : 0); }

bool falls(int h) {
  switch (static_cast<Holiday>(h)) {
    case Holiday::Valentine:
    case Holiday::MothersDay:
    case Holiday::FathersDay:
    case Holiday::July4:
    case Holiday::Halloween: return false;
    default: return true;
  }
}

bool fireworks(int h) { return h == static_cast<int>(Holiday::NewYear) || h == static_cast<int>(Holiday::July4); }

fx::Sound soundFor(int h) {
  if (h == static_cast<int>(Holiday::Christmas)) return fx::Sound::JingleBells;
  if (h == static_cast<int>(Holiday::Halloween)) return fx::Sound::Boing;
  if (fireworks(h)) return fx::Sound::Tada;
  return fx::Sound::Sparkle;
}

// The holiday today, else the next to come.
int nearestHoliday(const fx::LocalTime& t) {
  int best = 0, bestSleeps = 1000;
  for (int i = 0; i < fx::kHolidayCount; ++i) {
    const int s = fx::sleepsToHoliday(static_cast<Holiday>(i), t.year, t.month, t.day);
    if (s < bestSleeps) best = i, bestSleeps = s;
  }
  return best;
}

// A soft dark band behind words, so the floating things don't hide them.
void backing(M5Canvas& c, float x, float y, float w, float h) {
  c.fillRoundRect(fastdraw::px(x - w * 0.5f), fastdraw::px(y - h * 0.5f), fastdraw::px(w), fastdraw::px(h),
                  fastdraw::px(h * 0.5f), hsv(0.65f, 0.4f, 0.12f));
}

void sleepsLine(M5Canvas& c, int sleeps, const char* greeting, float x, float y, float t) {
  char text[40];
  if (sleeps == 0) {
    os::text(c, &fonts::FreeSansBold12pt7b, hsv(std::fmod(t * 0.3f, 1.0f), 0.6f, 1.0f), greeting, x, y);
    return;
  }
  std::snprintf(text, sizeof(text), sleeps == 1 ? "1 more sleep!" : "%d sleeps", sleeps);
  os::text(c, &fonts::FreeSansBold12pt7b, hsv(0.13f, 0.35f, 1.0f), text, x, y);
}

}  // namespace

// ------------------------------------------------------------ Countdown ---

void CountdownPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  builtDay_ = -1;
  index_ = 0;
  swap_ = 1.0f;
  wasDown_ = true;
  beat_.reset();
}

void CountdownPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  time_ += frame.dt;
  beat_.update(frame.dt, frame.audio);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f, R = cx < cy ? cx : cy;
  canvas.fillScreen(TFT_BLACK);
  const PartyInfo* info = frame.party;
  if (info == nullptr || !info->timeKnown) {
    holidayart::picture(canvas, static_cast<int>(fx::CountPicture::Star), cx, cy - R * 0.3f, R * 0.2f, time_);
    os::text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, "Ask a grown-up", cx, cy + R * 0.1f);
    os::text(canvas, &fonts::FreeSansBold12pt7b, TFT_WHITE, "to set the time", cx, cy + R * 0.26f);
    return;
  }
  // The list, made again each new day and now and then (the phone may add
  // a date).
  const fx::LocalTime& t = info->local;
  const int today = static_cast<int>(info->localSeconds / 86400);
  sinceBuilt_ += frame.dt;
  if (today != builtDay_ || sinceBuilt_ > 3.0f) {
    count_ = fx::countdownList(info->birthdays, info->countdowns, t.year, t.month, t.day, items_, kMax);
    if (today != builtDay_) index_ = 0;
    builtDay_ = today, sinceBuilt_ = 0.0f;
  }
  if (count_ <= 0) return;
  if (index_ >= count_) index_ = count_ - 1;

  if (frame.touch.down && !wasDown_) {
    const int s = side(frame.touch.x, cx, R);
    if (s != 0) {
      const int next = index_ + s;
      if (next >= 0 && next < count_) {
        index_ = next, swap_ = 0.0f, swapDir_ = s;
        sound::play(fx::Sound::Tick, 1.0f);
      } else {
        sound::play(fx::Sound::UhOh, 1.2f);
      }
    } else {
      const fx::CountItem& it = items_[index_];
      fx::Sound snd = it.sleeps == 0 ? fx::Sound::Tada : fx::Sound::Ding;
      if (it.kind == fx::CountItem::Kind::Birthday) snd = fx::Sound::Birthday;
      if (it.kind == fx::CountItem::Kind::Holiday) snd = soundFor(it.what);
      sound::play(snd, 1.0f);
    }
  }
  wasDown_ = frame.touch.down;
  swap_ = swap_ + frame.dt * 4.0f > 1.0f ? 1.0f : swap_ + frame.dt * 4.0f;

  const fx::CountItem& it = items_[index_];
  const float slide = (1.0f - ease(swap_)) * swapDir_ * R * 0.7f;
  const float x = cx + slide, pulse = beat_.pulse();
  const float bounce = std::fabs(std::sin(time_ * 2.2f)) * R * 0.02f + pulse * R * 0.04f;

  // On the day: fireworks all round.
  if (it.sleeps == 0) {
    for (int k = 0; k < 4; ++k) {
      const float a = k * kPi / 2 + 0.6f, ph = std::fmod(time_ * 0.7f + k * 0.25f, 1.0f);
      holidayart::burst(canvas, cx + std::cos(a) * R * 0.55f, cy + std::sin(a) * R * 0.5f, R * 0.25f, ph, k * 0.25f);
    }
  }

  // The title: what it is.
  char title[48];
  if (it.kind == fx::CountItem::Kind::Birthday) {
    std::snprintf(title, sizeof(title), "%s's birthday", it.name);
  } else {
    std::snprintf(title, sizeof(title), "%s", it.name);
  }
  canvas.setFont(&fonts::FreeSansBold12pt7b);
  const lgfx::IFont* tf = canvas.textWidth(title) > R * 1.35f ? &fonts::FreeSansBold9pt7b : &fonts::FreeSansBold12pt7b;
  const float hue = it.kind == fx::CountItem::Kind::Holiday ? fx::holidayInfo(static_cast<Holiday>(it.what)).hue
                    : (it.kind == fx::CountItem::Kind::Birthday ? 0.9f : 0.55f);
  os::text(canvas, tf, hsv(hue, 0.55f, 1.0f), title, x, cy - R * 0.68f);

  // The picture.
  const float pr = R * 0.25f * (1.0f + 0.08f * pulse), py = cy - R * 0.36f - bounce;
  if (it.kind == fx::CountItem::Kind::Holiday) {
    holidayart::icon(canvas, it.what, x, py, pr, time_);
  } else if (it.kind == fx::CountItem::Kind::Birthday) {
    holidayart::cake(canvas, x, py + pr * 0.15f, pr, time_);
  } else {
    holidayart::picture(canvas, it.what, x, py, pr, time_);
  }

  // The number of sleeps, big, and the word under it.
  char num[16];
  if (it.sleeps == 0) {
    os::text(canvas, &fonts::FreeSansBold24pt7b, hsv(std::fmod(time_ * 0.4f, 1.0f), 0.6f, 1.0f), "Today!", x, cy + R * 0.12f);
  } else {
    std::snprintf(num, sizeof(num), "%d", it.sleeps);
    canvas.setFont(&fonts::FreeSansBold24pt7b);
    canvas.setTextSize(it.sleeps < 100 ? 1.8f : 1.4f);
    canvas.setTextDatum(textdatum_t::middle_center);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(num, static_cast<int>(x), static_cast<int>(cy + R * 0.1f));
    canvas.setTextSize(1);
    os::text(canvas, &fonts::FreeSansBold12pt7b, hsv(0.13f, 0.35f, 1.0f), it.sleeps == 1 ? "sleep" : "sleeps", x,
             cy + R * 0.36f);
  }

  // A moon for each sleep, up to ten, to count on.
  if (it.sleeps > 0) {
    const int n = it.sleeps < 10 ? it.sleeps : 10;
    const float gap = R * 0.13f, y = cy + R * 0.53f, x0 = x - gap * (n - 1) * 0.5f;
    for (int k = 0; k < n; ++k) {
      const float glow = (beat_.count() % (n > 0 ? n : 1)) == k ? 1.15f : 1.0f;
      moon(canvas, x0 + k * gap, y, R * 0.045f * glow, TFT_BLACK);
    }
    if (it.sleeps > 10) os::text(canvas, &fonts::FreeSansBold12pt7b, hsv(0.13f, 0.35f, 1.0f), "+", x0 + 9.75f * gap, y);
  }

  // Where in the list: a dot each, up to twelve.
  const int shown = count_ < 12 ? count_ : 12;
  const int first = index_ < shown ? 0 : index_ - shown + 1;
  for (int k = 0; k < shown; ++k) {
    const bool here = first + k == index_;
    fastdraw::circle(canvas, cx + (k - (shown - 1) * 0.5f) * R * 0.06f, cy + R * 0.74f, here ? 4.5f : 2.5f,
                     here ? TFT_WHITE : hsv(0.0f, 0.0f, 0.45f));
  }
  arrows(canvas, cx, cy, R, time_);
}

// ------------------------------------------------------------- Holidays ---

uint32_t HolidaysPattern::rand() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return seed_ >> 8;
}

void HolidaysPattern::place(Bit& b, float R, bool everywhere) {
  const float u = (rand() % 1000) / 1000.0f * 2.0f - 1.0f;
  const float v = everywhere ? (rand() % 1000) / 1000.0f * 2.0f - 1.0f : (falls(holiday_) ? -1.1f : 1.1f);
  b.x = u * R * 0.95f, b.y = v * R;
  b.size = R * (0.045f + (rand() % 100) / 100.0f * 0.035f);
  b.vx = ((rand() % 100) / 100.0f - 0.5f) * R * 0.08f;
  const float speed = R * (0.1f + (rand() % 100) / 100.0f * 0.12f);
  b.vy = falls(holiday_) ? speed : -speed;
  if (holiday_ == static_cast<int>(Holiday::July4)) b.vy *= 0.3f;
  b.turn = (rand() % 628) / 100.0f;
  b.spin = ((rand() % 100) / 100.0f - 0.5f) * 3.0f;
  b.variant = static_cast<int>(rand() % 21);
}

void HolidaysPattern::scatter(float R, bool everywhere) {
  for (Bit& b : bits_) place(b, R, everywhere);
  for (Burst& f : bursts_) f.k = 2.0f;
}

void HolidaysPattern::begin(int width, int height) {
  (void)height;
  chosen_ = false;
  wasDown_ = true;
  pop_ = 0.0f;
  beat_.reset();
  seed_ += 977;
  scatter(width * 0.5f, true);
}

void HolidaysPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  beat_.update(dt, frame.audio);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f, R = cx < cy ? cx : cy;
  const PartyInfo* info = frame.party;
  if (!chosen_) {
    holiday_ = info != nullptr && info->timeKnown ? nearestHoliday(info->local) : static_cast<int>(Holiday::Christmas);
    chosen_ = true;
    scatter(R, true);
  }
  canvas.fillScreen(TFT_BLACK);

  if (frame.touch.down && !wasDown_) {
    const int s = side(frame.touch.x, cx, R);
    if (s != 0) {
      holiday_ = (holiday_ + s + fx::kHolidayCount) % fx::kHolidayCount;
      scatter(R, true);
      pop_ = 1.0f;
      sound::play(fx::Sound::Ding, 1.0f);
    } else {
      for (int k = 0; k < kBits / 2; ++k) place(bits_[rand() % kBits], R, false);  // a shower
      pop_ = 1.0f;
      sound::play(soundFor(holiday_), 1.0f);
    }
  }
  wasDown_ = frame.touch.down;

  // The beat: the picture bounces, the little things jump, fireworks.
  pop_ *= std::exp(-dt * 6.0f);
  if (beat_.beat()) {
    pop_ = 1.0f;
    for (Bit& b : bits_) b.y -= (falls(holiday_) ? 1.0f : -1.0f) * b.size * 0.6f, b.turn += 0.4f;
    if (fireworks(holiday_)) {
      for (Burst& f : bursts_) {
        if (f.k <= 1.0f) continue;
        const float a = (rand() % 628) / 100.0f, d = R * (0.35f + (rand() % 100) / 100.0f * 0.4f);
        f.x = cx + std::cos(a) * d, f.y = cy + std::sin(a) * d * 0.8f, f.k = 0.0f;
        f.hue = holiday_ == static_cast<int>(Holiday::July4) ? (rand() % 2 ? 0.0f : 0.62f) : (rand() % 100) / 100.0f;
        break;
      }
    }
  }
  for (Burst& f : bursts_) {
    if (f.k <= 1.0f) {
      holidayart::burst(canvas, f.x, f.y, R * 0.22f, f.k, f.hue);
      f.k += dt * 1.1f;
    }
  }

  // The little things move on their own, swaying, and the tilt blows them.
  const float wind = frame.gravity.x * R * 0.5f;
  for (Bit& b : bits_) {
    b.x += (b.vx + wind + std::sin(time_ * 1.3f + b.variant) * R * 0.05f) * dt;
    b.y += b.vy * dt;
    b.turn += b.spin * dt;
    const float r2 = (b.x * b.x + b.y * b.y) / (R * R);
    if (r2 > 1.3f || std::fabs(b.y) > R * 1.15f) place(b, R, false);
    if (b.x < -R) b.x += 2 * R;
    if (b.x > R) b.x -= 2 * R;
    holidayart::floater(canvas, holiday_, b.variant, cx + b.x, cy + b.y, b.size, b.turn, time_);
  }

  // The holiday's own picture in the middle, its name above.
  const fx::HolidayInfo& h = fx::holidayInfo(static_cast<Holiday>(holiday_));
  const float r = R * 0.32f * (1.0f + 0.1f * pop_);
  holidayart::icon(canvas, holiday_, cx, cy - R * 0.02f - pop_ * R * 0.03f, r, time_);
  canvas.setFont(&fonts::FreeSansBold12pt7b);
  backing(canvas, cx, cy - R * 0.66f, canvas.textWidth(h.name) + R * 0.16f, R * 0.17f);
  os::text(canvas, &fonts::FreeSansBold12pt7b, hsv(h.hue, 0.5f, 1.0f), h.name, cx, cy - R * 0.66f);
  if (info != nullptr && info->timeKnown) {
    backing(canvas, cx, cy + R * 0.6f, R * 0.95f, R * 0.17f);
    const int s = fx::sleepsToHoliday(static_cast<Holiday>(holiday_), info->local.year, info->local.month, info->local.day);
    sleepsLine(canvas, s, h.greeting, cx, cy + R * 0.6f, time_);
  }
  arrows(canvas, cx, cy, R, time_);
}
