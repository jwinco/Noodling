#include "patterns/TallyPattern.h"

#include <cstdio>

#include "patterns/PartyInfo.h"

namespace {

struct Tile {
  const char* label;
  float hue;
};
constexpr Tile kTiles[] = {{"Water", 0.55f}, {"Drinks", 0.08f}, {"Gifts given", 0.83f}, {"Gifts got", 0.38f}};

int& countOf(Tally& t, int i) {
  switch (i) {
    case 0: return t.water;
    case 1: return t.drinks;
    case 2: return t.given;
    default: return t.got;
  }
}

}  // namespace

void TallyPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  touches_.longPressIsTap = false;  // a hold does something here (update 56)
}

void TallyPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float pulse = beat_.pulse();
  if (frame.party == nullptr || frame.party->tally == nullptr) return;
  Tally& tally = *frame.party->tally;
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float size = R * 0.62f, gap = R * 0.05f;

  // Which tile a touch is on: a 2 by 2 grid round the middle.
  auto tileAt = [&](int x, int y) { return (x < cx ? 0 : 1) + (y < cy ? 0 : 2); };
  if (touches_.tap() || touches_.hold()) {
    const int i = tileAt(touches_.x(), touches_.y());
    int& n = countOf(tally, i);
    if (touches_.tap()) {
      ++n;
      bump_[i] = 1.0f;
    } else if (n > 0) {
      --n;
    }
    frame.party->tallyChanged = true;
  }

  canvas.fillScreen(TFT_BLACK);
  for (int i = 0; i < 4; ++i) {
    bump_[i] = bump_[i] > 0.0f ? bump_[i] - frame.dt * 3.0f : 0.0f;
    const float x = cx + (i % 2 == 0 ? -1.0f : 1.0f) * (size / 2 + gap / 2);
    const float y = cy + (i < 2 ? -1.0f : 1.0f) * (size / 2 + gap / 2);
    const float s = size * (1.0f + 0.04f * pulse + 0.08f * bump_[i]);
    canvas.fillRoundRect(static_cast<int>(x - s / 2), static_cast<int>(y - s / 2), static_cast<int>(s),
                         static_cast<int>(s), static_cast<int>(s * 0.2f),
                         os::hsv(kTiles[i].hue, 0.8f, 0.35f + 0.15f * pulse + 0.4f * bump_[i]));
    char n[8];
    std::snprintf(n, sizeof(n), "%d", countOf(tally, i));
    os::text(canvas, &fonts::FreeSansBold24pt7b, TFT_WHITE, n, x, y - s * 0.06f);
    os::text(canvas, &fonts::FreeSansBold9pt7b, os::hsv(kTiles[i].hue, 0.3f, 1.0f), kTiles[i].label, x,
             y + s * 0.30f);
  }
  const float h = touches_.holding();
  if (h > 0.2f) {
    canvas.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.99f),
                   static_cast<int>(R * 0.95f), 270.0f, 270.0f + 360.0f * h, TFT_WHITE);
  }
}
