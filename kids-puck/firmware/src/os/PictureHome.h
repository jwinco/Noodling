#pragma once

#include <M5GFX.h>

#include "os/Theme.h"
#include "patterns/Pattern.h"
#include "patterns/PartyInfo.h"

// The Kids Puck's home screen (update 4): no reading needed. A ring of
// coloured bubbles, each with a picture (a clock, Dusty, a tree, a moon...),
// and the chosen one big in the middle with its name under it for whoever
// can read. Bjorn taps a bubble to open it.
//   finger: tap a bubble to open it, or the big one in the middle
//   B / A:  move round the ring
//   hold B: open the chosen one
// A locked bubble (parental controls) is grey with a padlock; opening it is
// still reported, and the app says no with a sound.
class PictureHome {
 public:
  enum Icon : uint8_t { Clock, Moth, Learn, Games, Tree, Note, Flower, Torch, Moon, Timer, Gear, Sun, Flame, kIconCount };
  static constexpr int kMaxItems = 14;

  void open(int count, int highlight);
  void setItem(int i, const char* name, float hue, Icon icon, bool locked);
  // Returns the bubble opened, or -1.
  int update(float dt, const TouchInfo& touch, int step, bool select);
  void render(M5Canvas& canvas, const os::Theme& theme, const PartyInfo& info) const;
  int highlight() const { return highlight_; }

  // Draws one picture, `s` about its radius. Shared with anything that wants
  // the same pictures.
  static void drawIcon(M5Canvas& canvas, Icon icon, float x, float y, float s, float hue, bool grey);

 private:
  struct Item {
    char name[24];
    float hue;
    Icon icon;
    bool locked;
  };
  void layout(float R, int i, float* x, float* y) const;
  float bubbleRadius(float R) const;

  Item items_[kMaxItems] = {};
  int count_ = 0;
  int highlight_ = 0;
  float time_ = 0.0f;
  float pop_ = 0.0f;   // the middle bubble's bounce when the choice changes
  bool down_ = true;   // a finger already down as it opens is not a tap
  bool tracking_ = false;
  int startX_ = 0, startY_ = 0;
  mutable int size_ = 466;
};
