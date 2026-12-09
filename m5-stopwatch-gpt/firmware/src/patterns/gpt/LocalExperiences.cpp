#ifndef TOTEM_VISUALIZERS_ONLY

#include "patterns/gpt/LocalExperiences.h"

#include <algorithm>
#include <cstdio>

#include "patterns/PartyInfo.h"
#include "platform/Platform.h"

namespace {

constexpr char kEventKey[] = "gptEventPack";
constexpr char kPassportKey[] = "gptPassport";
constexpr int kSaveVersion = 0x200;
constexpr float kRoundSeconds = 15.f;

struct Pack {
  const char* title;
  float hue;
  float shift;
};

constexpr Pack kPacks[] = {
    {"Original", .56f, 0.f}, {"Night Tide", .49f, -.071f},
    {"Afterglow", .91f, .068f}, {"Winterlights", .71f, .13f},
};

int& activePack() {
  static int pack = [] {
    const int saved = platform::loadSetting(kEventKey, 0);
    return saved >= 0 && saved < 4 ? saved : 0;
  }();
  return pack;
}

struct View {
  M5Canvas& canvas;
  const float x = canvas.width() * .5f;
  const float y = canvas.height() * .5f;
  const float r = std::min(x, y);

  void heading(const char* text, float at, uint16_t ink = TFT_WHITE) const {
    os::text(canvas, &fonts::FreeSansBold18pt7b, ink, text, x, y + at * r);
  }

  void text(const char* label, float at, uint16_t ink = TFT_WHITE) const {
    os::text(canvas, &fonts::FreeSans9pt7b, ink, label, x, y + at * r);
  }

  void dial(float fraction, float hue) const {
    if (fraction <= 0.f) return;
    canvas.fillArc(x, y, r * .73f, r * .71f, 270.f, 270.f + 359.f * fraction,
                   os::hsv(hue, .73f, .89f));
  }
};

}  // namespace

namespace gpt {

float eventHueOffset() { return kPacks[activePack()].shift; }

void DanceBattlePattern::begin(int, int) {
  touches_.reset();
  first_ = second_ = 0.f;
  start(Stage::ReadyOne);
}

void DanceBattlePattern::start(Stage stage) {
  stage_ = stage;
  time_ = 0.f;
}

void DanceBattlePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  touches_.update(frame.dt, frame.touch);
  canvas.fillScreen(TFT_BLACK);
  const View view{canvas};
  const auto dim = os::hsv(.59f, .12f, .74f);
  const auto glow = os::hsv(.55f, .56f, .92f);

  if (stage_ == Stage::One || stage_ == Stage::Two) {
    if (touches_.tap()) {
      begin(0, 0);
      return;
    }
    const float dt = std::clamp(frame.dt, 0.f, kRoundSeconds - time_);
    time_ += dt;
    const float intensity = frame.party != nullptr && frame.party->dance != nullptr ?
                            frame.party->dance->intensity() : 0.f;
    float& score = stage_ == Stage::One ? first_ : second_;
    score += intensity * dt * (100.f / kRoundSeconds);
    if (time_ >= kRoundSeconds) {
      start(stage_ == Stage::One ? Stage::ReadyTwo : Stage::Result);
      return;
    }
    char seconds[8];
    std::snprintf(seconds, sizeof(seconds), "%d", static_cast<int>(std::ceil(kRoundSeconds - time_)));
    view.dial(1.f - time_ / kRoundSeconds, stage_ == Stage::One ? .55f : .82f);
    view.heading(stage_ == Stage::One ? "Dancer 1" : "Dancer 2", -.33f);
    view.heading(seconds, -.05f, glow);
    char points[20];
    std::snprintf(points, sizeof(points), "%d points", static_cast<int>(std::lround(score)));
    view.text(points, .19f, dim);
    view.text("Tap to cancel", .50f, dim);
    return;
  }

  if (stage_ == Stage::Result) {
    const int first = static_cast<int>(std::lround(first_));
    const int second = static_cast<int>(std::lround(second_));
    view.heading(first == second ? "Tie" : first > second ? "Dancer 1 wins" : "Dancer 2 wins", -.36f, glow);
    char results[26];
    std::snprintf(results, sizeof(results), "%d  /  %d", first, second);
    view.heading(results, 0.f);
    view.text("Tap to play again", .40f, dim);
    if (touches_.tap()) begin(0, 0);
    return;
  }

  const bool first = stage_ == Stage::ReadyOne;
  view.heading(first ? "Dance Battle" : "Pass the Puck", -.42f);
  view.text(first ? "Two turns, 15 seconds each" : "Dancer 2 starts when ready", -.12f, dim);
  view.text("Scores stay on this watch", .03f, dim);
  os::pill(canvas, view.x, view.y + view.r * .38f, view.r * 1.04f, view.r * .20f,
           os::hsv(.58f, .73f, .43f), TFT_WHITE, first ? "START DANCER 1" : "START DANCER 2",
           &fonts::FreeSansBold9pt7b);
  if (touches_.tap() && touches_.y() > view.y + view.r * .24f && touches_.y() < view.y + view.r * .52f &&
      std::abs(touches_.x() - view.x) < view.r * .56f) {
    start(first ? Stage::One : Stage::Two);
  }
}

void PassportPattern::begin(int, int) {
  touches_.reset();
  const int saved = platform::loadSetting(kPassportKey, kSaveVersion);
  marks_ = saved >= kSaveVersion && saved < kSaveVersion + 16 ? saved - kSaveVersion : 0;
}

void PassportPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  touches_.update(frame.dt, frame.touch);
  canvas.fillScreen(TFT_BLACK);
  const View view{canvas};
  const auto dim = os::hsv(.59f, .12f, .76f);
  view.heading("Festival Passport", -.61f);
  view.text("Tap a stamp to mark it", -.40f, dim);
  constexpr const char* kMarks[] = {"First set", "Met a friend", "Gift exchanged", "Last dance"};
  for (int i = 0; i < 4; ++i) {
    const float x = view.x + (i % 2 == 0 ? -.35f : .35f) * view.r;
    const float y = view.y + (.02f + .34f * (i / 2)) * view.r;
    const bool earned = (marks_ & (1 << i)) != 0;
    const float hue = .51f + .11f * i;
    os::pill(canvas, x, y, view.r * .66f, view.r * .24f,
             os::hsv(hue, .75f, earned ? .47f : .18f), earned ? TFT_WHITE : dim, kMarks[i],
             &fonts::FreeSansBold9pt7b);
    if (!earned && touches_.tap() && std::abs(touches_.x() - x) < view.r * .32f &&
        std::abs(touches_.y() - y) < view.r * .13f) {
      marks_ |= 1 << i;
      platform::saveSetting(kPassportKey, kSaveVersion + marks_);
    }
  }
  view.text("Private stamps on this watch", .65f, dim);
}

void EventPacksPattern::begin(int, int) { touches_.reset(); }

void EventPacksPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  touches_.update(frame.dt, frame.touch);
  canvas.fillScreen(TFT_BLACK);
  const View view{canvas};
  view.heading("Event Packs", -.69f);
  view.text("Choose a Gallery palette", -.50f, os::hsv(.58f, .13f, .75f));
  int& current = activePack();
  for (int i = 0; i < 4; ++i) {
    const float y = view.y + view.r * (-.23f + .237f * i);
    const auto& pack = kPacks[i];
    os::pill(canvas, view.x, y, view.r * 1.36f, view.r * .195f,
             os::hsv(pack.hue, .76f, current == i ? .57f : .24f), TFT_WHITE, pack.title,
             &fonts::FreeSansBold9pt7b);
    if (current != i && touches_.tap() && std::abs(touches_.x() - view.x) < view.r * .67f &&
        std::abs(touches_.y() - y) < view.r * .094f) {
      current = i;
      platform::saveSetting(kEventKey, i);
    }
  }
}

}  // namespace gpt

#endif
