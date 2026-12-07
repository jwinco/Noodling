#pragma once

#include "fx/beat.h"
#include "patterns/GateB14Pattern.h"
#include "patterns/Pattern.h"

// Boise Arrivals: an airport arrivals board following a friend's flight into
// Boise, live, by its call sign: where it is, how high, how long to go, and a
// little plane creeping along toward BOI. Its gate is, of course, B14. The
// board's lights pulse on the beat. The moment the flight touches down, the
// Gate B14 party starts, landing intro and all.
//
// The phone page can look the flight up and pass it on over Bluetooth
// ("Follow flights" there), so no hotspot is needed; the board then says
// "via phone". Otherwise the watch looks flights up itself over Wi-Fi,
// usually the phone's hotspot, set on the phone page. With no flight set it
// follows whichever plane is landing in Boise next.
class BoiseArrivalsPattern : public Pattern {
 public:
  const char* name() const override { return "Boise Arrivals"; }
  bool usesAudio() const override { return true; }
  bool usesInternet() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  GateB14Pattern party_;
  bool partying_ = false;
  int width_ = 0, height_ = 0;
};
