#pragma once

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Messages: ready-made messages to the crew, by radio. Tap the top to pick
// who (everyone, or one friend), the left or right to pick the message, and
// SEND. What the crew sent shows underneath, newest first.
//
// For help, hold both buttons for two seconds on any screen: every crew watch
// shows that you need help, and Find leads them to you. The SEND button
// glows on the beat.
class MessagesPattern : public Pattern {
 public:
  const char* name() const override { return "Messages"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  int to_ = -1;      // crew member, or -1 for everyone
  int note_ = 0;
  float sent_ = 10.0f;
};
