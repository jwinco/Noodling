#include "patterns/learn/LearnGames.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "app/Sound.h"
#include "patterns/DustyProps.h"
#include "patterns/PartyInfo.h"
#include "patterns/fastdraw.h"
#include "platform/Platform.h"

namespace {
constexpr float kPi = 3.14159265f;
constexpr float kTwoPi = 6.2831853f;
constexpr int kLevelUpAfter = 5;  // right in a row
constexpr float kCheerFor = 1.5f;

uint32_t mix(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352du;
  x ^= x >> 15;
  x *= 0x846ca68bu;
  x ^= x >> 16;
  return x;
}


// Sparkles bursting out from (x, y), `t` seconds in.
void burst(M5Canvas& c, float x, float y, float R, float t, uint32_t seed) {
  if (t < 0.0f || t > 1.2f) return;
  for (int i = 0; i < 18; ++i) {
    const uint32_t h = mix(seed + i * 977u);
    const float a = (h & 1023) / 1024.0f * kTwoPi;
    const float d = R * (0.15f + 0.55f * t) * (0.6f + (h >> 10 & 255) / 512.0f);
    const float k = 1.0f - t / 1.2f;
    fastdraw::circle(c, x + std::cos(a) * d, y + std::sin(a) * d + R * 0.2f * t * t, 2.0f + 3.0f * k,
                     os::hsv((h >> 20 & 255) / 255.0f, 0.6f, k));
  }
}

// The level dots along the top.
void levelDotAt(int i, int n, float cx, float cy, float R, float* x, float* y) {
  *x = cx + (i - (n - 1) * 0.5f) * R * 0.17f;
  *y = cy - R * 0.83f;
}
}  // namespace

// ---------------------------------------------------------------- quiz ---

void QuizGame::begin(int width, int height) {
  (void)width;
  (void)height;
  touches_.reset();
  level_ = platform::loadSetting(levelKey(), 1);
  if (level_ < 1 || level_ > levels()) level_ = 1;
  seed_ = mix(platform::millis() + 17u);
  streak_ = 0;
  cheer_ = levelUp_ = 0.0f;
  newQuestion();
  for (int i = 0; i < 3; ++i) wrong_[i] = false, shake_[i] = 0.0f;
}

void QuizGame::answerAt(int i, float cx, float cy, float R, float* x, float* y, float* w, float* h) const {
  if (wideAnswers()) {
    *x = cx + (i - 1) * R * 0.6f;
    *y = cy + R * 0.42f;
    *w = R * 0.56f;
    *h = R * 0.27f;
  } else {
    *x = cx + (i - 1) * R * 0.52f;
    *y = cy + R * 0.48f;
    *w = *h = R * 0.4f;
  }
}

void QuizGame::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  touches_.update(dt, frame.touch);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  for (float& s : shake_) s = s > 0.0f ? s - dt : 0.0f;
  if (levelUp_ > 0.0f) levelUp_ -= dt;

  // A right answer cheers for a moment, then the next question.
  if (cheer_ > 0.0f) {
    cheer_ -= dt;
    if (cheer_ <= 0.0f) {
      seed_ = mix(seed_ + 1u);
      newQuestion();
      for (int i = 0; i < 3; ++i) wrong_[i] = false;
    }
  } else if (touches_.tap()) {
    const float tx = touches_.x(), ty = touches_.y();
    // A level dot?
    for (int i = 0; i < levels(); ++i) {
      float x, y;
      levelDotAt(i, levels(), cx, cy, R, &x, &y);
      if (std::hypot(tx - x, ty - y) < R * 0.09f && i + 1 != level_) {
        level_ = i + 1;
        platform::saveSetting(levelKey(), level_);
        streak_ = 0;
        seed_ = mix(seed_ + 7u);
        newQuestion();
        for (int k = 0; k < 3; ++k) wrong_[k] = false;
        sound::play(fx::Sound::Pop);
      }
    }
    // An answer? Generous edges, for small fingers.
    for (int i = 0; i < 3; ++i) {
      float x, y, w, h;
      answerAt(i, cx, cy, R, &x, &y, &w, &h);
      // Update 6: anything below the row counts too, right to the edge.
      const float below = ty > y ? R : h * 0.75f;
      if (wrong_[i] || std::fabs(tx - x) > w * 0.55f || std::fabs(ty - y) > below) continue;
      if (i == rightAnswer()) {
        cheer_ = kCheerFor;
        sound::play(fx::Sound::Tada);
        if (++streak_ >= kLevelUpAfter && level_ < levels()) {
          ++level_;
          platform::saveSetting(levelKey(), level_);
          streak_ = 0;
          levelUp_ = 2.5f;
        }
      } else {
        wrong_[i] = true;
        shake_[i] = 0.5f;
        streak_ = 0;
        sound::play(fx::Sound::UhOh);
      }
      break;
    }
  }

  canvas.fillScreen(TFT_BLACK);
  if (canvas.getBuffer() == nullptr) return;
  drawQuestion(canvas, cx, cy, R);

  // The answers.
  for (int i = 0; i < 3; ++i) {
    float x, y, w, h;
    answerAt(i, cx, cy, R, &x, &y, &w, &h);
    x += shake_[i] > 0.0f ? std::sin(shake_[i] * 40.0f) * R * 0.04f : 0.0f;
    const bool right = cheer_ > 0.0f && i == rightAnswer();
    const float hue = 0.55f + 0.12f * i;
    uint16_t fill = os::hsv(hue, 0.6f, 0.45f), ink = TFT_WHITE;
    if (wrong_[i]) fill = os::hsv(0.0f, 0.0f, 0.15f), ink = os::hsv(0.0f, 0.0f, 0.4f);
    if (right) fill = os::hsv(0.33f, 0.75f, 0.75f + 0.25f * std::sin(time_ * 12.0f));
    if (cheer_ > 0.0f && !right) fill = os::hsv(0.0f, 0.0f, 0.12f), ink = os::hsv(0.0f, 0.0f, 0.35f);
    char label[16];
    answerLabel(i, label, sizeof(label));
    const float grow = right ? 1.0f + 0.08f * std::sin(time_ * 10.0f) : 1.0f;
    if (wideAnswers()) {
      const lgfx::IFont* font = std::strlen(label) > 4 ? &fonts::FreeSansBold12pt7b : &fonts::FreeSansBold18pt7b;
      os::pill(canvas, x, y, w * grow, h * grow, fill, ink, label, font);
    } else {
      fastdraw::circle(canvas, x, y, w * 0.5f * grow, fill);
      os::text(canvas, &fonts::FreeSansBold24pt7b, ink, label, x, y + 2);
    }
  }

  // The level dots, and a star for each right answer in a row.
  for (int i = 0; i < levels(); ++i) {
    float x, y;
    levelDotAt(i, levels(), cx, cy, R, &x, &y);
    const bool on = i + 1 == level_;
    fastdraw::circle(canvas, x, y, R * (on ? 0.055f : 0.035f), on ? os::hsv(0.13f, 0.8f, 1.0f) : os::hsv(0.6f, 0.2f, 0.4f));
    if (on) {
      char n[12];
      std::snprintf(n, sizeof(n), "%d", i + 1);
      os::text(canvas, &fonts::FreeSansBold9pt7b, TFT_BLACK, n, x, y + 1);
    }
  }
  for (int i = 0; i < kLevelUpAfter; ++i) {
    const float x = cx + (i - 2) * R * 0.13f, y = cy + R * 0.74f;
    const bool got = i < streak_ || (cheer_ > 0.0f && i < streak_);
    fastdraw::circle(canvas, x, y, R * 0.035f, got ? os::hsv(0.13f, 0.85f, 1.0f) : os::hsv(0.0f, 0.0f, 0.2f));
  }
  if (cheer_ > 0.0f) {
    float x, y, w, h;
    answerAt(rightAnswer(), cx, cy, R, &x, &y, &w, &h);
    burst(canvas, x, y, R, kCheerFor - cheer_, seed_);
    burst(canvas, cx, cy - R * 0.22f, R, kCheerFor - cheer_ - 0.15f, seed_ + 99u);
  }
  if (levelUp_ > 0.0f) {
    os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(std::fmod(time_ * 0.5f, 1.0f), 0.6f, 1.0f), "Level up!", cx,
             cy - R * 0.62f);
  }
}

// --------------------------------------------------------------- words ---

void WordsPattern::newQuestion() { q_ = fx::makeWordQuestion(level_, seed_, q_.picture); }

void WordsPattern::drawQuestion(M5Canvas& c, float cx, float cy, float R) {
  const float bob = std::sin(time_ * 2.0f) * R * 0.015f;
  dustyprops::pictureCached(c, q_.picture, cx, cy - R * 0.22f + bob, R * 0.32f);
}

void WordsPattern::answerLabel(int i, char* out, size_t size) const {
  std::snprintf(out, size, "%s", fx::pictureWord(q_.choices[i]));
}

// ------------------------------------------------------------- numbers ---

void NumbersPattern::newQuestion() {
  q_ = fx::makeNumberQuestion(level_, seed_);
  static constexpr fx::Picture kThings[] = {fx::Picture::Apple, fx::Picture::Star, fx::Picture::Duck,
                                            fx::Picture::Fish, fx::Picture::Ball, fx::Picture::Bee,
                                            fx::Picture::Cookie, fx::Picture::Frog};
  thing_ = kThings[mix(seed_ + 3u) % (sizeof(kThings) / sizeof(kThings[0]))];
}

void NumbersPattern::answerLabel(int i, char* out, size_t size) const { std::snprintf(out, size, "%d", q_.choices[i]); }

void NumbersPattern::drawQuestion(M5Canvas& c, float cx, float cy, float R) {
  // The things, in rows of up to five, in a box above the answers.
  auto group = [&](int n, float x0, float x1, float yc, int crossedFrom) {
    const int perRow = n > 5 ? 5 : n;
    const int rows = (n + 4) / 5;
    const float cell = std::fmin((x1 - x0) / (perRow > 0 ? perRow : 1), R * (rows > 1 ? 0.24f : 0.36f));
    const float r = cell * 0.45f;
    for (int k = 0; k < n; ++k) {
      const int row = k / 5, col = k % 5;
      const int inRow = row == rows - 1 ? n - row * 5 : perRow;
      const float x = (x0 + x1) * 0.5f + (col - (inRow - 1) * 0.5f) * cell;
      const float y = yc + (row - (rows - 1) * 0.5f) * cell;
      dustyprops::pictureCached(c, thing_, x, y, r);
      if (k >= crossedFrom) {  // taken away: crossed out
        const uint16_t red = os::hsv(0.0f, 0.9f, 1.0f);
        fastdraw::wideLine(c, x - r, y - r, x + r, y + r, 3.0f, red);
        fastdraw::wideLine(c, x - r, y + r, x + r, y - r, 3.0f, red);
      }
    }
  };
  const float yc = cy - R * 0.3f;
  char line[24];
  if (q_.op == '#') {
    group(q_.a, cx - R * 0.65f, cx + R * 0.65f, yc, 99);
    std::snprintf(line, sizeof(line), "How many?");
  } else if (q_.op == '+') {
    group(q_.a, cx - R * 0.72f, cx - R * 0.1f, yc, 99);
    group(q_.b, cx + R * 0.1f, cx + R * 0.72f, yc, 99);
    os::text(c, &fonts::FreeSansBold24pt7b, TFT_WHITE, "+", cx, yc);
    std::snprintf(line, sizeof(line), "%d + %d = ?", q_.a, q_.b);
  } else {
    group(q_.a, cx - R * 0.68f, cx + R * 0.68f, yc, q_.a - q_.b);
    std::snprintf(line, sizeof(line), "%d - %d = ?", q_.a, q_.b);
  }
  os::text(c, &fonts::FreeSansBold18pt7b, os::hsv(0.13f, 0.4f, 1.0f), line, cx, cy + R * 0.12f);
}

// ------------------------------------------------------------- copy me ---

namespace {
constexpr float kPadHue[4] = {0.0f, 0.58f, 0.33f, 0.14f};  // red, blue, green, yellow
constexpr float kPadPitch[4] = {0.8f, 1.0f, 1.25f, 1.5f};
constexpr float kNoteFor = 0.5f, kGapFor = 0.18f;
}  // namespace

void CopyMePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  touches_.reset();
  seed_ = mix(platform::millis() + 5u);
  best_ = platform::loadSetting("bestCopy", 0);
  length_ = 0;
  state_ = State::Ready;
  t_ = 0.0f;
  for (float& l : lit_) l = 0.0f;
}

void CopyMePattern::padAt(int i, float cx, float cy, float R, float* x, float* y) const {
  const float a = -kPi * 0.5f + i * kPi * 0.5f;
  *x = cx + std::cos(a) * R * 0.47f;
  *y = cy + std::sin(a) * R * 0.47f;
}

void CopyMePattern::play(int pad) {
  lit_[pad] = 0.4f;
  sound::play(fx::Sound::Chirp, kPadPitch[pad], 7u);
}

void CopyMePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  t_ += dt;
  touches_.update(dt, frame.touch);
  for (float& l : lit_) l = l > 0.0f ? l - dt : 0.0f;
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float padR = R * 0.27f;

  switch (state_) {
    case State::Ready:
      if (t_ > 1.2f) {  // a new tune, one note longer than the last right one
        if (length_ == 0) {
          for (int i = 0; i < kMax; ++i) tune_[i] = static_cast<uint8_t>(mix(seed_ + i * 31u) % 4);
        }
        length_ = length_ < kMax ? length_ + 1 : kMax;
        state_ = State::Showing, at_ = 0, t_ = 0.0f, played_ = false;
      }
      break;
    case State::Showing:
      // Update 12: each note plays once its gap is over, however long the
      // frames are. (Before, it only played if a frame fell in a 0.05 s
      // window: on the watch's slower frames notes went missing, so the
      // child copied a shorter tune than the one being checked.)
      if (at_ < length_ && !played_ && t_ >= kGapFor) {
        play(tune_[at_]);
        played_ = true;
        t_ = kGapFor;  // the note gets its full time from when it is seen
      }
      if (played_ && t_ > kNoteFor + kGapFor) {
        t_ = 0.0f;
        played_ = false;
        if (++at_ >= length_) state_ = State::Copying, at_ = 0, quiet_ = 0.25f;
      }
      break;
    case State::Copying:
      if (quiet_ > 0.0f) {
        quiet_ -= dt;  // a tap just as the tune ends isn't an answer yet
        break;
      }
      if (touches_.tap()) {
        // The nearest pad wins (the pads' tap areas overlap a little).
        int pad = -1;
        float best = padR * 1.5f;
        for (int i = 0; i < 4; ++i) {
          float x, y;
          padAt(i, cx, cy, R, &x, &y);
          const float d = std::hypot(touches_.x() - x, touches_.y() - y);
          if (d < best) best = d, pad = i;
        }
        if (pad >= 0) {
          play(pad);
          if (pad != tune_[at_]) {
            state_ = State::Wrong, t_ = 0.0f;
            sound::play(fx::Sound::UhOh);
          } else if (++at_ >= length_) {
            state_ = State::Right, t_ = 0.0f;
            if (length_ > best_) {
              best_ = length_;
              platform::saveSetting("bestCopy", best_);
            }
          }
        }
      }
      break;
    case State::Right:
      if (t_ > 0.4f && t_ - dt <= 0.4f) sound::play(fx::Sound::Sparkle);
      if (t_ > 1.4f) state_ = State::Ready, t_ = 0.0f;
      break;
    case State::Wrong:
      if (t_ > 2.2f) {  // start again from one note, with a new tune
        seed_ = mix(seed_ + 11u);
        length_ = 0;
        state_ = State::Ready, t_ = 0.0f;
      }
      break;
  }

  canvas.fillScreen(TFT_BLACK);
  if (canvas.getBuffer() == nullptr) return;
  for (int i = 0; i < 4; ++i) {
    float x, y;
    padAt(i, cx, cy, R, &x, &y);
    const float on = lit_[i] > 0.0f ? 1.0f : 0.0f;
    const float wrong = state_ == State::Wrong && std::fmod(t_, 0.4f) < 0.2f ? 1.0f : 0.0f;
    // Unlit, a bright ring round a dark middle (dim yellows and greens go
    // muddy on this screen); lit, filled in and a little bigger.
    const float sat = wrong > 0.0f ? 0.2f : 0.85f;
    fastdraw::circle(canvas, x, y, padR * (1.0f + 0.08f * on), os::hsv(kPadHue[i], sat, 1.0f));
    if (on <= 0.0f) fastdraw::circle(canvas, x, y, padR * 0.84f, os::hsv(kPadHue[i], 0.5f, 0.13f));
    if (on > 0.0f) fastdraw::circle(canvas, x - padR * 0.3f, y - padR * 0.3f, padR * 0.18f, os::hsv(kPadHue[i], 0.2f, 1.0f));
  }
  // In the middle: how long the tune is, or a hint what to do.
  char n[8];
  std::snprintf(n, sizeof(n), "%d", length_);
  const uint16_t ink = state_ == State::Copying ? os::hsv(0.33f, 0.5f, 1.0f) : os::hsv(0.6f, 0.15f, 0.9f);
  os::text(canvas, &fonts::FreeSansBold24pt7b, ink, state_ == State::Ready && length_ == 0 ? "" : n, cx, cy);
  if (state_ == State::Copying) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.33f, 0.4f, 0.9f), "your turn", cx, cy + R * 0.14f);
  } else if (state_ == State::Showing) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.15f, 0.8f), "watch", cx, cy + R * 0.14f);
  }
  if (state_ == State::Right) burst(canvas, cx, cy, R, t_, seed_ + length_);
  if (best_ > 0) {
    char b[24];
    std::snprintf(b, sizeof(b), "best %d", best_);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.13f, 0.5f, 0.8f), b, cx, cy + R * 0.88f);
  }
}

// ---------------------------------------------------------------- rest ---

void RestPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  time_ = 0.0f;
}

void RestPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  time_ += frame.dt;
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  canvas.fillScreen(TFT_BLACK);
  if (canvas.getBuffer() == nullptr) return;
  // Twinkling stars and a sleepy moon.
  for (int i = 0; i < 24; ++i) {
    const uint32_t h = mix(i * 7919u + 3u);
    const float a = (h & 1023) / 1024.0f * kTwoPi, d = R * (0.35f + 0.55f * ((h >> 10) & 255) / 255.0f);
    const float tw = 0.4f + 0.6f * std::fabs(std::sin(time_ * (0.7f + (h >> 20 & 7) * 0.2f) + i));
    fastdraw::circle(canvas, cx + std::cos(a) * d, cy + std::sin(a) * d, 1.5f + 1.5f * tw, os::hsv(0.13f, 0.3f, tw));
  }
  dustyprops::sleepyMoon(canvas, cx, cy - R * 0.22f, R * 0.3f, time_);
  for (int i = 0; i < 3; ++i) {
    const float k = std::fmod(time_ * 0.3f + i / 3.0f, 1.0f);
    os::text(canvas, k < 0.5f ? &fonts::FreeSans12pt7b : &fonts::FreeSans18pt7b, os::hsv(0.7f, 0.3f, 0.9f * (1.0f - k)), "z",
             cx + R * (0.32f + 0.25f * k), cy - R * (0.45f + 0.3f * k));
  }
  const PartyInfo* info = frame.party;
  const int rest = info ? info->rest : 0;
  const char* line1 = "Resting now";
  char line2[40] = "";
  if (rest == static_cast<int>(fx::RestReason::TimeUp)) {
    line1 = "All done for today!";
    std::snprintf(line2, sizeof(line2), "More play tomorrow");
  } else if (rest == static_cast<int>(fx::RestReason::Quiet)) {
    line1 = "Sleepy time";
    if (info && info->wakeAt >= 0) {
      const int h = info->wakeAt / 60, m = info->wakeAt % 60;
      std::snprintf(line2, sizeof(line2), "Back at %d:%02d %s", h % 12 == 0 ? 12 : h % 12, m, h < 12 ? "am" : "pm");
    }
  } else if (rest == static_cast<int>(fx::RestReason::Parent)) {
    line1 = "Resting for now";
  }
  os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.13f, 0.4f, 1.0f), line1, cx, cy + R * 0.25f);
  if (line2[0]) os::text(canvas, &fonts::FreeSans12pt7b, os::hsv(0.6f, 0.2f, 0.85f), line2, cx, cy + R * 0.42f);
  if (info && info->parental && fx::parentalBit(info->parental->restOk, 51)) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.15f, 0.6f), "tap for the flashlight", cx, cy + R * 0.62f);
  }
}
