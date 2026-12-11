// Finding the beat in music: when the kick drum lands, how fast the beats are
// coming, and how loud the lows, mids and highs are. No hardware or graphics
// dependencies, so it unit-tests on the host.
//
// How it works (update 36):
//  1. Onsets. Each frame it measures how sharply the lows (40 to 250 Hz: a
//     kick's thump and punch, in three bands) have just risen, in dB. A rise in the voice band (300 Hz to 2 kHz) counts against it,
//     so talking, which lifts both, scores far lower than a kick, which
//     lifts mostly the lows.
//  2. A threshold that follows the music: an onset must stand out from the
//     usual rises of the last couple of seconds, and come near the strongest
//     recent ones, so a busy bass line or a loud room doesn't set it off and
//     a quiet one still works.
//  3. A beat clock. Once a few beats have come at a steady pace it locks on
//     and keeps the beat going like a drummer would: a kick it misses is
//     played anyway, on time, and rises that land off the beat (a voice, a
//     bass note) are ignored. A run of beats it can't hear unlocks it again.
#pragma once

#include <cstdint>

#include "fx/ema.h"
#include "fx/meter.h"

namespace fx {

class AudioAnalyzer;  // fx/audio.h

struct BeatConfig {
  // Where kicks are looked for. The lower edge is the kick's thump, the upper
  // its punch: on the watch the codec used to cut much of the thump, and a
  // phone speaker can't play it, so the punch matters too.
  float bassLowHz = 40.0f;
  float bassHighHz = 250.0f;
  // The voice band, whose rises count against a beat.
  float voiceLowHz = 300.0f;
  float voiceHighHz = 2000.0f;
  float voiceWeight = 1.0f;  // dB taken off per dB the voice band rises
  // An onset must rise this many deviations above the usual rise of the
  // last `fluxTime` seconds, and by at least `floorDb` dB.
  float sensitivity = 1.6f;
  float floorDb = 4.0f;
  float fluxTime = 2.5f;
  // And come within this fraction of the strongest recent onsets, which
  // fade by half every `peakHalfLife` seconds.
  float nearPeak = 0.6f;
  float peakHalfLife = 1.5f;
  // Bass quieter than this, in dB, is never a beat: a silent room has none.
  float quietest = -72.0f;
  // Nor bass more than this many dB under the loudest bass of late: a
  // breakdown's leftovers.
  float belowLoudest = 18.0f;
  // The shortest gap between beats, in seconds. 0.3 s is 200 beats a minute.
  float minInterval = 0.3f;
  // Time constant, in seconds, of pulse() dying away after a beat.
  float pulseTime = 0.18f;
  // The beat clock locks on once its confidence (0 to 1) reaches this.
  float lockAt = 0.6f;
};

// Feed it the sound once a frame and it says when a beat lands:
//  - beat() is true for the one update in which a beat begins.
//  - pulse() jumps to 1 on a beat and dies away, for things that throb.
//  - count() goes up by one each beat, for things that change every beat.
//  - interval() is the time between recent beats and phase() how far through
//    the current one the music is, for things that move in time with it.
//  - bass(), mid(), high() and energy() say how loud each part of the sound
//    is lately, 0 to 1, whether the room is quiet or loud.
//  - locked() says the beat clock has the tempo and is keeping time.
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

  // The same with only the levels, in dB: the bass band, the mids and the
  // highs. The onset is then how sharply the bass level has risen, and the
  // voice how sharply the mids have.
  void update(float dt, float bassDb, float midDb, float highDb);

  bool beat() const { return beat_; }
  float pulse() const { return pulse_; }
  uint32_t count() const { return count_; }
  float interval() const { return interval_; }
  float phase() const;
  bool locked() const { return confidence_ >= config_.lockAt; }
  // How sure the beat clock is of the tempo, 0 to 1.
  float confidence() const { return confidence_; }

  float bass() const { return bass_.value(); }
  float mid() const { return mid_.value(); }
  float high() const { return high_.value(); }
  // The three together, weighted toward the bass.
  float energy() const;

  // How many bands the lows and the voice are split into.
  static constexpr int kLowBands = 3;
  static constexpr int kVoiceGroups = 6;

 private:
  // One frame's onset strength (dB of rise, after the voice is taken off) and
  // levels, from either update().
  void step(float dt, float strength, float bassDb, float midDb, float highDb);
  void land();  // a beat begins

  BeatConfig config_;
  // The last two frames' levels, per band, for measuring rises.
  float lowPrev_[2][kLowBands];
  float voicePrev_[2][kVoiceGroups];
  float bassPrev_[2];
  float midPrev_[2];
  int frames_ = 0;

  Ema fluxMean_, fluxDev_;  // the usual onset strength, and how much it varies
  float peak_ = 0.0f;       // the strongest recent onset
  bool armed_ = true;       // the strength has fallen back since the last onset
  float onsetAt_ = -10.0f;  // when the last onset was, and how strong
  float onsetStrength_ = 0.0f;
  float quietFor_ = 0.0f;   // seconds the bass has been too quiet for a beat
  float loudest_ = -120.0f; // the loudest bass of late, dB

  bool beat_ = false;
  float pulse_ = 0.0f;
  uint32_t count_ = 0;
  float now_ = 0.0f;         // seconds since reset, wrapped now and then
  float sinceBeat_ = 0.0f;   // seconds since the last beat, heard or kept
  float interval_ = 0.5f;    // seconds
  float confidence_ = 0.0f;  // of the beat clock

  // The beat clock: kicks heard on the beat, as (beat number, time), and the
  // straight line through them that says when each beat falls.
  static constexpr int kPoints = 8;
  struct Point { int32_t n; float t; };
  Point points_[kPoints];
  int pointCount_ = 0;
  float fitStart_ = 0.0f;    // when beat number 0 falls, by the line
  int32_t next_ = 0;         // the number of the next beat to play
  uint8_t heardBits_ = 0;    // of the last 8 beats played, which were heard
  bool heardNext_ = false;   // a kick has been heard for beat next_ - 1
  // Unlocked: the last few onsets, for finding a steady pace.
  static constexpr int kRecent = 5;
  float recent_[kRecent];
  int recentCount_ = 0;
  void addPoint(int32_t n, float t, bool replace);
  void fit();
  bool tryLock();
  void wrapTime();

  AutoGain bassGain_, midGain_, highGain_;
  Ema bass_, mid_, high_;
};

}  // namespace fx
