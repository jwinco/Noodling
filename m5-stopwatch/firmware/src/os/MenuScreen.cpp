#include "os/MenuScreen.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include "patterns/fastdraw.h"

namespace {

constexpr float kRowHeight = 0.29f;   // of the radius
constexpr float kListCentre = 0.12f;  // below the middle, leaving room for the title
constexpr float kDragStart = 20.0f;   // pixels a finger moves before it is a drag (update 56: was 10)

}  // namespace

void MenuScreen::open(const char* title, int count, int highlight) {
  std::snprintf(title_, sizeof(title_), "%s", title);
  count_ = count < kMaxItems ? count : kMaxItems;
  highlight_ = highlight < 0 ? 0 : (highlight >= count_ ? count_ - 1 : highlight);
  offset_ = static_cast<float>(highlight_);
  down_ = true;
  tracking_ = false;
  dragging_ = false;
}

void MenuScreen::setItem(int i, const char* name, const char* detail, float hue) {
  if (i < 0 || i >= kMaxItems) return;
  std::snprintf(items_[i].name, sizeof(items_[i].name), "%s", name);
  std::snprintf(items_[i].detail, sizeof(items_[i].detail), "%s", detail);
  items_[i].hue = hue;
}

int MenuScreen::update(float dt, const TouchInfo& touch, int step, bool select) {
  if (count_ == 0) return -1;
  const float R = height_ * 0.5f;
  const float row = R * kRowHeight;
  int picked = -1;

  if (touch.down && !down_) {  // a finger lands
    startY_ = touch.y;
    startOffset_ = offset_;
    dragging_ = false;
    tracking_ = true;
  }
  if (touch.down && tracking_ && !dragging_ && std::abs(touch.y - startY_) > kDragStart) dragging_ = true;
  if (touch.down && dragging_) {
    offset_ = startOffset_ - (touch.y - startY_) / row;
    if (offset_ < -0.4f) offset_ = -0.4f;
    if (offset_ > count_ - 0.6f) offset_ = count_ - 0.6f;
  }
  if (!touch.down && down_ && tracking_) {  // the finger lifts
    if (dragging_) {
      highlight_ = static_cast<int>(std::lround(offset_));
    } else {
      // A tap: whichever row was under the finger.
      const int i = static_cast<int>(std::lround(offset_ + (startY_ - (R + R * kListCentre)) / row));
      if (i >= 0 && i < count_) {
        highlight_ = i;
        picked = i;
      }
    }
    dragging_ = false;
    tracking_ = false;
  }
  down_ = touch.down;

  // No wrapping round (update 52): the top stays the top and Settings the bottom.
  if (step != 0) highlight_ += step;
  if (highlight_ < 0) highlight_ = 0;
  if (highlight_ >= count_) highlight_ = count_ - 1;
  if (select) picked = highlight_;
  if (!dragging_) offset_ += (highlight_ - offset_) * (1.0f - std::exp(-dt / 0.08f));
  return picked;
}

void MenuScreen::render(M5Canvas& canvas, const os::Theme& theme, const PartyInfo& info) const {
  height_ = canvas.height();
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float row = R * kRowHeight;
  const float centre = cy + R * kListCentre;
  const float top = cy - R * 0.50f;  // the bottom of the title band
  if (!theme.painted) canvas.fillScreen(theme.background);  // else App drew a living art background

  canvas.setTextSize(1);
  for (int i = 0; i < count_; ++i) {
    const float y = centre + (i - offset_) * row;
    const float dy = y - cy;
    const float h = row * 0.86f;
    if (std::fabs(dy) > R * 0.80f || y - h * 0.5f < top - 2.0f) continue;
    // Narrower toward the top and bottom of the round screen.
    const float half = std::sqrt(R * R - dy * dy) * 0.84f;
    const float w = half > R * 0.78f ? R * 0.78f : half;
    const bool lit = i == highlight_;
    // The highlighted row is lighter, with an edge in its colour (a deep shade
    // of the colour itself goes muddy for yellows).
    const float hue = items_[i].hue - std::floor(items_[i].hue);
    uint16_t card = !lit ? theme.card : (theme.light ? fx::hsv565(0.6f, 0.02f, 1.0f) : fx::hsv565(0.65f, 0.25f, 0.27f));
    if (lit && theme.tint >= 0.0f && !theme.light) card = fx::hsv565(theme.tint, theme.tintSat * 0.7f, 0.30f);
    const uint16_t edge = theme.tint >= 0.0f ? os::tintOr(theme, 0) : os::accent(theme, hue);
    canvas.fillRoundRect(static_cast<int>(cx - w), static_cast<int>(y - h * 0.5f), static_cast<int>(2 * w),
                         static_cast<int>(h), static_cast<int>(h * 0.5f), card);
    if (lit) {
      canvas.drawRoundRect(static_cast<int>(cx - w), static_cast<int>(y - h * 0.5f), static_cast<int>(2 * w),
                           static_cast<int>(h), static_cast<int>(h * 0.5f), edge);
      canvas.drawRoundRect(static_cast<int>(cx - w) + 1, static_cast<int>(y - h * 0.5f) + 1,
                           static_cast<int>(2 * w) - 2, static_cast<int>(h) - 2, static_cast<int>(h * 0.5f) - 1,
                           edge);
    }
    // A coloured dot, the name, and the detail under it.
    fastdraw::circle(canvas, cx - w + h * 0.5f, y, h * 0.24f, os::accent(theme, items_[i].hue));
    const int textX = static_cast<int>(cx - w + h * 0.95f);
    const uint16_t ink = lit && !theme.light ? TFT_WHITE : theme.text;
    canvas.setTextDatum(textdatum_t::middle_left);
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    canvas.setTextColor(ink);
    canvas.drawString(items_[i].name, textX, static_cast<int>(y - (items_[i].detail[0] ? h * 0.16f : 0.0f)));
    if (items_[i].detail[0] != '\0') {
      canvas.setFont(&fonts::FreeSans9pt7b);
      canvas.setTextColor(lit && !theme.light ? fx::hsv565(0.0f, 0.0f, 0.85f) : theme.dim);
      canvas.drawString(items_[i].detail, textX, static_cast<int>(y + h * 0.22f));
    }
  }

  // The title and the status row, over a plain band at the top.
  if (!theme.painted) canvas.fillRect(0, 0, canvas.width(), static_cast<int>(top), theme.background);
  os::drawStatus(canvas, theme, info, static_cast<int>(cy - R * 0.82f));
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setFont(&fonts::FreeSansBold18pt7b);
  canvas.setTextColor(os::tintOr(theme, theme.text));
  canvas.drawString(title_, static_cast<int>(cx), static_cast<int>(cy - R * 0.64f));
}
