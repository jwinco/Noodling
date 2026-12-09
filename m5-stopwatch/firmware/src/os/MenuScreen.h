#pragma once

#include <M5GFX.h>

#include "os/Theme.h"
#include "patterns/Pattern.h"
#include "patterns/PartyInfo.h"

// A Totem OS list: the main menu, a category's apps, or Settings. Rows scroll
// past the middle of the round screen, where the highlighted one sits.
//   finger: drag to scroll, tap a row to open it
//   B / A:  move the highlight down / up
//   hold B: open the highlighted row (hold A, going back, is up to the app)
class MenuScreen {
 public:
  // Enough for the home menu (Clock, every category, Settings), Features and
  // the longest category. App.cpp checks its lists against this.
  static constexpr int kMaxItems = 24;

  // Starts a list with `count` rows (set them with setItem), highlighting
  // `highlight`.
  void open(const char* title, int count, int highlight);

  // Sets row `i`: its name, a few words under it, and its colour.
  void setItem(int i, const char* name, const char* detail, float hue);

  // Runs a frame. `step` is +1 for B, -1 for A, 0 for neither; `select` is a
  // hold of B. Returns the row opened, or -1.
  int update(float dt, const TouchInfo& touch, int step, bool select);

  void render(M5Canvas& canvas, const os::Theme& theme, const PartyInfo& info) const;

  int highlight() const { return highlight_; }

 private:
  struct Item {
    char name[32];
    char detail[48];
    float hue;
  };
  char title_[32] = "";
  Item items_[kMaxItems] = {};
  int count_ = 0;
  int highlight_ = 0;
  float offset_ = 0.0f;  // the row at the middle, eased toward the highlight
  bool down_ = true;     // a finger already down when the list opens is not a tap
  bool tracking_ = false;  // a finger landed while the list was open
  bool dragging_ = false;
  int startY_ = 0;
  float startOffset_ = 0.0f;
  mutable int height_ = 466;  // learned from the canvas, for working out taps
};
