#pragma once

#include "fx/battest.h"
#include "patterns/Pattern.h"

// Settings, Battery, then Battery test (Kids Puck update 19), for a
// grown-up: finds what drains the battery. Charged and unplugged, it runs
// five stages of 20 minutes (fx/battest.h): screen dark with and without the
// radio, bright colours, the pet with and without the radio, and times how
// fast the battery falls in each. Results are saved as "battTest" after
// each stage, shown at the end, and read by the phone page (parent <PIN>
// battery). A tap shows how far it has got for 5 s; A stops it (leaving
// stops it too, keeping finished stages). The microphone and motion sensor
// stay on throughout, as for the pet, so the stages compare fairly. In no
// menu; not beat-reactive: it's a tool.
class BatteryTestPattern : public Pattern {
 public:
  const char* name() const override { return "Battery test"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  int radioOverride() const override;
  int brightnessOverride() const override;
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  // The saved results as a save line ("bt1;..."), for the phone.
  static void savedLine(char* out, size_t size);

 private:
  void drawIntro(M5Canvas& canvas, float cx, float cy, float R);
  void drawResults(M5Canvas& canvas, float cx, float cy, float R);
  void drawProgress(M5Canvas& canvas, float cx, float cy, float R);

  fx::BatteryTest test_;
  bool hadResults_ = false;
  float peek_ = 0.0f;      // seconds left showing progress in a dark stage
  float readIn_ = 0.0f;    // seconds to the next battery reading
  int mv_ = 0, pct_ = -1;  // the last reading
  bool charging_ = false;
  float hue_ = 0.0f;       // the bright stage's colour
  bool wasDown_ = false;
  float lastX_ = 0.0f, lastY_ = 0.0f;  // where the finger last was
  int petStage_ = -1;      // the stage the pet was last started for
};
