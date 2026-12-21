#pragma once

#include <cstddef>

namespace fx {

// The battery test (Kids Puck update 19, Settings, Battery test). The watch
// can read its battery's voltage and percent but not the current flowing
// out of it, so the test finds what drains it by running one thing at a
// time for a while and timing how fast the battery falls in each:
//
//   0 screen dark, radio on      (what the radio costs, with 1)
//   1 screen dark, radio off     (the watch just running)
//   2 bright colours, radio off  (what a bright screen costs, with 1)
//   3 pet screen, radio on       (an ordinary pet session)
//   4 pet screen, radio off      (what the pet's drawing costs, with 1)
//
// Each stage lasts kBattStageSeconds. The first kBattSettleSeconds of each
// are not counted: the voltage jumps when the load changes and takes a
// while to settle. After that a reading every kBattSampleSeconds goes into a
// straight-line fit, so the fall rate isn't thrown by the reading's wobble.
// Plugging in spoils a stage: it starts again once unplugged.
constexpr int kBattStages = 5;
constexpr float kBattStageSeconds = 20.0f * 60.0f;
constexpr float kBattSettleSeconds = 2.0f * 60.0f;
constexpr float kBattSampleSeconds = 5.0f;

const char* battStageName(int stage);
// Whether the radio, the pet and a bright screen are part of a stage.
bool battStageRadio(int stage);
bool battStagePet(int stage);
bool battStageBright(int stage);

// A straight line through (seconds, value) points by least squares.
struct BattFit {
  double n = 0, st = 0, sv = 0, stt = 0, stv = 0;
  void add(double seconds, double value);
  // The line's slope in value per hour; false with fewer than 3 points.
  bool perHour(double* slope) const;
};

struct BattStageResult {
  bool done = false;
  float minutes = 0.0f;     // counted minutes
  float mvPerHour = 0.0f;   // voltage fall, millivolts an hour (positive)
  float pctPerHour = 0.0f;  // percent fall an hour (positive)
  int startMv = 0, endMv = 0, startPct = -1, endPct = -1;
  // About how many hours a full charge would last doing only this, from the
  // percent's fall (or the voltage's, about 8 mV a percent, if the percent
  // didn't move). 0 if it can't tell.
  float hoursPerCharge() const;
};

class BatteryTest {
 public:
  void start();
  void stop() { stage_ = -1; }
  // One frame: the battery's millivolts (0 if unknown), percent (-1 if
  // unknown) and whether it is charging. Returns true when the stage changed.
  bool update(float dt, int millivolts, int percent, bool charging);

  bool running() const { return stage_ >= 0 && stage_ < kBattStages; }
  bool finished() const { return stage_ >= kBattStages; }
  int stage() const { return stage_; }
  bool waitingToUnplug() const { return charging_; }
  float stageSeconds() const { return t_; }
  float secondsLeft() const;  // in the whole test
  const BattStageResult& result(int stage) const { return results_[stage]; }
  int doneCount() const;

  // A save line, "bt1;<stage>:<minutes x10>,<mV/h x10>,<%/h x10>,<startMv>,
  // <endMv>,<startPct>,<endPct>;..." for each finished stage, and back.
  size_t format(char* out, size_t size) const;
  bool parse(const char* line);

 private:
  void beginStage();
  void endStage();

  int stage_ = -1;
  float t_ = 0.0f;
  float sampleIn_ = 0.0f;
  bool charging_ = false;
  BattFit mv_, pct_;
  BattStageResult results_[kBattStages];
};

}  // namespace fx
