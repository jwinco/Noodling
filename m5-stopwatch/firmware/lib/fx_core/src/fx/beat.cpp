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
// The slowest tempo the clock keeps: 60 beats a minute.
constexpr float kSlowestBeat = 1.0f;
// Levels below this count as this, so silence doesn't make huge rises.
constexpr float kFloorDb = -100.0f;
// A stronger rise this soon after an onset is the same kick, better timed.
constexpr float kRefineFor = 0.07f;
// Quiet this long, in seconds, lets go of the beat.
constexpr float kLetGoAfter = 0.8f;
// How fast, in dB a second, the loudest bass of late is forgotten: slowly, so
// a long breakdown stays quiet next to the drop before it.
constexpr float kLoudestFall = 0.6f;

AutoGainConfig gainConfig() {
  AutoGainConfig c;
  c.quietest = -65.0f;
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
float floored(float db) { return db > kFloorDb ? db : kFloorDb; }

float levelOf(AutoGain& gain, float dt, float db) {
  const float reference = gain.update(dt, db);
  return clamp01((db - reference + kLevelRangeDb) / kLevelRangeDb);
}

// How far `now` has risen above the lower of the last two frames, in dB:
// a rise spread over two frames still counts in full. A rise counts for at
// most kMaxRiseDb: a kick lifts a band by about that much over the music,
// while a word spoken into a quiet room leaps out of silence by far more and
// must not outscore it.
constexpr float kSureDb = 7.0f;  // a rise that is a beat before the clock locks
constexpr float kMaxRiseDb = 15.0f;
float riseOf(float now, const float* prev0, const float* prev1) {
  const float before = *prev0 < *prev1 ? *prev0 : *prev1;
  const float rise = now - before;
  return rise <= 0.0f ? 0.0f : (rise < kMaxRiseDb ? rise : kMaxRiseDb);
}

}  // namespace

BeatTracker::BeatTracker(const BeatConfig& config)
    : config_(config),
      fluxMean_(averageConfig(config.fluxTime)),
      fluxDev_(averageConfig(config.fluxTime)),
      bassGain_(gainConfig()),
      midGain_(gainConfig()),
      highGain_(gainConfig()),
      bass_(levelSmoothing()),
      mid_(levelSmoothing()),
      high_(levelSmoothing()) {
  reset();
}

void BeatTracker::reset() {
  for (int f = 0; f < 2; ++f) {
    for (float& v : lowPrev_[f]) v = kFloorDb;
    for (float& v : voicePrev_[f]) v = kFloorDb;
    bassPrev_[f] = midPrev_[f] = kFloorDb;
  }
  frames_ = 0;
  fluxMean_.reset(0.0f);
  fluxDev_.reset(0.0f);
  peak_ = 0.0f;
  armed_ = true;
  beat_ = false;
  pulse_ = 0.0f;
  count_ = 0;
  now_ = 0.0f;
  sinceBeat_ = kLongestInterval;
  interval_ = kDefaultInterval;
  confidence_ = 0.0f;
  pointCount_ = 0;
  fitStart_ = 0.0f;
  next_ = 0;
  heardBits_ = 0;
  heardNext_ = false;
  recentCount_ = 0;
  onsetAt_ = -10.0f;
  onsetStrength_ = 0.0f;
  quietFor_ = 0.0f;
  loudest_ = -120.0f;
  bassGain_.reset();
  midGain_.reset();
  highGain_.reset();
  bass_.reset();
  mid_.reset();
  high_.reset();
}

void BeatTracker::update(float dt, const AudioAnalyzer& audio) {
  const float bassDb = powerToDb(audio.bandPower(config_.bassLowHz, config_.bassHighHz));
  const float midDb = powerToDb(audio.bandPower(250.0f, 2000.0f));
  const float highDb = powerToDb(audio.bandPower(4000.0f, 8000.0f));

  // The lows in three bands: thump, body and punch. A kick lifts all three
  // at once; a bass note mostly one.
  const float edges[kLowBands + 1] = {config_.bassLowHz, 90.0f, 160.0f, config_.bassHighHz};
  float rises[kLowBands];
  for (int g = 0; g < kLowBands; ++g) {
    const float db = floored(powerToDb(audio.bandPower(edges[g], edges[g + 1])));
    rises[g] = riseOf(db, &lowPrev_[0][g], &lowPrev_[1][g]);
    lowPrev_[1][g] = lowPrev_[0][g];
    lowPrev_[0][g] = db;
  }
  const float lowRise = (rises[0] + rises[1] + rises[2]) / 3.0f;

  // The voice band in a few groups, each spanning the same musical interval.
  float voiceRise = 0.0f;
  const float ratio = std::pow(config_.voiceHighHz / config_.voiceLowHz, 1.0f / kVoiceGroups);
  float lo = config_.voiceLowHz;
  for (int g = 0; g < kVoiceGroups; ++g) {
    const float hi = lo * ratio;
    const float db = floored(powerToDb(audio.bandPower(lo, hi)));
    voiceRise += riseOf(db, &voicePrev_[0][g], &voicePrev_[1][g]);
    voicePrev_[1][g] = voicePrev_[0][g];
    voicePrev_[0][g] = db;
    lo = hi;
  }
  voiceRise /= static_cast<float>(kVoiceGroups);

  step(dt, lowRise - config_.voiceWeight * voiceRise, bassDb, midDb, highDb);
}

void BeatTracker::update(float dt, float bassDb, float midDb, float highDb) {
  const float b = floored(bassDb), m = floored(midDb);
  const float lowRise = riseOf(b, &bassPrev_[0], &bassPrev_[1]);
  const float voiceRise = riseOf(m, &midPrev_[0], &midPrev_[1]);
  bassPrev_[1] = bassPrev_[0];
  bassPrev_[0] = b;
  midPrev_[1] = midPrev_[0];
  midPrev_[0] = m;
  step(dt, lowRise - config_.voiceWeight * voiceRise, bassDb, midDb, highDb);
}

void BeatTracker::land() {
  beat_ = true;
  ++count_;
  pulse_ = 1.0f;
  sinceBeat_ = 0.0f;
}

namespace {
int popcount8(uint8_t v) {
  int n = 0;
  for (; v; v &= static_cast<uint8_t>(v - 1)) ++n;
  return n;
}
}  // namespace

// Keeps a kick heard on beat number n (`replace`: in place of one already
// kept for that beat), dropping the oldest when full.
void BeatTracker::addPoint(int32_t n, float t, bool replace) {
  for (int i = 0; i < pointCount_; ++i) {
    if (points_[i].n == n) {
      // A second rise on the same beat moves it only if it is the stronger.
      if (replace) {
        points_[i].t = t;
        fit();
      }
      return;
    }
  }
  if (pointCount_ == kPoints) {
    for (int i = 1; i < kPoints; ++i) points_[i - 1] = points_[i];
    --pointCount_;
  }
  points_[pointCount_++] = {n, t};
  fit();
}

// The straight line through the kicks heard: its slope is the beat's length,
// and it says when each beat falls. One mistimed kick moves it only a little.
void BeatTracker::fit() {
  if (pointCount_ < 2) return;
  double sn = 0, st = 0;
  for (int i = 0; i < pointCount_; ++i) {
    sn += points_[i].n;
    st += points_[i].t;
  }
  const double mn = sn / pointCount_, mt = st / pointCount_;
  double snn = 0, snt = 0;
  for (int i = 0; i < pointCount_; ++i) {
    const double dn = points_[i].n - mn;
    snn += dn * dn;
    snt += dn * (points_[i].t - mt);
  }
  if (snn <= 0.0) return;
  float slope = static_cast<float>(snt / snn);
  if (slope < config_.minInterval) slope = config_.minInterval;
  if (slope > kSlowestBeat) slope = kSlowestBeat;
  interval_ = slope;
  fitStart_ = static_cast<float>(mt - slope * mn);
}

// Looks for a steady pace in the last few onsets: if they line up, the clock
// locks on, numbering them as beats (a gap of two beats counts as two).
bool BeatTracker::tryLock() {
  if (recentCount_ < 4) return false;
  // The shortest plausible gap is the beat.
  float beat = kSlowestBeat;
  for (int i = 1; i < recentCount_; ++i) {
    const float g = recent_[i] - recent_[i - 1];
    if (g >= config_.minInterval && g < beat) beat = g;
  }
  int32_t n[kRecent];
  n[0] = 0;
  int singles = 0;
  for (int i = 1; i < recentCount_; ++i) {
    const float g = recent_[i] - recent_[i - 1];
    const float beats = g / beat;
    const int whole = static_cast<int>(std::lround(beats));
    if (whole < 1 || whole > 2 || std::fabs(beats - whole) > 0.12f * whole) return false;
    if (whole == 1) ++singles;
    n[i] = n[i - 1] + whole;
  }
  if (singles < 2) return false;
  pointCount_ = 0;
  for (int i = 0; i < recentCount_; ++i) points_[pointCount_++] = {n[i], recent_[i]};
  fit();
  next_ = n[recentCount_ - 1] + 1;
  heardBits_ = 0x1F;  // five of eight: locked, and it takes four misses in a row to let go
  heardNext_ = true;
  confidence_ = popcount8(heardBits_) / 8.0f;
  return true;
}

// Keeps the times small, so they stay precise as floats in a long session.
void BeatTracker::wrapTime() {
  if (now_ < 600.0f) return;
  const float shift = 300.0f;
  now_ -= shift;
  fitStart_ -= shift;
  for (int i = 0; i < pointCount_; ++i) points_[i].t -= shift;
  for (int i = 0; i < recentCount_; ++i) recent_[i] -= shift;
}

void BeatTracker::step(float dt, float strength, float bassDb, float midDb, float highDb) {
  beat_ = false;
  if (!(dt >= 0.0f) || !std::isfinite(bassDb) || !std::isfinite(strength)) return;
  if (dt > 0.25f) dt = 0.25f;  // one long hitch must not wipe out the state
  ++frames_;
  now_ += dt;
  sinceBeat_ += dt;
  wrapTime();
  if (strength < 0.0f) strength = 0.0f;
  peak_ *= std::exp2(-dt / config_.peakHalfLife);

  // Is this frame an onset: a sharp rise in the lows that stands out?
  const float mean = fluxMean_.value();
  const float threshold = std::fmax(config_.floorDb, mean + config_.sensitivity * fluxDev_.value());
  // Loud enough to hold a beat: above the quietest, and not far under the
  // loudest bass of late (in a breakdown the kick is gone, and the hiss and
  // rustle left behind must not pass for one).
  loudest_ = std::fmax(bassDb, loudest_ - kLoudestFall * dt);
  const bool loud = bassDb >= config_.quietest && bassDb >= loudest_ - config_.belowLoudest;
  bool onset = false;
  bool refine = false;  // a stronger rise just after an onset: the real kick
  const float lastStrength = onsetStrength_;
  if (strength < threshold * 0.5f) armed_ = true;
  const bool strong = loud && strength >= threshold && strength >= peak_ * config_.nearPeak;
  if (frames_ > 2 && strong) {
    if (now_ - onsetAt_ < kRefineFor) {
      // Hard on the heels of the last onset: the same kick, unless stronger,
      // when it is the kick itself and the first was something before it.
      if (strength > onsetStrength_ * 1.25f) {
        refine = true;
        onsetAt_ = now_;
        onsetStrength_ = strength;
      }
      armed_ = false;
    } else if (armed_) {
      onset = true;
      armed_ = false;
      onsetAt_ = now_;
      onsetStrength_ = strength;
    }
  }
  if (strength > peak_) peak_ = strength;
  fluxDev_.update(dt, std::fabs(strength - mean));
  fluxMean_.update(dt, strength);

  // Silence or a breakdown that lasts: nothing to keep time with. A moment's
  // dip, as a rolling bass line makes, is not enough.
  quietFor_ = loud ? 0.0f : quietFor_ + dt;
  if (quietFor_ > kLetGoAfter) {
    heardBits_ = 0;
    confidence_ = 0.0f;
  }

  if (locked()) {
    const float p = interval_;
    if (onset) {
      // Which beat is this kick nearest to, and how far off is it?
      const int32_t n = static_cast<int32_t>(std::lround((now_ - fitStart_) / p));
      const float off = now_ - (fitStart_ + n * p);
      // A kick lands a little after the clock's beat, or just before it; a
      // rise well before it is something else (a bass note leading in).
      // When the last beat went unheard the clock may have slipped late, so
      // an earlier kick is welcome then.
      const float earliest = (heardBits_ & 1u) ? -0.1f : -0.25f;
      if (off >= earliest * p && off <= 0.22f * p) {
        addPoint(n, now_, false);
        if (n == next_) {  // a little early: play it now
          land();
          heardBits_ = static_cast<uint8_t>((heardBits_ << 1) | 1u);
          ++next_;
          heardNext_ = true;
        } else if (n == next_ - 1 && !heardNext_) {  // just after the clock played it
          heardBits_ |= 1u;
          heardNext_ = true;
        }
      }
      // Off the beat (a voice, a bass note, a snare): ignored.
    } else if (refine) {
      const int32_t n = static_cast<int32_t>(std::lround((now_ - fitStart_) / p));
      const float off = now_ - (fitStart_ + n * p);
      if (off >= -0.1f * p && off <= 0.22f * p) addPoint(n, now_, true);
    }
    if (!beat_ && now_ >= fitStart_ + next_ * interval_) {
      // The beat is due: play it, heard yet or not. A kick heard in the next
      // moment counts for it.
      land();
      heardBits_ = static_cast<uint8_t>(heardBits_ << 1);
      ++next_;
      heardNext_ = false;
    }
    confidence_ = popcount8(heardBits_) / 8.0f;
    if (!locked()) recentCount_ = 0;  // let go: start listening for a pace again
  } else if ((refine || onset) && recentCount_ > 0 && now_ - recent_[recentCount_ - 1] < 0.12f &&
             strength >= lastStrength) {
    // Right after the last beat and at least as strong: that one was a rise
    // leading into the kick, and this is the kick. Keep its time instead.
    recent_[recentCount_ - 1] = now_;
  } else if (onset && sinceBeat_ >= config_.minInterval) {
    // Not locked: every onset is a beat, and a steady run of them locks it.
    if (sinceBeat_ < kLongestInterval) {
      float gap = sinceBeat_;
      if (gap > interval_ * 1.6f && gap * 0.5f >= config_.minInterval) gap *= 0.5f;
      interval_ += (gap - interval_) * 0.4f;
    } else {
      recentCount_ = 0;  // after a break, start afresh
    }
    if (recentCount_ == kRecent) {
      for (int i = 1; i < kRecent; ++i) recent_[i - 1] = recent_[i];
      --recentCount_;
    }
    recent_[recentCount_++] = now_;
    // Until the rhythm is known, only a firm rise shows as a beat: hiss and
    // crowd noise flicker the lows by a few dB now and then.
    if (strength >= kSureDb) {
      land();
    } else {
      sinceBeat_ = 0.0f;
    }
    tryLock();
  }
  if (interval_ < config_.minInterval) interval_ = config_.minInterval;
  if (interval_ > kSlowestBeat) interval_ = kSlowestBeat;
  if (!beat_ && config_.pulseTime > 0.0f) pulse_ *= std::exp(-dt / config_.pulseTime);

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
