#include "fx/swarm.h"

#include <cmath>
#include <cstring>

#include "fx/rampage.h"

namespace fx {

namespace {

// A flash at `at` seconds: full at once, then fading over `fade` seconds.
float flashAt(float age, float at, float fade) {
  const float t = age - at;
  if (t < 0.0f || t > fade) return 0.0f;
  const float f = 1.0f - t / fade;
  return f * f;
}

constexpr int kPulses = 4;
constexpr float kPulseEvery = 0.5f;
constexpr int kWaveRounds = 3;
constexpr float kCountFrom = 3.0f;
constexpr float kColourFor = 3.5f;

}  // namespace

const char* cueName(Cue cue) {
  switch (cue) {
    case Cue::Pulse: return "Pulse";
    case Cue::Wave: return "Wave";
    case Cue::Countdown: return "Countdown";
    case Cue::Lighters: return "Lighters up";
    case Cue::Bees: return "Bees";
    case Cue::Colour: return "Colour";
    case Cue::HoHoHo: return "Ho Ho Ho";
    case Cue::Snowstorm: return "Snowstorm";
    case Cue::Sleigh: return "Sleigh's leaving";
    case Cue::Spell: return "Spell it out";
    case Cue::Rudolph: return "Rudolph";
    case Cue::Naughty: return "Naughty or Nice";
    case Cue::Show: return "Show";
    case Cue::Dj: return "DJ";
    case Cue::None: break;
  }
  return "";
}

const char* cueWord(Cue cue) {
  switch (cue) {
    case Cue::Pulse: return "pulse";
    case Cue::Wave: return "wave";
    case Cue::Countdown: return "countdown";
    case Cue::Lighters: return "lighters";
    case Cue::Bees: return "bees";
    case Cue::Colour: return "colour";
    case Cue::HoHoHo: return "hohoho";
    case Cue::Snowstorm: return "snowstorm";
    case Cue::Sleigh: return "sleigh";
    case Cue::Spell: return "spell";
    case Cue::Rudolph: return "rudolph";
    case Cue::Naughty: return "naughty";
    case Cue::Show: return "show";
    case Cue::Dj: return "dj";
    case Cue::None: break;
  }
  return "";
}

bool parseCue(const char* word, Cue* cue) {
  for (int i = 1; i <= kCueCount; ++i) {
    if (std::strcmp(word, cueWord(static_cast<Cue>(i))) == 0) {
      *cue = static_cast<Cue>(i);
      return true;
    }
  }
  if (std::strcmp(word, "color") == 0) {
    *cue = Cue::Colour;
    return true;
  }
  return false;
}

float cueLength(Cue cue, int size) {
  if (size < 1) size = 1;
  switch (cue) {
    case Cue::Pulse: return kPulses * kPulseEvery + 0.1f;
    case Cue::Wave: return kWaveRounds * size * kWaveStep + 0.5f;
    case Cue::Countdown: return kCountFrom + 1.5f;
    case Cue::Lighters:
    case Cue::Bees: return 0.6f;
    case Cue::Colour: return kColourFor;
    case Cue::HoHoHo: return 3.6f;
    case Cue::Snowstorm: return 5.0f;
    case Cue::Sleigh: return 6.0f;
    case Cue::Spell: return 8.0f;
    case Cue::Rudolph: return kRudolphSpin + 3.0f;
    case Cue::Naughty: return 5.0f;
    case Cue::Show:
    case Cue::Dj: return 0.3f;
    case Cue::None: break;
  }
  return 0.0f;
}

CueLook cueLook(Cue cue, float age, int rank, int size) {
  CueLook look;
  if (size < 1) size = 1;
  if (rank < 0) rank = 0;
  if (age < 0.0f || age > cueLength(cue, size)) return look;
  switch (cue) {
    case Cue::Pulse:
      for (int i = 0; i < kPulses; ++i) look.flash = std::fmax(look.flash, flashAt(age, i * kPulseEvery, 0.4f));
      break;
    case Cue::Wave: {
      const float round = size * kWaveStep;
      for (int i = 0; i < kWaveRounds; ++i) {
        look.flash = std::fmax(look.flash, flashAt(age, rank * kWaveStep + i * round, 0.45f));
      }
      break;
    }
    case Cue::Countdown:
      if (age < kCountFrom) {
        look.count = 3 - static_cast<int>(age);
        look.flash = 0.25f * flashAt(age, std::floor(age), 0.5f);
      } else {
        look.flash = flashAt(age, kCountFrom, 1.5f);
      }
      break;
    case Cue::Lighters:
    case Cue::Bees:
      look.flash = flashAt(age, 0.0f, 0.6f);
      break;
    case Cue::Colour: {
      const float fadeIn = std::fmin(1.0f, age / 0.3f);
      const float fadeOut = std::fmin(1.0f, (kColourFor - age) / 0.6f);
      look.flash = std::fmax(0.0f, std::fmin(fadeIn, fadeOut));
      break;
    }
    case Cue::HoHoHo:
      for (int i = 0; i < 3; ++i) look.flash = std::fmax(look.flash, flashAt(age, i * 0.6f, 0.5f));
      if (age >= 1.8f) look.flash = std::fmax(look.flash, 0.35f);
      break;
    case Cue::Snowstorm:
      // A strobe for four seconds, eight flashes a second, then it settles.
      look.flash = age < 4.0f ? (std::fmod(age, 0.125f) < 0.05f ? 1.0f : 0.0f) : flashAt(age, 4.0f, 1.0f);
      break;
    case Cue::Sleigh:
      look.flash = 0.6f * (std::fmod(age, 0.5f) < 0.25f ? 1.0f : 0.0f);
      break;
    case Cue::Spell: {
      const float fadeIn = std::fmin(1.0f, age / 0.4f);
      const float fadeOut = std::fmin(1.0f, (8.0f - age) / 0.8f);
      look.flash = std::fmax(0.0f, std::fmin(fadeIn, fadeOut));
      break;
    }
    case Cue::Rudolph:
      // Which watch has the nose is rudolphAt(); here, the flash once it stops.
      look.flash = flashAt(age, kRudolphSpin, 3.0f);
      break;
    case Cue::Naughty:
      look.flash = flashAt(age, 1.5f, 1.2f);
      break;
    case Cue::Show:
    case Cue::Dj:
    case Cue::None: break;
  }
  return look;
}

}  // namespace fx

namespace fx {

namespace {
constexpr float kTau = 6.2831853f;
}

bool FireflyClock::update(float dt, const float* others, int count) {
  float pull = 0.0f;
  for (int i = 0; i < count; ++i) pull += std::sin(kTau * (others[i] - phase_));
  if (count > 0) pull = pull / count * kPull / kTau;
  phase_ += dt * (1.0f / kPeriod + pull);
  if (phase_ >= 1.0f) {
    phase_ -= std::floor(phase_);
    return true;
  }
  if (phase_ < 0.0f) phase_ -= std::floor(phase_);
  return false;
}

float phaseTogether(const float* phases, int count) {
  if (count <= 0) return 1.0f;
  float c = 0.0f, s = 0.0f;
  for (int i = 0; i < count; ++i) {
    c += std::cos(kTau * phases[i]);
    s += std::sin(kTau * phases[i]);
  }
  return std::sqrt(c * c + s * s) / count;
}

float meanHue(const float* hues, int count, float* agreement) {
  float c = 0.0f, s = 0.0f;
  for (int i = 0; i < count; ++i) {
    c += std::cos(kTau * hues[i]);
    s += std::sin(kTau * hues[i]);
  }
  if (agreement != nullptr) *agreement = count > 0 ? std::sqrt(c * c + s * s) / count : 0.0f;
  if (count <= 0) return 0.0f;
  float h = std::atan2(s, c) / kTau;
  return h < 0.0f ? h + 1.0f : h;
}

bool Potato::olderThan(const Potato& o) const {
  if (o.game != game) return o.game > game;
  if (o.pass != pass) return o.pass > pass;
  return o.leftDs < leftDs;  // the same throw, with less time left: time has passed
}

}  // namespace fx
