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

}  // namespace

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

  const float above = bassDb - average_.value();
  if (above < config_.jump * 0.5f) armed_ = true;

  if (armed_ && above >= config_.jump && bassDb >= config_.quietest &&
      bassDb >= peakDb_ - config_.nearPeak && sinceBeat_ >= config_.minInterval) {
    beat_ = true;
    armed_ = false;
    ++count_;
    if (sinceBeat_ < kLongestInterval) {
      // Follow the tempo, but not one odd gap: a missed beat looks like a gap
      // twice as long, so it counts as two.
      float gap = sinceBeat_;
      if (gap > interval_ * 1.6f) gap *= 0.5f;
      interval_ += (gap - interval_) * 0.3f;
    }
    sinceBeat_ = 0.0f;
    pulse_ = 1.0f;
  } else if (config_.pulseTime > 0.0f) {
    pulse_ *= std::exp(-dt / config_.pulseTime);
  }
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
