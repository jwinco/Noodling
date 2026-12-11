#pragma once

#include <cstdint>

#include "fx/beat.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Stopwatch: tap the middle to start and stop, tap the bottom for a lap while
// it runs or to reset it once stopped. It keeps running while another app is
// showing. A ring sweeps round once a minute and pulses on the beat.
class StopwatchPattern : public Pattern {
 public:
  const char* name() const override { return "Stopwatch"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kLaps = 3;
  uint32_t elapsed(uint32_t now) const { return running_ ? kept_ + (now - since_) : kept_; }

  fx::BeatTracker beat_;
  os::Touches touches_;
  bool running_ = false;
  uint32_t kept_ = 0;   // milliseconds counted before the last start
  uint32_t since_ = 0;  // when it was last started
  uint32_t laps_[kLaps] = {};
  int lapCount_ = 0;
};
