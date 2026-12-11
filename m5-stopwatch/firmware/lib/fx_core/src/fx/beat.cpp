#include "fx/beat.h"

#include <cmath>

#include "fx/audio.h"

namespace fx {

namespace {

// Levels reach 1 at the loudness AutoGain calls 0 dB and 0 this far below it.
constexpr float kLevelRangeDb = 18.0f;
// Before any beats, interval() assumes 120 beats a minute.
constexpr float kDefaultInterval = 0.5f;
// A gap longer than this is a break in the music, not a slow tempo.
constexpr float kLongestInterval = 1.5f;

AutoGainConfig gainConfig() {
  AutoGainConfig c;
  c.quietest = -50.0f;
  c.riseTime = 0.3f;
  c.fallRate = 2.0f;
  return c;
}

EmaConfig levelSmoothing() {
  EmaConfig c;
  c.riseTime = 0.03f;  // up at once
  c.fallTime = 0.2f;   // down gently, so a level does not flicker
  return c;
}

EmaConfig averageConfig(float seconds) {
  EmaConfig c;
  c.riseTime = seconds;
  c.fallTime = seconds;
  return c;
}

float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

float levelOf(AutoGain& gain, float dt, float db) {
  const float reference = gain.update(dt, db);
  return clamp01((db - reference + kLevelRangeDb) / kLevelRangeDb);
}

// Keep time: how many beats in a row must come on time before it fills in
// missed ones, how many it fills before giving up, how late a filled beat
// comes (so a real kick that is only a little late wins), and how early a hit
// may come and still count.
constexpr int kSteadyBeats = 4;
constexpr int kMostFills = 4;
constexpr float kFillLate = 0.06f;    // seconds
constexpr float kOnTime = 0.15f;      // of the interval, either side
constexpr float kTooEarly = 0.6f;     // of the interval

}  // namespace

BeatTuning& beatTuning() {
  static BeatTuning tuning;
  return tuning;
}

BeatThresholds beatThresholds(const BeatConfig& config, int sensitivity) {
  if (sensitivity < 1) sensitivity = 1;
  if (sensitivity > kBeatSensitivityLevels) sensitivity = kBeatSensitivityLevels;
  // Level:                            1      2      3     4      5
  static constexpr float kJump[] = {1.5f, 1.25f, 1.0f, 0.8f, 0.6f};
  static constexpr float kNear[] = {-2.0f, -1.0f, 0.0f, 1.5f, 3.0f};
  static constexpr float kQuiet[] = {5.0f, 2.5f, 0.0f, -3.0f, -6.0f};
  const int i = sensitivity - 1;
  return {config.jump * kJump[i], config.nearPeak + kNear[i], config.quietest + kQuiet[i]};
}

BeatTracker::BeatTracker(const BeatConfig& config)
    : config_(config),
      average_(averageConfig(config.averageTime)),
      bassGain_(gainConfig()),
      midGain_(gainConfig()),
      highGain_(gainConfig()),
      bass_(levelSmoothing()),
      mid_(levelSmoothing()),
      high_(levelSmoothing()) {
  reset();
}

void BeatTracker::reset() {
  average_.reset(-120.0f);
  peakDb_ = -120.0f;
  armed_ = true;
  beat_ = false;
  pulse_ = 0.0f;
  count_ = 0;
  sinceBeat_ = kLongestInterval;
  interval_ = kDefaultInterval;
  started_ = false;
  steady_ = 0;
  fills_ = 0;
  bassGain_.reset();
  midGain_.reset();
  highGain_.reset();
  bass_.reset();
  mid_.reset();
  high_.reset();
}

void BeatTracker::update(float dt, const AudioAnalyzer& audio) {
  update(dt, powerToDb(audio.bandPower(config_.bassLowHz, config_.bassHighHz)),
         powerToDb(audio.bandPower(250.0f, 2000.0f)), powerToDb(audio.bandPower(4000.0f, 8000.0f)));
}

void BeatTracker::update(float dt, float bassDb, float midDb, float highDb) {
  beat_ = false;
  if (!(dt >= 0.0f) || !std::isfinite(bassDb)) return;
  if (dt > 0.25f) dt = 0.25f;  // one long hitch must not wipe out the state

  if (!started_) {
    average_.reset(bassDb);
    started_ = true;
  }
  sinceBeat_ += dt;
  peakDb_ -= config_.peakFallRate * dt;

  const BeatTuning& tuning = beatTuning();
  const BeatThresholds bar = beatThresholds(config_, tuning.sensitivity);
  const bool keepingTime = tuning.keepTime && steady_ >= kSteadyBeats;

  const float above = bassDb - average_.value();
  if (above < bar.jump * 0.5f) armed_ = true;

  const bool kick = armed_ && above >= bar.jump && bassDb >= bar.quietest &&
                    bassDb >= peakDb_ - bar.nearPeak && sinceBeat_ >= config_.minInterval;
  if (kick && keepingTime && fills_ == 0 && sinceBeat_ < interval_ * kTooEarly) {
    armed_ = false;  // a hit between beats: not a beat while keeping time
    if (config_.pulseTime > 0.0f) pulse_ *= std::exp(-dt / config_.pulseTime);
  } else if (kick) {
    beat_ = true;
    armed_ = false;
    ++count_;
    if (sinceBeat_ < kLongestInterval) {
      const float off = std::fabs(sinceBeat_ - interval_);
      steady_ = (off <= interval_ * kOnTime || fills_ > 0) ? steady_ + 1 : 0;
    } else {
      steady_ = 0;
    }
    fills_ = 0;
    if (sinceBeat_ < kLongestInterval) {
      // Follow the tempo, but not one odd gap: a missed beat looks like a gap
      // twice as long, so it counts as two.
      float gap = sinceBeat_;
      if (gap > interval_ * 1.6f) gap *= 0.5f;
      interval_ += (gap - interval_) * 0.3f;
    }
    sinceBeat_ = 0.0f;
    pulse_ = 1.0f;
  } else if (keepingTime && fills_ < kMostFills && sinceBeat_ >= interval_ + kFillLate &&
             bassDb >= bar.quietest) {
    // The kick didn't come: play it anyway, keeping the beats in step.
    beat_ = true;
    ++count_;
    ++fills_;
    sinceBeat_ -= interval_;
    pulse_ = 1.0f;
  } else if (config_.pulseTime > 0.0f) {
    pulse_ *= std::exp(-dt / config_.pulseTime);
  }
  if (fills_ >= kMostFills || sinceBeat_ >= kLongestInterval) steady_ = 0;
  if (bassDb > peakDb_) peakDb_ = bassDb;
  average_.update(dt, bassDb);

  bass_.update(dt, levelOf(bassGain_, dt, bassDb));
  mid_.update(dt, levelOf(midGain_, dt, midDb));
  high_.update(dt, levelOf(highGain_, dt, highDb));
}

float BeatTracker::phase() const {
  if (interval_ <= 0.0f) return 1.0f;
  return clamp01(sinceBeat_ / interval_);
}

float BeatTracker::energy() const {
  return clamp01(0.5f * bass_.value() + 0.3f * mid_.value() + 0.2f * high_.value());
}

}  // namespace fx
