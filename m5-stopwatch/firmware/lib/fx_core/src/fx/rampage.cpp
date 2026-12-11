#include "fx/rampage.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "fx/crew.h"

namespace fx {

namespace {

// Saturday, December 19th, 2026 (the flier). Times are when each bar's leg
// starts and ends.
constexpr int kYear = 2026, kMonth = 12, kDay = 19;
const RouteStop kStops[] = {
    {"Pengilly's Saloon", "513 W Main St", "", 19 * 60 + 30, 21 * 60},
    {"Neurolux", "111 N 11th St", "", 21 * 60, 22 * 60 + 30},
    {"Shrine Social Club", "1118 W Idaho St", "Hot Santa Rave", 22 * 60 + 30, 26 * 60 + 30},
};
constexpr int kStopCount = sizeof(kStops) / sizeof(kStops[0]);

const char* const kLineup[] = {"N2N", "Leo Summers", "LEGZ b2b SISO", "DEEVEAUX b2b Chad Clubb"};
constexpr int kLineupCount = sizeof(kLineup) / sizeof(kLineup[0]);

const char* const kDares[] = {
    "Teach a stranger\nyour best elf dance",
    "Sing Jingle Bells\nlike a metal band",
    "Get a selfie\nwith a Krampus",
    "HO HO HO at the\nnext Santa you see",
    "Do the worm.\nOr try to.",
    "Swap hats with\nsomeone for a song",
    "Toast the Idaho\nBurners Alliance",
    "Find a worse costume\nthan yours",
    "Arm wrestle\na reindeer",
    "Your loudest\nSanta laugh. Now.",
    "Lead a conga line\nfor 30 seconds",
    "Speak only Elf\nuntil your next drink",
    "Water round!\nYou buy the waters",
    "Air-guitar the\nnext drop",
    "Compliment the\nbartender's vibe",
    "Find an abominable\nsnowman. Hug it.",
};
constexpr int kDareCount = sizeof(kDares) / sizeof(kDares[0]);

const char* const kSpicy[] = {
    "Slow dance\nwith a Santa",
    "Tell someone their\ncostume is hot",
    "Your most seductive\nHO HO HO",
    "Twerk for exactly\nthree beats",
    "Confess your naughtiest\n2026 moment",
    "Strike your sexiest\nelf pose: photo!",
    "Whisper \"you've been\nnaughty\" to a crewmate",
    "Give a chair\na lap dance",
    "Trade a costume piece\nwith a stranger",
    "Make out with your\ndrink. Dramatically.",
    "Do your sexiest\nGrinch impression",
    "Sit on Santa's lap.\nMake a wish.",
    "Rate the crew's\ncostumes out of 10",
    "Unwrap one layer\n(if you're wearing one)",
    "Body roll down\nto the floor",
    "Blow a kiss to\nthe DJ",
};
constexpr int kSpicyCount = sizeof(kSpicy) / sizeof(kSpicy[0]);

#ifdef TOTEM_TAP  // the TAP build has nothing of Boise or the Rampage (update 49)
const char* const kWords[] = {"HOHOHO", "POP", "NAUGHTY", "SANTA", "XMAS", "SLEIGH", "CHEERS", "TAP"};
#else
const char* const kWords[] = {"HOHOHO", "RAMPAGE", "NAUGHTY", "SANTA", "XMAS", "SLEIGH", "BOISE", "B14"};
#endif
constexpr int kWordCount = sizeof(kWords) / sizeof(kWords[0]);

uint32_t mix(uint32_t h) {
  h ^= h >> 16;
  h *= 0x7feb352du;
  h ^= h >> 15;
  h *= 0x846ca68bu;
  h ^= h >> 16;
  return h;
}

int64_t nightStart() { return daysFromCivil(kYear, kMonth, kDay) * 86400; }

}  // namespace

int routeStops() { return kStopCount; }
const RouteStop& routeStop(int i) { return kStops[i < 0 ? 0 : (i >= kStopCount ? kStopCount - 1 : i)]; }
const char* rampageDate() { return "Saturday, December 19th"; }
int lineupCount() { return kLineupCount; }
const char* lineupAct(int i) { return i >= 0 && i < kLineupCount ? kLineup[i] : ""; }

int64_t daysFromCivil(int year, int month, int day) {
  const int y = year - (month <= 2 ? 1 : 0);
  const int era = (y >= 0 ? y : y - 399) / 400;
  const int yoe = y - era * 400;
  const int mp = (month + 9) % 12;
  const int doy = (153 * mp + 2) / 5 + day - 1;
  const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return static_cast<int64_t>(era) * 146097 + doe - 719468;
}

RouteStatus routeStatus(int64_t localSeconds) {
  RouteStatus s;
  const int64_t base = nightStart();
  const int64_t first = base + kStops[0].start * 60LL;
  if (localSeconds < first) {
    s.phase = RouteStatus::Phase::Before;
    s.seconds = first - localSeconds;
    return s;
  }
  for (int i = 0; i < kStopCount; ++i) {
    const int64_t end = base + kStops[i].end * 60LL;
    if (localSeconds < end) {
      s.phase = RouteStatus::Phase::AtStop;
      s.stop = i;
      s.seconds = end - localSeconds;
      return s;
    }
  }
  s.phase = RouteStatus::Phase::After;
  s.stop = kStopCount - 1;
  return s;
}

bool sleighWarning(int64_t before, int64_t now, int minutes, int* stop) {
  const int64_t base = nightStart();
  for (int i = 0; i + 1 < kStopCount; ++i) {
    const int64_t at = base + (kStops[i].end - minutes) * 60LL;
    if (before < at && now >= at) {
      if (stop != nullptr) *stop = i;
      return true;
    }
  }
  return false;
}

void formatCountdown(int64_t seconds, char* out, int size) {
  if (seconds < 0) seconds = 0;
  const int64_t d = seconds / 86400, h = seconds % 86400 / 3600, m = seconds % 3600 / 60;
  if (d > 0) {
    std::snprintf(out, size, "%dd %dh", static_cast<int>(d), static_cast<int>(h));
  } else if (h > 0) {
    std::snprintf(out, size, "%dh %dm", static_cast<int>(h), static_cast<int>(m));
  } else if (m > 0) {
    std::snprintf(out, size, "%dm", static_cast<int>(m));
  } else {
    std::snprintf(out, size, "%ds", static_cast<int>(seconds));
  }
}

void Roster::heard(const char* name) {
  if (name == nullptr || name[0] == '\0') return;
  for (int i = 0; i < count_; ++i) {
    if (std::strcmp(entries_[i].name, name) == 0) {
      entries_[i].here = true;
      entries_[i].since = 0.0f;
      return;
    }
  }
  if (count_ >= kMax) return;
  Entry& e = entries_[count_++];
  std::snprintf(e.name, sizeof(e.name), "%s", name);
  e.here = true;
  e.since = 0.0f;
}

void Roster::update(float dt, const Crew& crew) {
  for (int i = 0; i < count_; ++i) {
    entries_[i].here = false;
    entries_[i].since += dt;
  }
  for (int m = 0; m < crew.count(); ++m) heard(crew.member(m).name);
}

int Roster::hereCount() const {
  int n = 0;
  for (int i = 0; i < count_; ++i) n += entries_[i].here ? 1 : 0;
  return n;
}

int dareCount(bool spicy) { return kDareCount + (spicy ? kSpicyCount : 0); }

const char* dare(int index, bool spicy) {
  const int n = dareCount(spicy);
  index %= n;
  if (index < 0) index += n;
  return index < kDareCount ? kDares[index] : kSpicy[index - kDareCount];
}

int spellWords() { return kWordCount; }
const char* spellWord(int word) { return kWords[((word % kWordCount) + kWordCount) % kWordCount]; }

char spellLetter(int word, int rank) {
  const char* w = spellWord(word);
  const int n = static_cast<int>(std::strlen(w));
  if (rank < 0) rank = 0;
  return w[rank % n];
}

int rudolphAt(float age, int size, int arg, bool* landed) {
  if (size < 1) size = 1;
  const int target = static_cast<int>(mix(static_cast<uint32_t>(arg) + 77u) % static_cast<uint32_t>(size));
  // The nose moves a step at a time; the steps lengthen as it slows. The
  // number of steps is chosen so the last one lands on the target.
  const int steps = size * 3 + target + 1;  // the last step, steps - 1, is the target
  // Step k starts at t_k = kRudolphSpin * (k / steps)^2: quick, then slow.
  if (age >= kRudolphSpin) {
    if (landed != nullptr) *landed = true;
    return target;
  }
  if (landed != nullptr) *landed = false;
  float u = age / kRudolphSpin;
  if (u < 0.0f) u = 0.0f;
  // Invert t = spin * (k/steps)^2.
  const float k = std::sqrt(u) * steps;
  return static_cast<int>(k) % size;
}

bool naughtyVerdict(int arg, int rank) { return (mix(static_cast<uint32_t>(arg) * 31u + static_cast<uint32_t>(rank) * 7919u) & 1u) != 0; }

}  // namespace fx
