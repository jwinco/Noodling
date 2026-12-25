#include "fx/sound.h"

#include <cmath>

namespace fx {

namespace {

constexpr float kPi = 3.14159265f;
constexpr float kTwoPi = 6.2831853f;

// Update 32: sin of an angle brought back to 0..2 pi first. The watch's sinf
// takes a slow path (__kernel_rem_pio2f) for angles past about 200, and the
// tunes' overtones reach 2000 and more: making a song then took long enough
// to set off the watchdog (the owner's crash on update 30, decoded from its
// core dump). Same sound, a few times quicker.
inline float wsin(float x) {
  if (x >= 0.0f && x < kTwoPi) return std::sin(x);
  return std::sin(x - kTwoPi * std::floor(x / kTwoPi));
}
constexpr float kRate = static_cast<float>(kSoundRate);
constexpr float kPeak = 0.66f;  // of full scale, at the loudest

// Times are in seconds. Everything is mixed straight into the 16-bit output:
// each part is added on, scaled so that 1 comes to kPeak of full scale, and
// held at the limits if parts pile up (they are set quiet enough not to).
enum class Wave { Sine, Soft, Reed, Bell, Box };

struct Mix {
  int16_t* buf;
  size_t len;  // samples available
  size_t used = 0;
  uint32_t noise = 22222u;

  float rnd() {  // -1 to 1
    noise ^= noise << 13;
    noise ^= noise >> 17;
    noise ^= noise << 5;
    return (noise & 0xffffff) / 8388607.5f - 1.0f;
  }

  void put(size_t i, float v) {
    if (i >= len) return;
    // A short fade in at the very start, so nothing begins with a click.
    if (i < 64) v *= i / 64.0f;
    const long s = buf[i] + std::lround(v * kPeak * 32767.0f);
    buf[i] = static_cast<int16_t>(s > 32767 ? 32767 : (s < -32767 ? -32767 : s));
    if (i + 1 > used) used = i + 1;
  }
};

float wave(Wave w, float phase, float age) {
  const float s = wsin(phase);
  switch (w) {
    case Wave::Sine: return s;
    case Wave::Soft: return 0.8f * s + 0.25f * wsin(2.0f * phase) + 0.1f * wsin(3.0f * phase);
    case Wave::Reed: return std::tanh(2.2f * s) * 0.8f;
    case Wave::Bell:
      return 0.7f * s + 0.35f * wsin(2.76f * phase) * std::exp(-age * 9.0f) +
             0.2f * wsin(5.4f * phase) * std::exp(-age * 18.0f);
    case Wave::Box:  // a music box: a bright strike that rings away
      return 0.75f * s + 0.3f * wsin(2.0f * phase) * std::exp(-age * 6.0f) +
             0.18f * wsin(4.0f * phase) * std::exp(-age * 14.0f);
  }
  return s;
}

struct Tone {
  float f0 = 440.0f, f1 = 440.0f;  // frequency at the start and end (slides between, evenly in pitch)
  float amp = 0.5f;
  Wave shape = Wave::Soft;
  float attack = 0.01f, release = 0.05f;
  float decay = 0.0f;               // per second, an extra dying away
  float vibrato = 0.0f, vibRate = 6.0f;  // depth in semitones
  float bend = 0.0f;                // a quick rise at the very start, in semitones
};

void tone(Mix& m, float t0, float dur, const Tone& t) {
  if (dur <= 0.0f) return;
  const size_t start = static_cast<size_t>(t0 * kRate);
  const size_t n = static_cast<size_t>(dur * kRate);
  float phase = 0.0f;
  const float ratio = std::log(t.f1 / t.f0);
  for (size_t i = 0; i < n; ++i) {
    const float age = i / kRate, x = static_cast<float>(i) / n;
    float semis = t.vibrato * wsin(kTwoPi * t.vibRate * age) - t.bend * std::exp(-age * 40.0f);
    const float f = t.f0 * std::exp(ratio * x) * std::exp2(semis / 12.0f);
    phase += kTwoPi * f / kRate;
    if (phase > kTwoPi * 64.0f) phase -= kTwoPi * 64.0f;
    float env = 1.0f;
    if (age < t.attack) env = age / t.attack;
    const float left = dur - age;
    if (left < t.release) env *= left / t.release;
    if (t.decay > 0.0f) env *= std::exp(-age * t.decay);
    m.put(start + i, t.amp * env * wave(t.shape, phase, age));
  }
}

// Noise through a simple low-pass filter (higher `bright`, brighter), with an
// optional wobble in loudness at `wobble` times a second.
void hiss(Mix& m, float t0, float dur, float amp, float bright, float attack, float release, float wobble = 0.0f,
          float wobbleDepth = 0.0f) {
  const size_t start = static_cast<size_t>(t0 * kRate);
  const size_t n = static_cast<size_t>(dur * kRate);
  float lp = 0.0f;
  for (size_t i = 0; i < n; ++i) {
    const float age = i / kRate;
    lp += bright * (m.rnd() - lp);
    float env = 1.0f;
    if (age < attack) env = age / attack;
    const float left = dur - age;
    if (left < release) env *= left / release;
    if (wobble > 0.0f) env *= 1.0f - wobbleDepth * (0.5f + 0.5f * wsin(kTwoPi * wobble * age));
    m.put(start + i, amp * env * lp * (1.0f / (0.15f + bright)));
  }
}

float midi(float note) { return 440.0f * std::exp2((note - 69.0f) / 12.0f); }

// A tune: notes as (MIDI note, beats). A note of 0 is a rest.
struct Note {
  uint8_t note;
  float beats;
};

constexpr Note kJingle[] = {
    {64, 1}, {64, 1}, {64, 2}, {64, 1}, {64, 1}, {64, 2}, {64, 1}, {67, 1}, {60, 1.5f}, {62, 0.5f}, {64, 4},
    {65, 1}, {65, 1}, {65, 1.5f}, {65, 0.5f}, {65, 1}, {64, 1}, {64, 1}, {64, 0.5f}, {64, 0.5f},
    {67, 1}, {67, 1}, {65, 1}, {62, 1}, {60, 4},
};
constexpr Note kTwinkle[] = {
    {60, 1}, {60, 1}, {67, 1}, {67, 1}, {69, 1}, {69, 1}, {67, 2},
    {65, 1}, {65, 1}, {64, 1}, {64, 1}, {62, 1}, {62, 1}, {60, 2},
};
constexpr Note kLullaby[] = {
    {64, 0.5f}, {64, 0.5f}, {67, 2}, {64, 0.5f}, {64, 0.5f}, {67, 2}, {64, 0.5f}, {67, 0.5f}, {72, 1}, {71, 1.5f},
    {69, 0.5f}, {69, 1}, {67, 1}, {62, 0.5f}, {64, 0.5f}, {65, 1}, {62, 1}, {62, 0.5f}, {64, 0.5f}, {65, 2},
    {62, 0.5f}, {65, 0.5f}, {71, 0.5f}, {69, 0.5f}, {67, 1}, {71, 1}, {72, 3},
};
constexpr Note kBirthday[] = {
    {67, 0.75f}, {67, 0.25f}, {69, 1}, {67, 1}, {72, 1}, {71, 2},
    {67, 0.75f}, {67, 0.25f}, {69, 1}, {67, 1}, {74, 1}, {72, 2},
    {67, 0.75f}, {67, 0.25f}, {79, 1}, {76, 1}, {72, 1}, {71, 1}, {69, 1},
    {77, 0.75f}, {77, 0.25f}, {76, 1}, {72, 1}, {74, 1}, {72, 2},
};

struct Tune {
  const Note* notes;
  size_t count;
  float bpm;
  Wave shape;
  float shift;  // semitones
};

Tune tuneOf(Sound s) {
  switch (s) {
    case Sound::JingleBells: return {kJingle, sizeof(kJingle) / sizeof(Note), 200.0f, Wave::Bell, 12.0f};
    case Sound::Twinkle: return {kTwinkle, sizeof(kTwinkle) / sizeof(Note), 130.0f, Wave::Box, 12.0f};
    case Sound::Lullaby: return {kLullaby, sizeof(kLullaby) / sizeof(Note), 96.0f, Wave::Box, 12.0f};
    case Sound::Birthday: return {kBirthday, sizeof(kBirthday) / sizeof(Note), 120.0f, Wave::Soft, 5.0f};
    default: return {nullptr, 0, 120.0f, Wave::Sine, 0.0f};
  }
}

float tuneSeconds(const Tune& t) {
  float beats = 0.0f;
  for (size_t i = 0; i < t.count; ++i) beats += t.notes[i].beats;
  return beats * 60.0f / t.bpm + 0.8f;  // and the last note's ring
}

void playTune(Mix& m, const Tune& t, float pitch) {
  const float beat = 60.0f / t.bpm;
  float at = 0.02f;
  for (size_t i = 0; i < t.count; ++i) {
    const Note& n = t.notes[i];
    const float len = n.beats * beat;
    if (n.note != 0) {
      Tone k;
      k.f0 = k.f1 = midi(n.note + t.shift) * pitch;
      k.shape = t.shape;
      k.amp = 0.5f;
      k.attack = t.shape == Wave::Soft ? 0.02f : 0.004f;
      k.decay = t.shape == Wave::Soft ? 0.8f : 2.2f;
      k.release = 0.08f;
      k.vibrato = t.shape == Wave::Soft ? 0.15f : 0.0f;
      const bool last = i + 1 == t.count;
      tone(m, at, (t.shape == Wave::Soft ? len * 0.92f : len + 0.35f) + (last ? 0.6f : 0.0f), k);
    }
    at += len;
  }
}

// Seconds each sound runs at pitch 1.
float seconds(Sound s) {
  switch (s) {
    case Sound::Chirp: return 0.3f;
    case Sound::Hello: return 0.55f;
    case Sound::Purr: return 1.6f;
    case Sound::Giggle: return 0.9f;
    case Sound::Munch: return 0.75f;
    case Sound::Gulp: return 0.8f;
    case Sound::Yawn: return 1.5f;
    case Sound::Snore: return 2.4f;
    case Sound::Boing: return 0.6f;
    case Sound::Crack: return 0.18f;
    case Sound::Hatch: return 1.3f;
    case Sound::Whimper: return 0.9f;
    case Sound::Dizzy: return 1.1f;
    case Sound::Pop: return 0.12f;
    case Sound::Sparkle: return 0.8f;
    case Sound::Tada: return 1.3f;
    case Sound::Ding: return 0.75f;
    case Sound::Meow: return 0.75f;
    case Sound::MeowHello: return 0.85f;
    case Sound::Woof: return 0.45f;
    case Sound::Ruff: return 0.55f;
    case Sound::Howl: return 2.2f;
    case Sound::Puff: return 0.55f;
    case Sound::Flick: return 0.6f;
    case Sound::UhOh: return 0.6f;
    case Sound::Tick: return 0.03f;
    case Sound::JingleBells:
    case Sound::Twinkle:
    case Sound::Lullaby:
    case Sound::Birthday: return tuneSeconds(tuneOf(s));
    case Sound::kCount: break;
  }
  return 0.1f;
}

void make(Mix& m, Sound s, float p, uint32_t seed) {
  const float vary = 1.0f + 0.06f * ((seed % 7) / 3.0f - 1.0f);  // a little different each time
  p *= vary;
  Tone t;
  switch (s) {
    case Sound::Chirp:
      t.shape = Wave::Soft, t.amp = 0.55f, t.vibrato = 0.3f, t.vibRate = 18.0f;
      t.f0 = 1300 * p, t.f1 = 1800 * p;
      tone(m, 0.0f, 0.11f, t);
      t.f0 = 1700 * p, t.f1 = 2300 * p;
      tone(m, 0.14f, 0.14f, t);
      break;
    case Sound::Hello:
      t.shape = Wave::Soft, t.amp = 0.55f, t.vibrato = 0.4f, t.vibRate = 9.0f;
      t.f0 = 700 * p, t.f1 = 1100 * p, t.bend = 2.0f;
      tone(m, 0.0f, 0.17f, t);
      t.f0 = 1000 * p, t.f1 = 1500 * p, t.release = 0.15f;
      tone(m, 0.2f, 0.33f, t);
      break;
    case Sound::Purr:
      // A low hum that rolls about 24 times a second, with breath on top.
      t.shape = Wave::Reed, t.amp = 0.45f, t.attack = 0.15f, t.release = 0.35f;
      t.f0 = 95 * p, t.f1 = 85 * p;
      for (int i = 0; i < 2; ++i) {
        const float t0 = i * 0.8f;
        const size_t start = static_cast<size_t>(t0 * kRate), n = static_cast<size_t>(0.75f * kRate);
        float phase = 0.0f;
        for (size_t k = 0; k < n; ++k) {
          const float age = k / kRate;
          phase += kTwoPi * (t.f0 * (i ? 0.94f : 1.0f)) / kRate;
          float env = std::fmin(1.0f, age / 0.12f) * std::fmin(1.0f, (0.75f - age) / 0.25f);
          const float roll = 0.35f + 0.65f * std::fabs(wsin(kPi * 24.0f * age));
          m.put(start + k, 0.5f * env * roll * wave(Wave::Reed, phase, age));
        }
        hiss(m, t0, 0.75f, 0.12f, 0.08f, 0.15f, 0.3f, 24.0f, 0.8f);
      }
      break;
    case Sound::Giggle:
      t.shape = Wave::Soft, t.amp = 0.5f, t.vibrato = 0.5f, t.vibRate = 30.0f, t.release = 0.03f;
      for (int i = 0; i < 6; ++i) {
        const float f = (1500.0f - i * 90.0f) * p;
        t.f0 = f * 1.15f, t.f1 = f * 0.9f;
        tone(m, i * 0.14f, 0.09f, t);
      }
      break;
    case Sound::Munch:
      for (int i = 0; i < 3; ++i) {
        hiss(m, i * 0.24f, 0.09f, 0.55f, 0.6f, 0.003f, 0.06f);
        t.shape = Wave::Sine, t.amp = 0.3f, t.f0 = 300 * p, t.f1 = 160 * p, t.release = 0.04f;
        tone(m, i * 0.24f, 0.07f, t);
      }
      break;
    case Sound::Gulp:
      t.shape = Wave::Sine, t.amp = 0.6f, t.release = 0.05f, t.attack = 0.005f;
      for (int i = 0; i < 3; ++i) {
        t.f0 = 520 * p, t.f1 = 190 * p;
        tone(m, i * 0.26f, 0.13f, t);
      }
      break;
    case Sound::Yawn:
      t.shape = Wave::Soft, t.amp = 0.45f, t.attack = 0.2f, t.release = 0.5f, t.vibrato = 0.25f, t.vibRate = 5.0f;
      t.f0 = 330 * p, t.f1 = 560 * p;
      tone(m, 0.0f, 0.6f, t);
      t.attack = 0.02f, t.f0 = 560 * p, t.f1 = 220 * p;
      tone(m, 0.58f, 0.9f, t);
      hiss(m, 0.0f, 1.4f, 0.08f, 0.12f, 0.3f, 0.6f);
      break;
    case Sound::Snore:
      hiss(m, 0.0f, 1.0f, 0.4f, 0.05f, 0.4f, 0.5f, 30.0f, 0.6f);
      t.shape = Wave::Reed, t.amp = 0.18f, t.f0 = 80 * p, t.f1 = 70 * p, t.attack = 0.4f, t.release = 0.5f;
      tone(m, 0.0f, 1.0f, t);
      hiss(m, 1.25f, 1.1f, 0.22f, 0.25f, 0.2f, 0.8f);
      break;
    case Sound::Boing: {
      const size_t n = static_cast<size_t>(0.6f * kRate);
      float phase = 0.0f;
      for (size_t k = 0; k < n; ++k) {
        const float age = k / kRate;
        const float f = (180.0f + 260.0f * std::exp(-age * 5.0f) * (1.0f + 0.5f * wsin(kTwoPi * 14.0f * age))) * p;
        phase += kTwoPi * f / kRate;
        m.put(k, 0.55f * std::exp(-age * 4.0f) * std::fmin(1.0f, age / 0.005f) * wsin(phase));
      }
      break;
    }
    case Sound::Crack:
      hiss(m, 0.0f, 0.05f, 0.7f, 0.9f, 0.001f, 0.04f);
      hiss(m, 0.07f, 0.09f, 0.4f, 0.7f, 0.001f, 0.08f);
      break;
    case Sound::Hatch:
      hiss(m, 0.0f, 0.08f, 0.6f, 0.9f, 0.001f, 0.06f);
      t.shape = Wave::Bell, t.amp = 0.35f, t.decay = 4.0f, t.attack = 0.003f, t.release = 0.1f;
      for (int i = 0; i < 5; ++i) {
        static constexpr float kUp[] = {72, 76, 79, 84, 88};
        t.f0 = t.f1 = midi(kUp[i]) * p;
        tone(m, 0.1f + i * 0.08f, 0.5f, t);
      }
      t = Tone();
      t.shape = Wave::Soft, t.amp = 0.5f, t.vibrato = 0.3f, t.vibRate = 16.0f;
      t.f0 = 1200 * p, t.f1 = 1900 * p;
      tone(m, 0.85f, 0.16f, t);
      t.f0 = 1600 * p, t.f1 = 2200 * p;
      tone(m, 1.05f, 0.2f, t);
      break;
    case Sound::Whimper:
      t.shape = Wave::Soft, t.amp = 0.4f, t.vibrato = 0.6f, t.vibRate = 7.0f, t.attack = 0.05f, t.release = 0.2f;
      t.f0 = 900 * p, t.f1 = 600 * p;
      tone(m, 0.0f, 0.35f, t);
      t.f0 = 750 * p, t.f1 = 450 * p;
      tone(m, 0.4f, 0.5f, t);
      break;
    case Sound::Dizzy:
      t.shape = Wave::Sine, t.amp = 0.45f, t.vibrato = 3.0f, t.vibRate = 5.0f, t.attack = 0.05f, t.release = 0.3f;
      t.f0 = 600 * p, t.f1 = 400 * p;
      tone(m, 0.0f, 1.1f, t);
      break;
    case Sound::Pop:
      t.shape = Wave::Sine, t.amp = 0.6f, t.f0 = 400 * p, t.f1 = 1400 * p, t.attack = 0.002f, t.release = 0.04f;
      tone(m, 0.0f, 0.06f, t);
      hiss(m, 0.0f, 0.03f, 0.25f, 0.8f, 0.001f, 0.02f);
      break;
    case Sound::Sparkle:
      t.shape = Wave::Bell, t.amp = 0.28f, t.decay = 5.0f, t.attack = 0.002f, t.release = 0.1f;
      for (int i = 0; i < 6; ++i) {
        static constexpr float kNotes[] = {84, 88, 91, 96, 91, 100};
        t.f0 = t.f1 = midi(kNotes[(i + seed) % 6]) * p;
        tone(m, i * 0.07f, 0.4f, t);
      }
      break;
    case Sound::Tada: {
      // Update 16 (the owner: a success should end with "that uptick ring"):
      // three quick bells running up a chord, then a high one that rings on,
      // with a sparkle over it. The classic "you got it" shape.
      t.shape = Wave::Bell, t.amp = 0.4f, t.attack = 0.002f, t.release = 0.06f, t.decay = 7.0f;
      static constexpr float kUp[] = {72, 76, 79};
      for (int i = 0; i < 3; ++i) {
        t.f0 = t.f1 = midi(kUp[i]) * p;
        tone(m, i * 0.075f, 0.2f, t);
      }
      t.amp = 0.55f, t.decay = 2.6f, t.release = 0.3f, t.vibrato = 0.08f;
      t.f0 = t.f1 = midi(84) * p;
      tone(m, 0.24f, 1.05f, t);
      t.amp = 0.25f, t.f0 = t.f1 = midi(91) * p;  // the fifth above, for shine
      tone(m, 0.24f, 0.9f, t);
      t.amp = 0.16f, t.decay = 6.0f, t.vibrato = 0.0f;
      for (int i = 0; i < 3; ++i) {
        static constexpr float kShine[] = {96, 100, 103};
        t.f0 = t.f1 = midi(kShine[i]) * p;
        tone(m, 0.32f + i * 0.06f, 0.35f, t);
      }
      break;
    }
    case Sound::Ding:
      // "Yes!": a bell, then one a fifth higher that rings on.
      t.shape = Wave::Bell, t.amp = 0.45f, t.attack = 0.002f, t.release = 0.05f, t.decay = 8.0f;
      t.f0 = t.f1 = midi(81) * p;
      tone(m, 0.0f, 0.12f, t);
      t.amp = 0.55f, t.decay = 3.5f, t.release = 0.25f;
      t.f0 = t.f1 = midi(88) * p;
      tone(m, 0.09f, 0.65f, t);
      t.amp = 0.18f, t.f0 = t.f1 = midi(100) * p;
      tone(m, 0.09f, 0.4f, t);
      break;
    case Sound::Meow:
      // A plain cat's "mee-ow": a reedy voice that opens up, then slides
      // down, with a softer top and a little breath.
      t.shape = Wave::Reed, t.amp = 0.42f, t.attack = 0.04f, t.release = 0.08f, t.vibrato = 0.2f, t.vibRate = 7.0f;
      t.f0 = 620 * p, t.f1 = 900 * p;
      tone(m, 0.0f, 0.22f, t);
      t.attack = 0.01f, t.release = 0.25f, t.f0 = 900 * p, t.f1 = 480 * p;
      tone(m, 0.2f, 0.45f, t);
      t.shape = Wave::Soft, t.amp = 0.22f, t.f0 = 1240 * p, t.f1 = 1800 * p, t.attack = 0.04f, t.release = 0.05f;
      tone(m, 0.0f, 0.22f, t);
      t.f0 = 1800 * p, t.f1 = 960 * p, t.release = 0.25f;
      tone(m, 0.2f, 0.45f, t);
      hiss(m, 0.05f, 0.55f, 0.04f, 0.3f, 0.1f, 0.3f);
      break;
    case Sound::MeowHello:
      // Lady's two-syllable "mow-mow" that sounds almost like "hel-lo" (the
      // owner, update 20): a short first "mow" that lifts a little, a tiny
      // gap, then a longer second one that rises and falls away, as "lo"
      // does. A reedy voice with a softer top and a little breath.
      for (int part = 0; part < 2; ++part) {
        const float at = part == 0 ? 0.0f : 0.24f, len = part == 0 ? 0.17f : 0.4f;
        const float a0 = part == 0 ? 560.0f : 700.0f, peak = part == 0 ? 720.0f : 960.0f, end = part == 0 ? 690.0f : 520.0f;
        // Up to the peak, then down to the end; the "m" opens with a soft start.
        t.shape = Wave::Reed, t.amp = part == 0 ? 0.36f : 0.42f, t.attack = 0.03f, t.release = 0.03f;
        t.vibrato = 0.15f, t.vibRate = 7.0f, t.f0 = a0 * p, t.f1 = peak * p;
        tone(m, at, len * 0.4f, t);
        t.attack = 0.005f, t.release = part == 0 ? 0.05f : 0.2f, t.f0 = peak * p, t.f1 = end * p;
        tone(m, at + len * 0.38f, len * 0.62f, t);
        t.shape = Wave::Soft, t.amp = 0.2f, t.attack = 0.03f, t.release = 0.03f, t.f0 = a0 * 2.0f * p,
        t.f1 = peak * 2.0f * p;
        tone(m, at, len * 0.4f, t);
        t.attack = 0.005f, t.release = part == 0 ? 0.05f : 0.2f, t.f0 = peak * 2.0f * p, t.f1 = end * 2.0f * p;
        tone(m, at + len * 0.38f, len * 0.62f, t);
        hiss(m, at + 0.02f, len, 0.04f, 0.3f, 0.05f, 0.2f);
      }
      break;
    case Sound::Woof:
      // A friendly big dog: a low chesty voice that jumps up and drops,
      // with a puff of breath at the start.
      t.shape = Wave::Reed, t.amp = 0.5f, t.attack = 0.01f, t.release = 0.12f, t.vibrato = 0.0f;
      t.f0 = 210 * p, t.f1 = 330 * p;
      tone(m, 0.0f, 0.09f, t);
      t.attack = 0.004f, t.f0 = 330 * p, t.f1 = 190 * p;
      tone(m, 0.08f, 0.24f, t);
      t.shape = Wave::Soft, t.amp = 0.25f, t.f0 = 640 * p, t.f1 = 420 * p, t.attack = 0.01f, t.release = 0.1f;
      tone(m, 0.02f, 0.28f, t);
      hiss(m, 0.0f, 0.12f, 0.18f, 0.5f, 0.005f, 0.08f);
      break;
    case Sound::Ruff:
      // Two quick, higher happy barks.
      for (int i = 0; i < 2; ++i) {
        const float at = i * 0.24f, up = i == 0 ? 1.0f : 1.08f;
        t.shape = Wave::Reed, t.amp = 0.42f, t.attack = 0.006f, t.release = 0.07f;
        t.f0 = 300 * p * up, t.f1 = 460 * p * up;
        tone(m, at, 0.06f, t);
        t.f0 = 460 * p * up, t.f1 = 280 * p * up;
        tone(m, at + 0.05f, 0.12f, t);
        t.shape = Wave::Soft, t.amp = 0.2f, t.f0 = 900 * p * up, t.f1 = 600 * p * up;
        tone(m, at, 0.16f, t);
        hiss(m, at, 0.06f, 0.14f, 0.5f, 0.003f, 0.04f);
      }
      break;
    case Sound::Howl:
      // Timber's howl (the owner): his lips curl into a little "oo" first,
      // then it opens up into a long rising "aroooo" that wavers and fades.
      t.shape = Wave::Soft, t.amp = 0.3f, t.attack = 0.08f, t.release = 0.08f, t.vibrato = 0.1f, t.vibRate = 5.0f;
      t.f0 = 300 * p, t.f1 = 360 * p;
      tone(m, 0.0f, 0.35f, t);  // the little "oo"
      t.shape = Wave::Reed, t.amp = 0.45f, t.attack = 0.15f, t.release = 0.7f, t.vibrato = 0.25f, t.vibRate = 5.5f;
      t.f0 = 360 * p, t.f1 = 620 * p;
      tone(m, 0.3f, 0.5f, t);  // opening up
      t.attack = 0.02f, t.f0 = 620 * p, t.f1 = 520 * p;
      tone(m, 0.78f, 1.4f, t);  // the long "rooooo"
      t.shape = Wave::Soft, t.amp = 0.22f, t.attack = 0.15f, t.release = 0.7f, t.f0 = 720 * p, t.f1 = 1240 * p;
      tone(m, 0.3f, 0.5f, t);
      t.attack = 0.02f, t.f0 = 1240 * p, t.f1 = 1040 * p;
      tone(m, 0.78f, 1.4f, t);
      hiss(m, 0.3f, 1.6f, 0.025f, 0.3f, 0.2f, 0.6f);
      break;
    case Sound::UhOh:
      t.shape = Wave::Soft, t.amp = 0.5f, t.attack = 0.02f, t.release = 0.08f, t.bend = 1.5f;
      t.f0 = t.f1 = midi(72) * p;
      tone(m, 0.0f, 0.22f, t);
      t.f0 = midi(67) * p, t.f1 = midi(66) * p, t.release = 0.15f;
      tone(m, 0.26f, 0.32f, t);
      break;
    case Sound::Tick:
      hiss(m, 0.0f, 0.02f, 0.3f, 0.8f, 0.001f, 0.015f);
      break;
    case Sound::Puff:  // a breath: dark noise swelling then trailing off, a brighter "f" on top
      hiss(m, 0.0f, 0.5f, 0.55f, 0.12f, 0.05f, 0.32f, 9.0f, 0.15f);
      hiss(m, 0.02f, 0.3f, 0.22f, 0.55f, 0.04f, 0.2f);
      break;
    case Sound::Flick:  // click, the wheel's rasp, then the flame catching
      hiss(m, 0.0f, 0.015f, 0.7f, 0.95f, 0.001f, 0.01f);
      hiss(m, 0.02f, 0.13f, 0.4f, 0.85f, 0.005f, 0.05f, 70.0f, 0.8f);
      hiss(m, 0.16f, 0.42f, 0.5f, 0.08f, 0.03f, 0.3f);
      t.shape = Wave::Sine, t.amp = 0.25f, t.f0 = 110 * p, t.f1 = 70 * p, t.attack = 0.02f, t.release = 0.25f;
      tone(m, 0.16f, 0.35f, t);
      break;
    case Sound::JingleBells:
    case Sound::Twinkle:
    case Sound::Lullaby:
    case Sound::Birthday: playTune(m, tuneOf(s), p / vary); break;
    case Sound::kCount: break;
  }
}

// Fades out the last few milliseconds, so nothing stops with a click.
size_t finish(Mix& m) {
  const size_t edge = m.used < 64 ? m.used : 64;
  for (size_t k = 0; k < edge; ++k) {
    const size_t i = m.used - 1 - k;
    m.buf[i] = static_cast<int16_t>(m.buf[i] * (static_cast<float>(k) / edge));
  }
  return m.used;
}

// Babble: each vowel is a syllable. Its letters set the pitch and the
// "mouth" (a second tone above the first that makes it sound like a vowel).
bool isVowel(char c) {
  c = static_cast<char>(c | 0x20);
  return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y';
}

float vowelMouth(char c) {
  switch (c | 0x20) {
    case 'a': return 2.2f;
    case 'e': return 3.4f;
    case 'i': return 4.6f;
    case 'o': return 1.7f;
    case 'u': return 1.4f;
    default: return 3.0f;
  }
}

}  // namespace

size_t soundMaxLength() {
  float longest = 0.0f;
  for (int i = 0; i < static_cast<int>(Sound::kCount); ++i) longest = std::fmax(longest, seconds(static_cast<Sound>(i)));
  return static_cast<size_t>((longest / 0.85f + 0.1f) * kRate);  // room for low pitches
}

size_t soundLength(Sound s) { return static_cast<size_t>((seconds(s) + 0.02f) * kRate); }

size_t renderSound(Sound s, float pitch, uint32_t seed, int16_t* out, size_t max) {
  if (out == nullptr || max == 0 || s >= Sound::kCount) return 0;
  if (pitch < 0.5f) pitch = 0.5f;
  if (pitch > 2.0f) pitch = 2.0f;
  const size_t clear = std::fmin(static_cast<float>(max), (seconds(s) / 0.85f + 0.05f) * kRate);
  for (size_t i = 0; i < clear; ++i) out[i] = 0;
  Mix m{out, clear};
  m.noise = 22222u + seed * 7919u;
  make(m, s, pitch, seed);
  return finish(m);
}

size_t renderBabble(const char* text, float pitch, int16_t* out, size_t max) {
  if (out == nullptr || max == 0 || text == nullptr) return 0;
  if (pitch < 0.5f) pitch = 0.5f;
  if (pitch > 2.0f) pitch = 2.0f;
  size_t syllables = 0, letters = 0;
  for (const char* c = text; *c; ++c) {
    if (isVowel(*c) && (c == text || !isVowel(c[-1]))) ++syllables;
    ++letters;
  }
  const float step = 0.11f;
  const size_t clear = std::fmin(static_cast<float>(max), (syllables * step + 0.3f) * kRate);
  for (size_t i = 0; i < clear; ++i) out[i] = 0;
  Mix m{out, clear};
  float at = 0.0f;
  size_t n = 0;
  uint32_t h = 2166136261u;
  for (const char* c = text; *c; ++c) {
    h = (h ^ static_cast<uint8_t>(*c | 0x20)) * 16777619u;
    if (!isVowel(*c) || (c != text && isVowel(c[-1]))) {
      if (*c == ' ' || *c == ',') at += 0.03f;
      continue;
    }
    // Speech rises a little at the start and falls towards the end, and
    // rises at a question.
    const float through = syllables > 1 ? static_cast<float>(n) / (syllables - 1) : 0.0f;
    float lift = 1.0f + 0.12f * wsin(through * kPi) - 0.1f * through;
    bool question = false;
    for (const char* e = c; *e; ++e) question = *e == '?';
    if (question && n + 1 == syllables) lift *= 1.25f;
    const float f = (520.0f + (h % 9) * 35.0f) * pitch * lift;
    const float mouth = vowelMouth(*c);
    const size_t start = static_cast<size_t>(at * kRate), len = static_cast<size_t>(0.085f * kRate);
    float p1 = 0.0f, p2 = 0.0f;
    for (size_t k = 0; k < len; ++k) {
      const float age = k / kRate;
      const float glide = 1.0f + 0.08f * (1.0f - age / 0.085f);
      p1 += kTwoPi * f * glide / kRate;
      p2 += kTwoPi * f * glide * mouth / kRate;
      const float env = std::fmin(1.0f, age / 0.008f) * std::fmin(1.0f, (0.085f - age) / 0.03f);
      m.put(start + k, 0.5f * env * (0.75f * wsin(p1) + 0.3f * wsin(p2)));
    }
    at += step;
    ++n;
  }
  (void)letters;
  return finish(m);
}

const char* soundName(Sound s) {
  static constexpr const char* kNames[] = {
      "chirp", "hello", "purr", "giggle", "munch", "gulp", "yawn", "snore", "boing", "crack", "hatch",
      "whimper", "dizzy", "pop", "sparkle", "tada", "uh-oh", "tick", "jingle bells", "twinkle", "lullaby", "birthday", "ding",
      "meow", "hello meow", "woof", "ruff ruff", "howl", "puff", "flick",
  };
  static_assert(sizeof(kNames) / sizeof(kNames[0]) == static_cast<size_t>(Sound::kCount), "a name for every sound");
  return s < Sound::kCount ? kNames[static_cast<int>(s)] : "";
}

}  // namespace fx
