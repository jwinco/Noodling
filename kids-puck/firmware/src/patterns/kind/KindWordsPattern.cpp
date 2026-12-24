#include "patterns/kind/KindWordsPattern.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "app/Sound.h"
#include "fx/color.h"
#include "os/AppKit.h"
#include "patterns/PartyInfo.h"
#include "patterns/fastdraw.h"
#include "patterns/holiday/HolidayArt.h"
#include "patterns/kind/KindPictures.h"
#include "patterns/kind/KindVoice.h"
#include "platform/Platform.h"

namespace {

constexpr float kPi = 3.14159265f;
int startLine = -1;  // the simulator's choice

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s < 0 ? 0 : (s > 1 ? 1 : s), v < 0 ? 0 : (v > 1 ? 1 : v));
}

float ease(float k) { return k >= 1.0f ? 1.0f : 1.0f - (1.0f - k) * (1.0f - k) * (1.0f - k); }

// The line's rows ('|' between them), centred, big and white.
void words(M5Canvas& c, const char* text, float cx, float top, float gap, uint16_t ink) {
  char rows[3][32] = {};
  int r = 0, n = 0;
  for (const char* p = text; *p && r < 3; ++p) {
    if (*p == '|') {
      ++r, n = 0;
    } else if (n < 31) {
      rows[r][n++] = *p;
    }
  }
  const int count = r + 1 > 3 ? 3 : r + 1;
  const float y0 = top + (3 - count) * gap * 0.5f;
  for (int i = 0; i < count; ++i) os::text(c, &fonts::FreeSansBold12pt7b, ink, rows[i], cx, y0 + i * gap);
}

// The speaker at the bottom: tap it to hear the card again.
void speaker(M5Canvas& c, float x, float y, float s, float waves, uint16_t col) {
  fastdraw::circle(c, x, y, s, hsv(0.6f, 0.25f, 0.22f));
  c.fillRect(fastdraw::px(x - s * 0.5f), fastdraw::px(y - s * 0.2f), fastdraw::px(s * 0.3f), fastdraw::px(s * 0.4f), col);
  c.fillTriangle(fastdraw::px(x - s * 0.3f), fastdraw::px(y - s * 0.2f), fastdraw::px(x - s * 0.3f), fastdraw::px(y + s * 0.2f),
                 fastdraw::px(x + s * 0.05f), fastdraw::px(y + s * 0.5f), col);
  c.fillTriangle(fastdraw::px(x - s * 0.3f), fastdraw::px(y - s * 0.2f), fastdraw::px(x + s * 0.05f), fastdraw::px(y - s * 0.5f),
                 fastdraw::px(x + s * 0.05f), fastdraw::px(y + s * 0.5f), col);
  for (int i = 0; i < 2; ++i) {
    const float k = waves > 0 ? 0.5f + 0.5f * std::sin(waves * 8.0f - i * 1.5f) : 0.6f;
    const float rr = s * (0.35f + 0.2f * i);
    for (int j = 0; j <= 6; ++j) {
      const float a = -0.8f + 1.6f * j / 6.0f;
      fastdraw::circle(c, x + s * 0.1f + std::cos(a) * rr, y + std::sin(a) * rr, s * 0.05f, hsv(0.6f, 0.2f, k));
    }
  }
}

}  // namespace

void KindWordsPattern::startOn(int i) { startLine = i; }

void KindWordsPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  started_ = false;
  wasDown_ = true;
#ifndef ARDUINO
  // The simulator: STOPWATCH_KIND=<n> starts on line n (0 to 51).
  if (const char* k = std::getenv("STOPWATCH_KIND")) startLine = std::atoi(k);
#endif
  last_ = -1;
  slide_ = 1;
  time_ = 0;
}

void KindWordsPattern::show(int line) {
  last_ = started_ ? line_ : -1;
  line_ = line;
  cardT_ = 0;
  slide_ = started_ ? 0.0f : 1.0f;
  spoke_ = false;
  starOn_ = false;
  cheer_ = -1;
  started_ = true;
  platform::trail("kind %d", line);
}

void KindWordsPattern::speak() {
  const kindvoice::Clip& clip = kindvoice::kClips[line_];
  if (sound::playVoice(clip.data, clip.samples, kindvoice::kLongestSamples)) {
    spoken_ = 0;
    voiceFor_ = static_cast<float>(clip.samples) / 16000.0f;
  } else {
    voiceFor_ = 1.5f;  // sounds off: the star still comes, a little later
    spoken_ = 0;
  }
  spoke_ = true;
}

void KindWordsPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  beat_.update(dt, frame.audio);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f, R = cx < cy ? cx : cy;

  if (!started_) {
    const PartyInfo* info = frame.party;
    deck_.start(fx::kindWhoFor(info != nullptr ? info->kidName : nullptr), platform::millis() * 2654435761u + 17u);
    int first = deck_.current();
    if (startLine >= 0 && startLine < fx::kKindLineCount) first = startLine;
    show(first);
  }
  cardT_ += dt;
  spoken_ += dt;
  sinceTap_ += dt;
  if (slide_ < 1) slide_ = slide_ + dt / 0.45f > 1 ? 1 : slide_ + dt / 0.45f;
  if (!spoke_ && cardT_ > 0.35f) speak();
  const fx::KindLine& line = fx::kindLine(line_);
  if (line.kind == fx::KindKind::MyTurn && spoke_ && !starOn_ && spoken_ > voiceFor_ + 0.3f) {
    starOn_ = true;
    sound::play(fx::Sound::Ding, 1.0f);
  }
  if (cheer_ >= 0) cheer_ += dt;

  // Taps: the speaker or star at the bottom, else the next card.
  const float bx = cx, by = cy + R * 0.8f, bs = R * 0.1f;
  if (frame.touch.down && !wasDown_ && sinceTap_ > 0.3f) {
    sinceTap_ = 0;
    const float dx = frame.touch.x - bx, dy = frame.touch.y - by;
    const bool onButton = dx * dx + dy * dy < (R * 0.2f) * (R * 0.2f);
    if (onButton && starOn_ && cheer_ < 0) {
      cheer_ = 0;
      sound::play(fx::Sound::Tada, 1.0f);
    } else if (onButton && !starOn_) {
      speak();
    } else if (cardT_ > 0.5f) {
      show(deck_.next());
    }
  }
  wasDown_ = frame.touch.down;

  canvas.fillScreen(TFT_BLACK);
  const float beat = beat_.pulse();

  // Soft sparks drifting up in the card's colour.
  for (int i = 0; i < 10; ++i) {
    const float k = std::fmod(time_ * 0.07f + i * 0.1f, 1.0f);
    const float a = i * 2.39f;
    const float sx = cx + std::cos(a) * R * (0.55f + 0.3f * ((i * 7) % 4) / 4.0f);
    const float sy = cy + R * 0.7f - k * R * 1.4f;
    const float ddx = sx - cx, ddy = sy - cy;
    if (ddx * ddx + ddy * ddy > R * R * 0.85f) continue;
    fastdraw::circle(canvas, sx, sy, R * 0.012f * (1 + beat), hsv(line.hue + i * 0.03f, 0.5f, 0.6f * std::sin(k * kPi)));
  }

  // The card: the old one slides off to the left as the new one comes in.
  const float e = ease(slide_);
  auto card = [&](int which, float off, float alpha) {
    const fx::KindLine& l = fx::kindLine(which);
    const float px = cx + off;
    const float t = which == line_ ? cardT_ : cardT_ + 3.0f;
    fastdraw::circle(canvas, px, cy - R * 0.3f, R * 0.5f, hsv(l.hue, 0.6f, 0.12f * alpha + 0.06f * beat * alpha));
    kindpics::draw(canvas, l.picture, px, cy - R * 0.3f, R * 0.4f, t, which == line_ ? beat : 0.0f);
    words(canvas, l.text, px, cy + R * 0.27f, R * 0.155f, hsv(l.hue, 0.15f * alpha, alpha));
  };
  if (last_ >= 0 && e < 1) card(last_, -e * R * 2.0f, 1.0f - e);
  card(line_, (1.0f - e) * R * 2.0f, 1.0f);

  // The bottom: a star on "my turn" cards once the voice is done, else the
  // speaker.
  if (starOn_) {
    const float k = cheer_ < 0 ? 1.0f + 0.12f * std::sin(time_ * 5.0f) : 1.0f + 0.4f * ease(cheer_ / 0.4f > 1 ? 1 : cheer_ / 0.4f);
    fastdraw::circle(canvas, bx, by, bs * 1.25f, hsv(0.13f, 0.6f, cheer_ < 0 ? 0.28f : 0.5f));
    holidayart::star(canvas, bx, by, bs * 1.1f * k, time_ * 0.4f, hsv(0.13f, 0.7f, 1.0f));
    if (cheer_ >= 0 && cheer_ < 1.2f) holidayart::burst(canvas, bx, by - R * 0.1f, R * 0.5f, cheer_ / 1.2f, 0.13f);
  } else {
    const bool talking = spoke_ && spoken_ < voiceFor_;
    speaker(canvas, bx, by, bs, talking ? spoken_ : -1.0f, hsv(0.6f, 0.1f, 0.95f));
  }
}
