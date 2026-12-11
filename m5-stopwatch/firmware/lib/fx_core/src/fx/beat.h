// Finding the beat in music: when the kick drum lands, how fast the beats are
// coming, and how loud the lows, mids and highs are. No hardware or graphics
// dependencies, so it unit-tests on the host.
#pragma once

#include <cstdint>

#include "fx/ema.h"
#include "fx/meter.h"

namespace fx {

class AudioAnalyzer;  // fx/audio.h


struct BeatConfig {
  // The kick drum's band. Most of a kick's thump sits here, and little else.
  float bassLowHz = 40.0f;
  float bassHighHz = 90.0f;
  // How far, in dB, the bass must jump above its recent average to be a beat.
  float jump = 4.0f;
  // Time constant, in seconds, of the average that jump is measured from.
  float averageTime = 0.5f;
  // A beat must also come within this many dB of the loudest recent beats,
  // so a bass line under the kick does not count. That loudest level relaxes
  // by `peakFallRate` dB a second, so a quieter track is picked up again.
  float nearPeak = 6.0f;
  float peakFallRate = 3.0f;
  // Bass quieter than this, in dB, is never a beat: a silent room has none.
  float quietest = -55.0f;
  // The shortest gap between beats, in seconds. 0.3 s is 200 beats a minute.
  float minInterval = 0.3f;
  // Time constant, in seconds, of pulse() dying away after a beat.
  float pulseTime = 0.18f;
};

// Settings the owner picks on the watch (Settings, Beat). They apply to every
// BeatTracker at once, so no pattern has to know about them.
constexpr int kBeatSensitivityLevels = 5;
constexpr int kBeatSensitivityNormal = 3;  // exactly the tracker of update 35
struct BeatTuning {
  // 1 needs the biggest kick to flash, 5 the smallest. Changes how far the
  // bass must jump, how near the loudest recent beats it must come and how
  // quiet the room may be.
  int sensitivity = kBeatSensitivityNormal;
  // Once the kicks have come steadily for a while: a kick that doesn't come
  // when expected still gets its beat, a little late (up to four in a row),
  // and a hit well before the next beat is due is ignored.
  bool keepTime = false;
};
BeatTuning& beatTuning();

// The thresholds a sensitivity uses, from `config`'s (which level 3 keeps).
struct BeatThresholds {
  float jump, nearPeak, quietest;
};
BeatThresholds beatThresholds(const BeatConfig& config, int sensitivity);

// Feed it the sound once a frame and it says when a beat lands:
//  - beat() is true for the one update in which a beat begins.
//  - pulse() jumps to 1 on a beat and dies away, for things that throb.
//  - count() goes up by one each beat, for things that change every beat.
//  - interval() is the time between recent beats and phase() how far through
//    the current one the music is, for things that move in time with it.
//  - bass(), mid(), high() and energy() say how loud each part of the sound
//    is lately, 0 to 1, whether the room is quiet or loud.
//
// With no beat (silence, or a breakdown) pulse() falls to 0 and phase() sits
// at 1, so a pattern should keep moving on energy() and time alone.
class BeatTracker {
 public:
  explicit BeatTracker(const BeatConfig& config = BeatConfig());

  // Forgets everything: no beats yet, silence, 120 beats a minute.
  void reset();

  // Advances by `dt` seconds with the sound now as `audio` measures it.
  void update(float dt, const AudioAnalyzer& audio);

  // The same with the levels already measured, in dB: the bass band in
  // BeatConfig, the mids (about 250 Hz to 2 kHz) and the highs (above 4 kHz).
  void update(float dt, float bassDb, float midDb, float highDb);

  bool beat() const { return beat_; }
  float pulse() const { return pulse_; }
  uint32_t count() const { return count_; }
  float interval() const { return interval_; }
  float phase() const;

  float bass() const { return bass_.value(); }
  float mid() const { return mid_.value(); }
  float high() const { return high_.value(); }
  // The three together, weighted toward the bass.
  float energy() const;

 private:
  BeatConfig config_;
  Ema average_;            // the bass level the jump is measured from, dB
  float peakDb_ = -120.0f;  // the loudest recent beats, dB
  bool armed_ = true;      // the bass has fallen back since the last beat
  bool beat_ = false;
  float pulse_ = 0.0f;
  uint32_t count_ = 0;
  float sinceBeat_ = 0.0f;  // seconds
  float interval_ = 0.5f;   // seconds
  bool started_ = false;    // the average has been given a first level
  int steady_ = 0;          // beats in a row that came when expected
  int fills_ = 0;           // beats in a row filled in by keepTime

  AutoGain bassGain_, midGain_, highGain_;
  Ema bass_, mid_, high_;
};

}  // namespace fx
