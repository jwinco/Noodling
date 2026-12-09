#ifndef TOTEM_VISUALIZERS_ONLY

#include "patterns/gpt/LocalExperiences.h"

#include <algorithm>
#include <cstdio>

#include "patterns/PartyInfo.h"
#include "patterns/shapes.h"
#include "platform/Platform.h"

namespace {

constexpr char kEventKey[] = "gptEventPack";
constexpr char kPassportKey[] = "gptPassport";
constexpr char kGiftKey[] = "gptGiftBadges";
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

constexpr const char* kBadgeNames[] = {"Star", "Orbit", "Tide"};
constexpr float kBadgeHues[] = {.12f, .79f, .53f};

// The code identifies a badge design and includes a decimal typo check.
// The two middle digits vary from gift to gift. The code carries no identity.
constexpr int checkDigit(int body) {
  return ((body / 100) * 3 + ((body / 10) % 10) * 7 + (body % 10) * 9) % 10;
}

constexpr int giftCode(int gift, uint32_t salt) {
  const int body = (gift + 1) * 100 + static_cast<int>(salt % 100u);
  return 10 * body + checkDigit(body);
}

constexpr int giftFromCode(int code) {
  const int gift = code / 1000 - 1;
  return gift >= 0 && gift < 3 && code % 10 == checkDigit(code / 10) ? gift : -1;
}

static_assert(giftFromCode(giftCode(0, 0)) == 0);
static_assert(giftFromCode(giftCode(1, 25)) == 1);
static_assert(giftFromCode(giftCode(2, 999)) == 2);
static_assert(giftFromCode(0) == -1);
static_assert(giftFromCode(giftCode(0, 27) ^ 1) == -1);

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

bool button(const View& view, const os::Touches& touches, const char* label, float x, float y,
            float w, float h, float hue, bool active = true) {
  const float centerX = view.x + x * view.r;
  const float centerY = view.y + y * view.r;
  os::pill(view.canvas, centerX, centerY, view.r * w, view.r * h,
           os::hsv(hue, active ? .71f : .28f, active ? .43f : .19f), TFT_WHITE, label,
           &fonts::FreeSansBold9pt7b);
  return active && touches.tap() && std::abs(touches.x() - centerX) < view.r * w * .5f &&
         std::abs(touches.y() - centerY) < view.r * h * .5f;
}

void badge(const View& view, int gift, float x, float y, float size, bool earned = true) {
  auto& canvas = view.canvas;
  x = view.x + x * view.r;
  y = view.y + y * view.r;
  size *= view.r;
  const float hue = kBadgeHues[gift];
  canvas.fillSmoothCircle(x, y, size, os::hsv(hue, .72f, earned ? .30f : .09f));
  canvas.drawCircle(x, y, size, os::hsv(hue, .67f, earned ? .63f : .20f));
  const auto ink = os::hsv(hue + .025f * gift, .43f, earned ? .92f : .24f);
  if (gift == 0) {
    for (int i = 0; i < 5; ++i) {
      const float angle = shapes::kTwoPi * i / 5.f - shapes::kPi * .5f;
      shapes::fillPetal(canvas, x, y, angle, size * .70f, size * .35f, ink);
    }
  } else if (gift == 1) {
    canvas.drawEllipse(x, y, size * .64f, size * .40f, ink);
    canvas.drawEllipse(x, y, size * .41f, size * .63f, ink);
    canvas.fillSmoothCircle(x + .49f * size, y - .26f * size, size * .12f, ink);
  } else {
    for (int wave : {-1, 1}) {
      float prevX = x - .57f * size, prevY = y + .2f * wave * size;
      for (int i = 1; i <= 16; ++i) {
        const float t = i / 16.f;
        const float nextX = x + (-.57f + 1.14f * t) * size;
        const float nextY = y + (.20f * wave + .15f * std::sin(t * shapes::kTwoPi)) * size;
        canvas.drawWideLine(prevX, prevY, nextX, nextY, .08f * size, ink);
        prevX = nextX;
        prevY = nextY;
      }
    }
  }
}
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

void GiftBadgesPattern::begin(int, int) {
  touches_.reset();
  page_ = Page::Case;
  code_ = digits_ = gift_ = 0;
  const int saved = platform::loadSetting(kGiftKey, kSaveVersion);
  badges_ = saved >= kSaveVersion && saved < kSaveVersion + 8 ? saved - kSaveVersion : 0;
}

void GiftBadgesPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  touches_.update(frame.dt, frame.touch);
  canvas.fillScreen(TFT_BLACK);
  switch (page_) {
    case Page::Case: drawCase(canvas); break;
    case Page::Choose: drawChoice(canvas, frame.timeMs); break;
    case Page::Code: drawCode(canvas); break;
    case Page::Redeem: drawRedeem(canvas); break;
    case Page::Result: drawResult(canvas); break;
  }
}

void GiftBadgesPattern::drawCase(M5Canvas& canvas) {
  const View view{canvas};
  view.heading("Gift Badges", -.60f);
  for (int i = 0; i < 3; ++i) {
    const float x = (i - 1) * .43f;
    badge(view, i, x, -.16f, .14f, (badges_ & (1 << i)) != 0);
    os::text(canvas, &fonts::FreeSans9pt7b, TFT_WHITE, kBadgeNames[i], view.x + x * view.r, view.y + .07f * view.r);
  }
  if (button(view, touches_, "SHOW A GIFT CODE", 0.f, .34f, 1.10f, .19f, .75f)) page_ = Page::Choose;
  if (button(view, touches_, "REDEEM A CODE", 0.f, .60f, .99f, .19f, .55f)) {
    code_ = digits_ = 0;
    page_ = Page::Redeem;
  }
}

void GiftBadgesPattern::drawChoice(M5Canvas& canvas, uint32_t salt) {
  const View view{canvas};
  view.heading("Choose a Badge", -.60f);
  for (int i = 0; i < 3; ++i) {
    if (button(view, touches_, kBadgeNames[i], 0.f, -.24f + .24f * i, 1.10f, .18f, kBadgeHues[i])) {
      gift_ = i;
      code_ = giftCode(i, salt);
      page_ = Page::Code;
    }
  }
  if (button(view, touches_, "BACK", 0.f, .64f, .69f, .17f, .59f)) page_ = Page::Case;
}

void GiftBadgesPattern::drawCode(M5Canvas& canvas) {
  const View view{canvas};
  view.heading("Gift a Badge", -.64f);
  badge(view, gift_, 0.f, -.24f, .17f);
  char code[8];
  std::snprintf(code, sizeof(code), "%04d", code_);
  view.heading(code, .11f);
  view.text("Share this code in person", .34f, os::hsv(.59f, .17f, .78f));
  if (button(view, touches_, "DONE", 0.f, .64f, .69f, .17f, .59f)) page_ = Page::Case;
}

void GiftBadgesPattern::drawRedeem(M5Canvas& canvas) {
  const View view{canvas};
  view.heading("Redeem a Badge", -.70f);
  char entry[8] = "----";
  for (int value = code_, i = digits_ - 1; i >= 0; --i, value /= 10) {
    entry[i] = static_cast<char>('0' + value % 10);
  }
  view.heading(entry, -.46f, os::hsv(.52f, .42f, .95f));
  constexpr const char* kKeys[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "BACK", "0", "DEL"};
  for (int i = 0; i < 12; ++i) {
    const float x = (i % 3 - 1) * .38f;
    const float y = -.22f + (i / 3) * .198f;
    if (!button(view, touches_, kKeys[i], x, y, .33f, .16f, i < 9 || i == 10 ? .64f : .52f)) continue;
    if (i == 9) {
      page_ = Page::Case;
    } else if (i == 11) {
      if (digits_ > 0) {
        code_ /= 10;
        --digits_;
      }
    } else if (digits_ < 4) {
      code_ = code_ * 10 + (i == 10 ? 0 : i + 1);
      ++digits_;
    }
  }
  if (button(view, touches_, "ADD BADGE", 0.f, .65f, .97f, .17f, .52f, digits_ == 4)) {
    gift_ = giftFromCode(code_);
    if (gift_ >= 0 && (badges_ & (1 << gift_)) == 0) {
      badges_ |= 1 << gift_;
      platform::saveSetting(kGiftKey, kSaveVersion + badges_);
    }
    page_ = Page::Result;
  }
}

void GiftBadgesPattern::drawResult(M5Canvas& canvas) {
  const View view{canvas};
  if (gift_ < 0) {
    view.heading("Check the Code", -.34f);
    view.text("Ask the sender to read it again", -.06f);
  } else {
    view.heading(kBadgeNames[gift_], -.50f);
    badge(view, gift_, 0.f, -.07f, .23f);
    view.text("In your badge case", .28f);
  }
  if (button(view, touches_, gift_ < 0 ? "TRY AGAIN" : "DONE", 0.f, .65f, .82f, .17f, .54f)) {
    code_ = digits_ = 0;
    page_ = gift_ < 0 ? Page::Redeem : Page::Case;
  }
}

}  // namespace gpt

#endif
