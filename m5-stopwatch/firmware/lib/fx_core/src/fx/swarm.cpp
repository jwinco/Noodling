#include "fx/swarm.h"

#include <cmath>
#include <cstring>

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
    case Cue::None: break;
  }
  return look;
}

}  // namespace fx
