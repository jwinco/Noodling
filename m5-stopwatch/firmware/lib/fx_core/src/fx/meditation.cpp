#include "fx/meditation.h"
#include "fx/wsin.h"

#include <cmath>
#include <cstdio>

#include "fx/chirp.h"

namespace fx {

bool meditationRecord(MeditationLog& log, int64_t day, int seconds) {
  if (seconds < kMinSittingSeconds) return false;
  log.totalSeconds += seconds;
  ++log.sittings;
  if (day >= 0) {
    if (day == log.lastDay) {
      // Another sitting the same day: the streak stays as it is.
      if (log.streak < 1) log.streak = 1;
    } else if (log.lastDay >= 0 && day == log.lastDay + 1) {
      ++log.streak;
    } else if (log.lastDay < 0 || day > log.lastDay) {
      log.streak = 1;
    } else {
      // The clock went backwards (set wrong, then put right): start again.
      log.streak = 1;
    }
    log.lastDay = day;
    if (log.streak > log.best) log.best = log.streak;
  }
  return true;
}

int meditationStreak(const MeditationLog& log, int64_t today) {
  if (today < 0) return log.streak;
  if (log.lastDay < 0) return 0;
  if (today == log.lastDay || today == log.lastDay + 1) return log.streak;
  return 0;
}

int meditationMinutes(const MeditationLog& log) { return static_cast<int>(log.totalSeconds / 60); }

void formatMeditationLog(const MeditationLog& log, char* out, size_t size) {
  std::snprintf(out, size, "M1 %lld %d %d %lld %d", static_cast<long long>(log.lastDay), log.streak, log.best,
                static_cast<long long>(log.totalSeconds), log.sittings);
}

bool parseMeditationLog(const char* text, MeditationLog& log) {
  log = MeditationLog();
  if (text == nullptr) return false;
  long long day = 0, total = 0;
  int streak = 0, best = 0, sittings = 0;
  if (std::sscanf(text, "M1 %lld %d %d %lld %d", &day, &streak, &best, &total, &sittings) != 5) return false;
  if (streak < 0 || best < 0 || total < 0 || sittings < 0 || day < -1) return false;
  log.lastDay = day;
  log.streak = streak;
  log.best = best < streak ? streak : best;
  log.totalSeconds = total;
  log.sittings = sittings;
  return true;
}

namespace {
constexpr int kLengths[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60};
constexpr int kLengthCount = sizeof(kLengths) / sizeof(kLengths[0]);
}  // namespace

int meditationNextLength(int minutes, int step) {
  int at = 0;
  for (int i = 0; i < kLengthCount; ++i) {
    if (kLengths[i] <= minutes) at = i;
  }
  at = ((at + step) % kLengthCount + kLengthCount) % kLengthCount;
  return kLengths[at];
}

namespace {
const char* const kPrompts[] = {
    "Breathe in light",
    "Let the breath slow",
    "Soften your shoulders",
    "Feel the earth hold you",
    "Breathe out what you don't need",
    "Rest in the quiet",
    "Let thoughts drift like clouds",
    "Open like a lotus",
    "You are where you need to be",
    "Gentle with yourself",
    "Feel your heart glow",
    "Moonlight on still water",
    "Come back to the breath",
};
}  // namespace

int meditationPromptCount() { return static_cast<int>(sizeof(kPrompts) / sizeof(kPrompts[0])); }

const char* meditationPrompt(int i) {
  const int n = meditationPromptCount();
  return kPrompts[((i % n) + n) % n];
}

size_t renderBowl(int8_t* out, size_t max, float seconds, float strike) {
  if (out == nullptr || max == 0 || seconds <= 0.0f) return 0;
  const float rate = static_cast<float>(kChirpRate);
  size_t n = static_cast<size_t>(seconds * rate);
  if (n > max) n = max;
  // A bowl's partials are far from whole multiples, and each pair beats a
  // little (the wah-wah of a singing bowl). The higher ones fade faster.
  struct Partial {
    float freq, beat, level, decay;
  };
  const Partial kPartials[] = {
      {392.0f, 0.9f, 1.00f, 0.55f},
      {1062.0f, 1.7f, 0.45f, 0.9f},
      {1980.0f, 2.3f, 0.18f, 1.6f},
      {3120.0f, 3.1f, 0.07f, 2.6f},
  };
  const float loud = 0.55f + 0.40f * (strike < 0.0f ? 0.0f : (strike > 1.0f ? 1.0f : strike));
  const float kTwoPi = 6.28318530718f;
  for (size_t i = 0; i < n; ++i) {
    const float t = static_cast<float>(i) / rate;
    // A soft mallet: about 8 ms to sound, then the ring dies away, and the
    // last 0.2 s fade to nothing so it never ends in a click.
    float env = t < 0.008f ? t / 0.008f : 1.0f;
    const float tail = seconds - t;
    if (tail < 0.2f) env *= tail / 0.2f;
    float v = 0.0f;
    for (const Partial& p : kPartials) {
      const float wob = 0.75f + 0.25f * std::cos(kTwoPi * p.beat * t);
      v += p.level * wob * std::exp(-p.decay * t) * wsin(kTwoPi * p.freq * t);
    }
    v *= env * loud * (127.0f / 1.7f);
    if (v > 127.0f) v = 127.0f;
    if (v < -127.0f) v = -127.0f;
    out[i] = static_cast<int8_t>(std::lround(v));
  }
  return n;
}

}  // namespace fx
