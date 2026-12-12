#include "fx/dustylife.h"

#include <cstdio>
#include <cstring>

namespace fx {

namespace {

constexpr float kDay = 86400.0f;

constexpr float kTrickDays[kTrickCount] = {1, 2, 4, 5, 7, 9, 11, 14};
constexpr const char* kTrickNames[kTrickCount] = {"wiggle",       "do a big jump", "blow bubbles",  "fly a loop",
                                                   "dance",        "juggle stars",  "do magic",      "make a rainbow"};
constexpr float kGameDays[kPetGameCount] = {0, 2, 6};
constexpr const char* kGameNames[kPetGameCount] = {"peekaboo", "catch the bubbles", "hide and seek"};

struct Surprise {
  const char* text;
  Picture picture;
};
constexpr Surprise kSurprises[kSurpriseCount + 1] = {
    {"I found a shiny star for you!", Picture::Star},
    {"I drew you a fish!", Picture::Fish},
    {"I dreamed I flew to the moon", Picture::Moon},
    {"I saved you a cookie!", Picture::Cookie},
    {"look, a little froggy friend!", Picture::Frog},
    {"I made you a cake!", Picture::Cake},
    {"a duck said hello to me!", Picture::Duck},
    {"I found a bouncy ball!", Picture::Ball},
    {"I picked you an apple", Picture::Apple},
    {"I planted a tiny tree", Picture::Tree},
    {"I found some honey, yum!", Picture::Honey},
    {"a hat for you!", Picture::Hat},
    {"I dreamed of a sunny day", Picture::Sun},
    {"I counted grapes all day", Picture::Grapes},
    {"Merry Christmas! I love you!", Picture::Tree},
};

uint32_t mixDay(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352du;
  x ^= x >> 15;
  x *= 0x846ca68bu;
  x ^= x >> 16;
  return x;
}

int ageDays(const Critter& c) { return c.hatched ? static_cast<int>(c.age / kDay) : 0; }

}  // namespace

float trickDay(Trick t) { return kTrickDays[static_cast<int>(t) % kTrickCount]; }
const char* trickName(Trick t) { return kTrickNames[static_cast<int>(t) % kTrickCount]; }
int tricksKnown(float ageSeconds) {
  int n = 0;
  for (float d : kTrickDays) n += ageSeconds >= d * kDay ? 1 : 0;
  return n;
}

float petGameDay(PetGame g) { return kGameDays[static_cast<int>(g) % kPetGameCount]; }
const char* petGameName(PetGame g) { return kGameNames[static_cast<int>(g) % kPetGameCount]; }
int petGamesKnown(float ageSeconds) {
  int n = 0;
  for (float d : kGameDays) n += ageSeconds >= d * kDay ? 1 : 0;
  return n;
}

void milestoneText(Milestone m, char* out, size_t size) {
  const int i = static_cast<int>(m);
  if (i >= static_cast<int>(Milestone::Trick0) && i < kMilestoneCount) {
    std::snprintf(out, size, "I learned to %s!", kTrickNames[i - static_cast<int>(Milestone::Trick0)]);
    return;
  }
  const char* text = "";
  switch (m) {
    case Milestone::Hatched: text = "I hatched!"; break;
    case Milestone::FirstBottle: text = "my first bottle"; break;
    case Milestone::FirstDiaper: text = "my first clean diaper"; break;
    case Milestone::FirstSong: text = "we sang our first song"; break;
    case Milestone::FirstGame: text = "we played our first game"; break;
    case Milestone::FirstSurprise: text = "my first present for you"; break;
    case Milestone::Wings: text = "I got my wings!"; break;
    case Milestone::OneWeek: text = "one week old!"; break;
    case Milestone::BigMoth: text = "I'm a big moth now!"; break;
    case Milestone::Christmas: text = "Christmas together"; break;
    default: break;
  }
  std::snprintf(out, size, "%s", text);
}

void lifeReach(DustyLife& life, Milestone m, const Critter& c, int32_t today) {
  const int i = static_cast<int>(m);
  if (i < 0 || i >= kMilestoneCount || (life.reached >> i) & 1u) return;
  life.reached |= 1u << i;
  const int days = ageDays(c);
  life.ageDay[i] = static_cast<uint8_t>(days > 255 ? 255 : days);
  life.date[i] = today < 1000000 ? today : -1;  // lifeToday's age-days aren't dates
}

namespace {
// Reached on the day of its life it would have happened (`onDay`), not
// today: when the phone sets its age, or after days away, each page keeps
// its own day (and date, counted back from today).
void reachOn(DustyLife& life, Milestone m, const Critter& c, int32_t today, int onDay) {
  const int i = static_cast<int>(m);
  if (i < 0 || i >= kMilestoneCount || (life.reached >> i) & 1u) return;
  lifeReach(life, m, c, today);
  const int days = ageDays(c);
  if (onDay < 0 || onDay >= days) return;
  life.ageDay[i] = static_cast<uint8_t>(onDay > 255 ? 255 : onDay);
  if (life.date[i] >= 0) life.date[i] -= days - onDay;
}
}  // namespace

bool lifeHas(const DustyLife& life, Milestone m) { return (life.reached >> static_cast<int>(m)) & 1u; }

void lifeCheck(DustyLife& life, const Critter& c, int32_t today, int month, int dayOfMonth) {
  if (!c.hatched) return;
  reachOn(life, Milestone::Hatched, c, today, 0);
  const CritterStage stage = critterStage(c);
  if (stage == CritterStage::Moth || stage == CritterStage::Elder) reachOn(life, Milestone::Wings, c, today, 3);
  if (c.age >= 7.0f * kDay) reachOn(life, Milestone::OneWeek, c, today, 7);
  if (stage == CritterStage::Elder) reachOn(life, Milestone::BigMoth, c, today, 14);
  for (int t = 0; t < kTrickCount; ++t) {
    if (c.age >= kTrickDays[t] * kDay) {
      reachOn(life, trickMilestone(static_cast<Trick>(t)), c, today, static_cast<int>(kTrickDays[t]));
    }
  }
  if (month == 12 && dayOfMonth == 25) lifeReach(life, Milestone::Christmas, c, today);
}

int lifeNextParty(DustyLife& life) {
  const uint32_t waiting = life.reached & ~life.celebrated;
  if (waiting == 0) return -1;
  int best = -1;
  for (int i = 0; i < kMilestoneCount; ++i) {
    if (!((waiting >> i) & 1u)) continue;
    if (best < 0 || life.ageDay[i] < life.ageDay[best]) best = i;
  }
  life.celebrated |= 1u << best;
  return best;
}

void lifeQuiet(DustyLife& life) { life.celebrated = life.reached; }

int lifePages(const DustyLife& life, Milestone* out, int max) {
  int n = 0;
  // By age, then by number: a simple selection, the list is short.
  uint32_t left = life.reached;
  while (left != 0 && n < max) {
    int best = -1;
    for (int i = 0; i < kMilestoneCount; ++i) {
      if (!((left >> i) & 1u)) continue;
      if (best < 0 || life.ageDay[i] < life.ageDay[best]) best = i;
    }
    out[n++] = static_cast<Milestone>(best);
    left &= ~(1u << best);
  }
  return n;
}

bool surpriseReady(const DustyLife& life, const Critter& c, int32_t today) {
  if (!c.hatched || today == life.surpriseDay) return false;
  return c.age >= kDay;
}

int surpriseOpen(DustyLife& life, const Critter& c, int32_t today, int month, int dayOfMonth) {
  life.surpriseDay = today;
  ++life.surprises;
  lifeReach(life, Milestone::FirstSurprise, c, today);
  if (month == 12 && dayOfMonth == 25) return kChristmasSurprise;
  return static_cast<int>(mixDay(static_cast<uint32_t>(today) * 2654435761u + c.seed) % kSurpriseCount);
}

const char* surpriseText(int i) { return kSurprises[(i < 0 ? 0 : i) % (kSurpriseCount + 1)].text; }
Picture surprisePicture(int i) { return kSurprises[(i < 0 ? 0 : i) % (kSurpriseCount + 1)].picture; }

int32_t lifeToday(const Critter& c, bool clockKnown, int64_t localSeconds) {
  if (clockKnown && localSeconds > 0) return static_cast<int32_t>(localSeconds / 86400);
  return 1000000 + ageDays(c);
}

void lifeEncode(const DustyLife& life, char* out, size_t size) {
  int n = std::snprintf(out, size, "l1,%lx,%lx,%ld,%u", static_cast<unsigned long>(life.reached),
                        static_cast<unsigned long>(life.celebrated), static_cast<long>(life.surpriseDay),
                        static_cast<unsigned>(life.surprises));
  for (int i = 0; i < kMilestoneCount && n > 0 && static_cast<size_t>(n) < size; ++i) {
    n += std::snprintf(out + n, size - n, ",%u/%ld", static_cast<unsigned>(life.ageDay[i]), static_cast<long>(life.date[i]));
  }
}

bool lifeDecode(const char* text, DustyLife& life) {
  if (text == nullptr || std::strncmp(text, "l1,", 3) != 0) return false;
  DustyLife l;
  unsigned long reached = 0, celebrated = 0;
  long day = -1;
  unsigned surprises = 0;
  int used = 0;
  if (std::sscanf(text, "l1,%lx,%lx,%ld,%u%n", &reached, &celebrated, &day, &surprises, &used) != 4) return false;
  l.reached = static_cast<uint32_t>(reached);
  l.celebrated = static_cast<uint32_t>(celebrated);
  l.surpriseDay = static_cast<int32_t>(day);
  l.surprises = static_cast<uint16_t>(surprises);
  const char* p = text + used;
  for (int i = 0; i < kMilestoneCount; ++i) {
    unsigned a = 0;
    long d = -1;
    int k = 0;
    if (std::sscanf(p, ",%u/%ld%n", &a, &d, &k) != 2) break;
    l.ageDay[i] = static_cast<uint8_t>(a > 255 ? 255 : a);
    l.date[i] = static_cast<int32_t>(d);
    p += k;
  }
  life = l;
  return true;
}

}  // namespace fx
