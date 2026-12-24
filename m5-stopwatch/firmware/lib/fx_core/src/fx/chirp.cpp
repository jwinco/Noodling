#include "fx/chirp.h"

#include <cmath>

#include "fx/wsin.h"

namespace fx {
namespace {


enum Wave : uint8_t { kSine, kTri, kSquare, kNoise };

// One note: a glide from `from` to `to` Hz over `len` seconds, then `gap`
// seconds of silence. `vib` wobbles the pitch `vibHz` times a second by that
// fraction; `am` pulses the loudness at that rate (a purr). `noise` mixes in
// hiss (0 to 1).
struct Note {
  float from, to, len, gap;
  Wave wave;
  float vol;
  float vibHz = 0.0f, vib = 0.0f;
  float am = 0.0f;
  float noise = 0.0f;
};

struct Sound {
  const Note* notes;
  int count;
};

constexpr Note kHello[] = {
    {820, 1350, 0.085f, 0.035f, kSine, 0.85f, 18, 0.03f},
    {1050, 1850, 0.13f, 0.0f, kSine, 0.95f, 14, 0.04f},
};
constexpr Note kPurr[] = {
    {230, 215, 0.9f, 0.0f, kTri, 0.75f, 3, 0.02f, 26, 0.25f},
};
constexpr Note kGiggle[] = {
    {1650, 1350, 0.055f, 0.03f, kSine, 0.9f, 30, 0.03f},
    {1800, 1450, 0.055f, 0.03f, kSine, 0.9f, 30, 0.03f},
    {1700, 1380, 0.055f, 0.03f, kSine, 0.85f, 30, 0.03f},
    {1900, 1500, 0.055f, 0.03f, kSine, 0.8f, 30, 0.03f},
    {2100, 1600, 0.08f, 0.0f, kSine, 0.75f, 30, 0.04f},
};
constexpr Note kMunch[] = {
    {340, 260, 0.06f, 0.07f, kTri, 0.8f, 0, 0, 0, 0.7f},
    {360, 270, 0.06f, 0.07f, kTri, 0.8f, 0, 0, 0, 0.7f},
    {330, 250, 0.07f, 0.0f, kTri, 0.8f, 0, 0, 0, 0.7f},
};
constexpr Note kSlurp[] = {
    {380, 1250, 0.32f, 0.04f, kSine, 0.8f, 40, 0.06f},
    {900, 1500, 0.07f, 0.0f, kSine, 0.6f},
};
constexpr Note kYay[] = {
    {1000, 1050, 0.07f, 0.01f, kTri, 0.8f},
    {1250, 1300, 0.07f, 0.01f, kTri, 0.8f},
    {1500, 1550, 0.07f, 0.01f, kTri, 0.8f},
    {2000, 2100, 0.16f, 0.0f, kTri, 0.85f, 12, 0.03f},
};
constexpr Note kYawn[] = {
    {650, 980, 0.18f, 0.0f, kSine, 0.7f, 5, 0.02f},
    {980, 480, 0.6f, 0.0f, kSine, 0.75f, 5, 0.03f},
};
constexpr Note kNip[] = {
    {2300, 1500, 0.045f, 0.0f, kSquare, 0.55f},
};
constexpr Note kHatch[] = {
    {600, 500, 0.03f, 0.06f, kNoise, 0.7f},
    {650, 520, 0.03f, 0.09f, kNoise, 0.8f},
    {700, 500, 0.05f, 0.1f, kNoise, 0.9f},
    {900, 1900, 0.14f, 0.0f, kSine, 0.9f, 20, 0.04f},
};
constexpr Note kOuch[] = {
    {1900, 2300, 0.05f, 0.0f, kSine, 0.9f},
    {2300, 850, 0.26f, 0.0f, kSine, 0.9f, 22, 0.05f},
};
constexpr Note kCackle[] = {
    {560, 420, 0.07f, 0.04f, kSquare, 0.6f, 32, 0.06f, 0, 0.25f},
    {600, 440, 0.07f, 0.04f, kSquare, 0.6f, 32, 0.06f, 0, 0.25f},
    {640, 460, 0.07f, 0.04f, kSquare, 0.6f, 32, 0.06f, 0, 0.25f},
    {700, 480, 0.07f, 0.04f, kSquare, 0.6f, 32, 0.06f, 0, 0.25f},
    {780, 380, 0.16f, 0.0f, kSquare, 0.6f, 28, 0.07f, 0, 0.3f},
};
constexpr Note kTransform[] = {
    {150, 520, 0.55f, 0.06f, kSquare, 0.55f, 9, 0.05f, 0, 0.45f},
    {640, 470, 0.07f, 0.04f, kSquare, 0.6f, 32, 0.06f, 0, 0.25f},
    {700, 480, 0.07f, 0.04f, kSquare, 0.6f, 32, 0.06f, 0, 0.25f},
    {800, 380, 0.17f, 0.0f, kSquare, 0.6f, 28, 0.07f, 0, 0.3f},
};
constexpr Note kPop[] = {
    {1300, 2600, 0.04f, 0.0f, kSine, 0.9f, 0, 0, 0, 0.2f},
};
constexpr Note kSplash[] = {
    {800, 300, 0.28f, 0.03f, kNoise, 0.85f},
    {1400, 2000, 0.05f, 0.03f, kSine, 0.6f},
    {1700, 2400, 0.05f, 0.03f, kSine, 0.6f},
    {1500, 2200, 0.05f, 0.0f, kSine, 0.6f},
};
constexpr Note kHum[] = {
    {600, 610, 0.18f, 0.07f, kTri, 0.65f, 6, 0.015f},
    {600, 610, 0.18f, 0.07f, kTri, 0.65f, 6, 0.015f},
    {700, 690, 0.2f, 0.03f, kTri, 0.65f, 6, 0.02f},
    {560, 500, 0.42f, 0.0f, kTri, 0.65f, 5, 0.025f},
};
constexpr Note kSulk[] = {
    {720, 520, 0.25f, 0.08f, kSine, 0.7f, 7, 0.03f},
    {620, 400, 0.4f, 0.0f, kSine, 0.7f, 6, 0.04f},
};

template <int N>
constexpr Sound sound(const Note (&notes)[N]) {
  return {notes, N};
}

Sound soundFor(PetSound s) {
  switch (s) {
    case PetSound::Hello: return sound(kHello);
    case PetSound::Purr: return sound(kPurr);
    case PetSound::Giggle: return sound(kGiggle);
    case PetSound::Munch: return sound(kMunch);
    case PetSound::Slurp: return sound(kSlurp);
    case PetSound::Yay: return sound(kYay);
    case PetSound::Yawn: return sound(kYawn);
    case PetSound::Nip: return sound(kNip);
    case PetSound::Hatch: return sound(kHatch);
    case PetSound::Ouch: return sound(kOuch);
    case PetSound::Cackle: return sound(kCackle);
    case PetSound::Transform: return sound(kTransform);
    case PetSound::Pop: return sound(kPop);
    case PetSound::Splash: return sound(kSplash);
    case PetSound::Hum: return sound(kHum);
    case PetSound::Sulk: return sound(kSulk);
    default: return {nullptr, 0};
  }
}

// A small, repeatable random number generator (xorshift).
struct Rng {
  uint32_t s;
  explicit Rng(uint32_t seed) : s(seed * 2654435761u + 0x9E3779B9u) {
    if (s == 0) s = 1;
  }
  uint32_t next() {
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return s;
  }
  float unit() { return (next() >> 8) * (1.0f / 16777216.0f); }  // 0 to 1
  float signedUnit() { return unit() * 2.0f - 1.0f; }
};

constexpr float kTwoPi = 6.2831853f;

float waveAt(Wave w, float phase, Rng& noise) {
  switch (w) {
    case kSine: return wsin(phase * kTwoPi);
    case kTri: return 1.0f - 4.0f * std::fabs(phase - 0.5f);
    case kSquare: return std::tanh(3.0f * wsin(phase * kTwoPi)) * 0.8f;  // rounded, less harsh
    case kNoise: return noise.signedUnit();
  }
  return 0.0f;
}

}  // namespace

const char* petSoundName(PetSound sound) {
  static const char* const kNames[] = {"hello", "purr",  "giggle", "munch",     "slurp", "yay",
                                       "yawn",  "nip",   "hatch",  "ouch",      "cackle", "transform",
                                       "pop",   "splash", "hum",   "sulk"};
  const int i = static_cast<int>(sound);
  return i >= 0 && i < static_cast<int>(PetSound::kCount) ? kNames[i] : "?";
}

size_t renderPetSound(PetSound which, int8_t* out, size_t max, uint32_t seed, float growl) {
  const Sound s = soundFor(which);
  if (out == nullptr || s.notes == nullptr) return 0;
  if (growl < 0.0f) growl = 0.0f;
  if (growl > 1.0f) growl = 1.0f;

  Rng rng(seed + static_cast<uint32_t>(which) * 977u);
  const float pitch = 1.0f + 0.06f * rng.signedUnit() - 0.25f * growl;  // a gremlin's voice is lower
  const float pace = 1.0f + 0.05f * rng.signedUnit();
  Rng noise(seed ^ 0x5EEDu);

  const float rate = static_cast<float>(kChirpRate);
  size_t n = 0;
  float phase = 0.0f;
  for (int i = 0; i < s.count && n < max; ++i) {
    const Note& note = s.notes[i];
    const size_t len = static_cast<size_t>(note.len * pace * rate);
    const size_t gap = static_cast<size_t>(note.gap * pace * rate);
    const size_t attack = static_cast<size_t>(0.006f * rate) + 1;   // 6 ms in
    const size_t release = static_cast<size_t>(0.25f * len) + 1;     // a soft tail
    const float noiseMix = note.noise + (note.wave == kNoise ? 0.0f : 0.35f * growl);
    float held = 0.0f;  // a held noise value, so hiss is a little lower than white noise
    for (size_t k = 0; k < len && n < max; ++k, ++n) {
      const float t = static_cast<float>(k) / rate;
      const float u = len > 1 ? static_cast<float>(k) / static_cast<float>(len - 1) : 0.0f;
      float f = (note.from + (note.to - note.from) * u) * pitch;
      if (note.vibHz > 0.0f) f *= 1.0f + note.vib * wsin(kTwoPi * note.vibHz * t);
      if (growl > 0.0f) f *= 1.0f + 0.08f * growl * wsin(kTwoPi * 37.0f * t);
      phase += f / rate;
      phase -= std::floor(phase);

      float v = waveAt(note.wave, phase, noise);
      if (noiseMix > 0.0f) {
        if ((k & 1) == 0) held = noise.signedUnit();
        v = v * (1.0f - noiseMix) + held * noiseMix;
      }
      if (note.am > 0.0f) v *= 0.55f + 0.45f * wsin(kTwoPi * note.am * t);

      float env = 1.0f;
      if (k < attack) env = static_cast<float>(k) / static_cast<float>(attack);
      if (k + release > len) env *= static_cast<float>(len - k) / static_cast<float>(release);
      v *= env * note.vol;

      int sample = static_cast<int>(std::lround(v * 120.0f));
      if (sample > 127) sample = 127;
      if (sample < -127) sample = -127;
      out[n] = static_cast<int8_t>(sample);
    }
    for (size_t k = 0; k < gap && n < max; ++k, ++n) out[n] = 0;
  }
  // Trim trailing silence so the speaker frees up sooner.
  while (n > 0 && out[n - 1] == 0) --n;
  return n;
}

}  // namespace fx
