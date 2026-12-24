#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "fx/kindwords.h"
#include "patterns/Pattern.h"

// Kids Puck update 34: Kind Words (114). A card at a time: a moving
// picture, the line in big letters, and the owner's own voice saying it.
// Tap anywhere for the next card; tap the speaker at the bottom to hear it
// again. "Do this with me" cards show how (the balloon breathes in and
// out); on "My turn" cards ("I am brave") a star comes up after the voice:
// the child says it too, then taps the star for a cheer. No scores, no
// streaks, nothing saved: it is just there when they want it. The picture
// bounces to the beat.
class KindWordsPattern : public Pattern {
 public:
  const char* name() const override { return "Kind Words"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  // The simulator's screenshots: start on line `i` (fx::kindLine order).
  static void startOn(int i);

 private:
  void show(int line);
  void speak();

  fx::KindDeck deck_;
  fx::BeatTracker beat_;
  int line_ = 0;
  int last_ = -1;     // the card sliding away
  float cardT_ = 0;   // seconds since this card came up
  float slide_ = 1;   // 0 just changed, eases to 1
  float spoken_ = 0;  // seconds since the voice started, for the speaker's waves
  float voiceFor_ = 0;
  bool spoke_ = false;
  bool starOn_ = false;  // "My turn": the star is showing
  float cheer_ = -1;     // seconds since the star was tapped, or -1
  bool wasDown_ = true;
  float sinceTap_ = 0;
  bool started_ = false;
  float time_ = 0;
};
