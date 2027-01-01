#pragma once

#include "patterns/Pattern.h"

// A Name pattern: one that shows the user's name as part of what it draws.
// All Name patterns show the same name. The app keeps it, saves it, and hands
// it to the pattern each frame as FrameInfo::name: up to fx::kMaxNameLength
// printable ASCII characters, never empty, with no space at either end.
//
// Holding a finger on a Name pattern for a second opens the screen for typing a
// new name (update 71; it was a tap, which opened it far too easily). A tap
// only shows a hint, so a Name pattern cannot use taps or holds for anything else. When a new name has been
// saved the app calls begin() again, and the pattern starts afresh with it.
class NamePattern : public Pattern {
 public:
  bool usesName() const final { return true; }
};
