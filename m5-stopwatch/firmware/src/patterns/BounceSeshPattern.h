#pragma once

#include "fx/beat.h"
#include "fx/bounce.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Bounce Sesh: counts thrusts or bounces from the motion sensor, rates the
// session and keeps a history. Wear or hold the watch and tap START; hold the
// screen (or press a button) to stop. Then it shows the rating and stats and
// a row of emoji to tag it with. Comments are typed on the phone page.
// History lists past sessions; tap one to see it and change its emoji.
//
// It counts only while this app is showing. The ring flashes with each
// bounce and the screen pulses on the beat.
class BounceSeshPattern : public Pattern {
 public:
  const char* name() const override { return "Bounce Sesh"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  bool capturesButtons() const override { return state_ != State::Ready; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  // An emoji drawn with shapes, as the watch has no emoji font.
  static void drawEmoji(M5Canvas& canvas, int emoji, float x, float y, float r);

 private:
  enum class State { Ready, Live, Summary, History };
  void renderReady(M5Canvas& c, const FrameInfo& f, float pulse);
  void renderLive(M5Canvas& c, const FrameInfo& f, float pulse);
  void renderSummary(M5Canvas& c, const FrameInfo& f, float pulse);
  void renderHistory(M5Canvas& c, const FrameInfo& f, float pulse);

  fx::BeatTracker beat_;
  fx::BounceCounter counter_;
  os::Touches touches_;
  State state_ = State::Ready;
  int64_t start_ = 0;
  int viewing_ = 0;       // which session the summary shows (0 newest)
  State back_ = State::Ready;
  int page_ = 0;
  float flash_ = 0.0f;
};
