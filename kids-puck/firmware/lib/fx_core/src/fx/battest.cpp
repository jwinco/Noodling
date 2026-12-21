#include "fx/battest.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace fx {

namespace {
const char* const kNames[kBattStages] = {"Screen dark, radio on", "Screen dark, radio off", "Bright colours, radio off",
                                         "Pet, radio on", "Pet, radio off"};
}

const char* battStageName(int stage) { return stage >= 0 && stage < kBattStages ? kNames[stage] : ""; }
bool battStageRadio(int stage) { return stage == 0 || stage == 3; }
bool battStagePet(int stage) { return stage == 3 || stage == 4; }
bool battStageBright(int stage) { return stage == 2; }

void BattFit::add(double seconds, double value) {
  n += 1;
  st += seconds;
  sv += value;
  stt += seconds * seconds;
  stv += seconds * value;
}

bool BattFit::perHour(double* slope) const {
  if (n < 3) return false;
  const double d = n * stt - st * st;
  if (d <= 0) return false;
  *slope = (n * stv - st * sv) / d * 3600.0;
  return true;
}

float BattStageResult::hoursPerCharge() const {
  if (!done) return 0.0f;
  if (pctPerHour > 0.5f) return 100.0f / pctPerHour;
  if (mvPerHour > 4.0f) return 800.0f / mvPerHour;
  return 0.0f;
}

void BatteryTest::start() {
  for (BattStageResult& r : results_) r = BattStageResult();
  stage_ = 0;
  beginStage();
}

void BatteryTest::beginStage() {
  t_ = 0.0f;
  sampleIn_ = 0.0f;
  mv_ = BattFit();
  pct_ = BattFit();
  results_[stage_] = BattStageResult();
}

void BatteryTest::endStage() {
  BattStageResult& r = results_[stage_];
  double s = 0;
  r.done = true;
  r.minutes = static_cast<float>(mv_.n > 0 ? (t_ - kBattSettleSeconds) / 60.0f : 0.0f);
  if (mv_.perHour(&s)) r.mvPerHour = static_cast<float>(-s);
  if (pct_.perHour(&s)) r.pctPerHour = static_cast<float>(-s);
  ++stage_;
  if (stage_ < kBattStages) beginStage();
}

bool BatteryTest::update(float dt, int millivolts, int percent, bool charging) {
  if (!running()) return false;
  charging_ = charging;
  if (charging) {  // plugged in: this stage starts again once unplugged
    if (t_ > 0.0f) beginStage();
    return false;
  }
  t_ += dt;
  if (t_ < kBattSettleSeconds) return false;
  sampleIn_ -= dt;
  if (sampleIn_ <= 0.0f) {
    sampleIn_ += kBattSampleSeconds;
    if (sampleIn_ <= 0.0f) sampleIn_ = kBattSampleSeconds;
    BattStageResult& r = results_[stage_];
    if (millivolts > 0) {
      mv_.add(t_, millivolts);
      if (r.startMv == 0) r.startMv = millivolts;
      r.endMv = millivolts;
    }
    if (percent >= 0) {
      pct_.add(t_, percent);
      if (r.startPct < 0) r.startPct = percent;
      r.endPct = percent;
    }
  }
  if (t_ >= kBattStageSeconds) {
    endStage();
    return true;
  }
  return false;
}

float BatteryTest::secondsLeft() const {
  if (!running()) return 0.0f;
  return (kBattStages - stage_) * kBattStageSeconds - t_;
}

int BatteryTest::doneCount() const {
  int n = 0;
  for (const BattStageResult& r : results_) n += r.done ? 1 : 0;
  return n;
}

size_t BatteryTest::format(char* out, size_t size) const {
  if (size == 0) return 0;
  size_t used = static_cast<size_t>(std::snprintf(out, size, "bt1"));
  for (int i = 0; i < kBattStages && used < size; ++i) {
    const BattStageResult& r = results_[i];
    if (!r.done) continue;
    used += static_cast<size_t>(std::snprintf(out + used, size - used, ";%d:%d,%d,%d,%d,%d,%d,%d", i,
                                              static_cast<int>(r.minutes * 10.0f + 0.5f),
                                              static_cast<int>(r.mvPerHour * 10.0f + (r.mvPerHour < 0 ? -0.5f : 0.5f)),
                                              static_cast<int>(r.pctPerHour * 10.0f + (r.pctPerHour < 0 ? -0.5f : 0.5f)),
                                              r.startMv, r.endMv, r.startPct, r.endPct));
  }
  return used < size ? used : size - 1;
}

bool BatteryTest::parse(const char* line) {
  if (line == nullptr || std::strncmp(line, "bt1", 3) != 0) return false;
  for (BattStageResult& r : results_) r = BattStageResult();
  const char* p = line + 3;
  while (*p == ';') {
    ++p;
    int i, m, mv, pc, smv, emv, sp, ep;
    if (std::sscanf(p, "%d:%d,%d,%d,%d,%d,%d,%d", &i, &m, &mv, &pc, &smv, &emv, &sp, &ep) != 8) return false;
    if (i >= 0 && i < kBattStages) {
      BattStageResult& r = results_[i];
      r.done = true;
      r.minutes = m / 10.0f;
      r.mvPerHour = mv / 10.0f;
      r.pctPerHour = pc / 10.0f;
      r.startMv = smv;
      r.endMv = emv;
      r.startPct = sp;
      r.endPct = ep;
    }
    p = std::strchr(p, ';');
    if (p == nullptr) break;
  }
  stage_ = -1;
  return true;
}

}  // namespace fx
