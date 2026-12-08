#pragma once

#include "fx/beat.h"
#include "fx/shake.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Hot Potato: tap START and you hold a hot potato; tap the screen or shake
// the watch to throw it to a random friend in range, who must throw it on.
// Nobody knows when it goes off (15 to 40 seconds). When it does, every crew
// watch shows who got burned. The potato throbs on the beat and smokes
// harder the longer it is held.
class PotatoPattern : public Pattern {
 public:
  // `coal`: the Santa Rampage's Lump of Coal, the same game with Krampus's
  // coal instead of a potato. Whoever holds it when it goes off is naughty:
  // they buy a round or take a dare.
  explicit PotatoPattern(bool coal = false) : coal_(coal) {}
  const char* name() const override { return coal_ ? "Lump of Coal" : "Hot Potato"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawPotato(M5Canvas& canvas, float x, float y, float size, float heat);

  bool coal_;
  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  os::Touches touches_;
  float time_ = 0.0f;
  float held_ = 0.0f;       // seconds this watch has held it
  float throwWait_ = 0.0f;  // a pause after throwing, so one shake throws once
  uint16_t pass_ = 0xFFFF;
};
