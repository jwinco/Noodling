#include "fx/critter.h"

#include <cstdio>
#include <cstring>

namespace fx {

namespace {

constexpr float kHour = 3600.0f;

// How long each need takes to run from full to empty, awake.
constexpr float kWaterLasts = 7.0f * kHour;  // it's the desert
constexpr float kFoodLasts = 11.0f * kHour;
constexpr float kFunLasts = 5.0f * kHour;
constexpr float kAwakeLasts = 16.0f * kHour;
// Asleep: a full night's rest in two hours, and the rest drain at half speed.
constexpr float kSleepFills = 2.0f * kHour;
// An hour of music fills its fun.
constexpr float kMusicFills = 1.0f * kHour;

constexpr float kGrubUntil = 6.0f * kHour;
constexpr float kMothUntil = 72.0f * kHour;

float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

uint32_t next(Critter& c) {
  uint32_t x = c.seed ? c.seed : 0x9e3779b9u;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  c.seed = x;
  return x;
}

constexpr const char* kFoods[] = {
    "half a burrito",  "a dusty Clif bar", "someone's bacon", "a sequin",       "a pickle",
    "cold ramen",      "a glow stick",     "a gifted grilled cheese", "an electrolyte tab", "playa dust",
    "a pierogi",       "a lost earring",   "a frozen grape",  "beef jerky",     "a mystery gummy",
};
constexpr int kFoodCount = sizeof(kFoods) / sizeof(kFoods[0]);

void careHelps(Critter& c) {
  c.neglect -= 0.33f * kHour;
  if (c.neglect < 0.0f) c.neglect = 0.0f;
}

}  // namespace

void critterPass(Critter& c, float seconds, float music) {
  if (!(seconds > 0.0f)) return;
  if (seconds > kCritterMaxPass) seconds = kCritterMaxPass;
  if (!c.hatched) return;
  music = clamp01(music);
  // A minute at a time, so waking up and going feral happen at the right moment.
  while (seconds > 0.0f) {
    const float dt = seconds < 60.0f ? seconds : 60.0f;
    seconds -= dt;
    c.age += dt;
    c.gremlin = c.gremlin > dt ? c.gremlin - dt : 0.0f;
    const float slow = c.asleep ? 0.5f : 1.0f;
    c.water = clamp01(c.water - slow * dt / kWaterLasts);
    c.food = clamp01(c.food - slow * dt / kFoodLasts);
    if (c.asleep) {
      c.energy = clamp01(c.energy + dt / kSleepFills);
      c.fun = clamp01(c.fun - slow * dt / kFunLasts);
      if (c.energy >= 1.0f) c.asleep = false;
    } else {
      c.energy = clamp01(c.energy - dt / kAwakeLasts * (1.0f + 0.5f * music));
      c.fun = clamp01(c.fun - dt / kFunLasts + music * dt / kMusicFills);
    }
    const bool bad = c.water < 0.08f || c.food < 0.08f || c.fun < 0.05f || c.energy < 0.05f;
    // Left badly looked after, it slowly trusts you less (a bestie lasts
    // about four days of that); it never forgets you completely.
    if (bad) c.bond = c.bond - dt / (4.0f * 24.0f * kHour) > 0.0f ? c.bond - dt / (4.0f * 24.0f * kHour) : 0.0f;
    const bool good = c.water > 0.35f && c.food > 0.35f && c.fun > 0.35f && c.energy > 0.2f;
    if (bad) {
      c.neglect += dt;
    } else if (good) {
      c.neglect -= 3.0f * dt;
      if (c.neglect < 0.0f) c.neglect = 0.0f;
    }
    if (c.neglect > 2.0f * kCritterFeral) c.neglect = 2.0f * kCritterFeral;
  }
}

CritterStage critterStage(const Critter& c) {
  if (!c.hatched) return CritterStage::Egg;
  if (c.age < kGrubUntil) return CritterStage::Grub;
  if (c.age < kMothUntil) return CritterStage::Moth;
  return CritterStage::Elder;
}

bool critterFeral(const Critter& c) { return c.hatched && c.neglect >= kCritterFeral; }

CritterMood critterMood(const Critter& c) {
  if (!c.hatched) return CritterMood::Content;
  if (c.asleep) return CritterMood::Asleep;
  if (c.gremlin > 0.0f) return CritterMood::Gremlin;
  if (critterFeral(c)) return CritterMood::Feral;
  // The most urgent need wins.
  float worst = 0.25f;
  CritterMood mood = CritterMood::Content;
  if (c.water < worst) worst = c.water, mood = CritterMood::Thirsty;
  if (c.food < worst) worst = c.food, mood = CritterMood::Hungry;
  if (c.energy < 0.2f && c.energy < worst) worst = c.energy, mood = CritterMood::Sleepy;
  if (c.fun < worst) mood = CritterMood::Bored;
  return mood;
}

CritterReaction critterTapEgg(Critter& c) {
  if (c.hatched) return CritterReaction::None;
  if (++c.cracks < kCritterHatchTaps) return CritterReaction::Crack;
  c.hatched = true;
  c.age = 0.0f;
  c.food = 0.6f, c.water = 0.6f, c.energy = 0.9f, c.fun = 0.7f;
  return CritterReaction::Hatch;
}

namespace {

// Feeding, watering or playing with it while it sleeps just wakes it, cross.
bool wokenBy(Critter& c) {
  if (!c.asleep) return false;
  c.asleep = false;
  return true;
}

}  // namespace

namespace {
// Each kind thing brings it a little closer; less so the closer it is.
void befriend(Critter& c, float amount) { c.bond = clamp01(c.bond + amount * (1.0f - c.bond)); }
}  // namespace

bool critterAfterMidnight(int hour) { return hour >= 0 && hour < 6; }

bool critterIsGremlin(const Critter& c) { return c.hatched && c.gremlin > 0.0f; }

CritterReaction critterFeed(Critter& c, int localHour) {
  if (!c.hatched) return CritterReaction::None;
  if (wokenBy(c)) return CritterReaction::Grumpy;
  // A gremlin is never full, especially after midnight.
  const bool midnight = critterAfterMidnight(localHour);
  if (c.food > 0.92f && !midnight && c.gremlin <= 0.0f) return CritterReaction::Full;
  c.food = clamp01(c.food + 0.35f);
  c.lastFood = static_cast<int>(next(c) % kFoodCount);
  careHelps(c);
  ++c.meals;
  befriend(c, 0.03f);
  if (midnight) {
    const bool already = c.gremlin > 0.0f;
    c.gremlin = c.gremlin + kCritterGremlinFor > 2.0f * kCritterGremlinFor ? 2.0f * kCritterGremlinFor
                                                                           : c.gremlin + kCritterGremlinFor;
    if (!already) return CritterReaction::Gremlin;
  }
  return CritterReaction::Yum;
}

CritterReaction critterWater(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  if (wokenBy(c)) return CritterReaction::Grumpy;
  if (c.water > 0.95f) return CritterReaction::Multiply;  // never get it wet
  c.water = clamp01(c.water + 0.4f);
  careHelps(c);
  befriend(c, 0.02f);
  return CritterReaction::Gulp;
}

CritterReaction critterPlay(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  if (wokenBy(c)) return CritterReaction::Grumpy;
  c.fun = clamp01(c.fun + 0.3f);
  c.energy = clamp01(c.energy - 0.04f);
  careHelps(c);
  ++c.games;
  befriend(c, 0.04f);
  return CritterReaction::Play;
}

CritterReaction critterPet(Critter& c) {
  if (!c.hatched) return critterTapEgg(c);
  if (c.asleep) return CritterReaction::Purr;
  // Out of every 100 pets, how many get bitten.
  const uint32_t odds = c.gremlin > 0.0f ? 45 : (critterFeral(c) ? 50 : (c.fun < 0.2f ? 25 : 6));
  if (next(c) % 100 < odds) return CritterReaction::Bite;
  c.fun = clamp01(c.fun + 0.08f);
  c.neglect -= 0.05f * kHour;
  if (c.neglect < 0.0f) c.neglect = 0.0f;
  ++c.pets;
  befriend(c, 0.02f);
  return CritterReaction::Purr;
}

CritterReaction critterStroke(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  c.fun = clamp01(c.fun + 0.04f);
  c.neglect -= 0.03f * kHour;
  if (c.neglect < 0.0f) c.neglect = 0.0f;
  ++c.pets;
  befriend(c, 0.01f);
  c.gremlin = c.gremlin > 60.0f ? c.gremlin - 60.0f : 0.0f;  // each stroke calms a gremlin a minute's worth
  return CritterReaction::Purr;
}

CritterReaction critterFlash(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  c.asleep = false;
  c.gremlin = c.gremlin > 10.0f * 60.0f ? c.gremlin - 10.0f * 60.0f : 0.0f;
  return CritterReaction::Dazzled;
}

CritterReaction critterTickle(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  c.asleep = false;
  // A sulking one may nip; a friend never does.
  if ((critterFeral(c) && c.bond < 0.45f) || c.gremlin > 0.0f) {
    if (next(c) % 100 < 30) return CritterReaction::Bite;
  }
  c.fun = clamp01(c.fun + 0.1f);
  c.energy = clamp01(c.energy - 0.02f);
  c.neglect -= 0.04f * kHour;
  if (c.neglect < 0.0f) c.neglect = 0.0f;
  ++c.tickles;
  befriend(c, 0.015f);
  return CritterReaction::Giggle;
}

CritterBond critterBond(const Critter& c) {
  if (c.bond >= 0.8f) return CritterBond::Bestie;
  if (c.bond >= 0.45f) return CritterBond::Friend;
  if (c.bond >= 0.15f) return CritterBond::Buddy;
  return CritterBond::Stranger;
}

const char* critterBondName(CritterBond b) {
  switch (b) {
    case CritterBond::Stranger: return "new here";
    case CritterBond::Buddy: return "buddy";
    case CritterBond::Friend: return "friend";
    case CritterBond::Bestie: return "bestie";
  }
  return "";
}

const char* critterFavourite(const Critter& c) {
  const uint32_t counts[4] = {c.pets, c.tickles, c.meals, c.games};
  const char* names[4] = {"pets", "tickles", "snacks", "games"};
  int best = -1;
  for (int i = 0; i < 4; ++i) {
    if (counts[i] > 0 && (best < 0 || counts[i] > counts[best])) best = i;
  }
  return best < 0 ? nullptr : names[best];
}

const char* critterGreet(Critter& c, float away, uint32_t n) {
  ++c.visits;
  const bool long_ = away >= 24.0f * kHour;
  switch (critterBond(c)) {
    case CritterBond::Stranger: {
      static const char* const kSay[] = {"...oh. you.", "who are you again", "hm. hi."};
      return kSay[n % 3];
    }
    case CritterBond::Buddy: {
      static const char* const kSay[] = {"oh hi!", "you're back", "hey. hey you."};
      return long_ ? "where WERE you" : kSay[n % 3];
    }
    case CritterBond::Friend: {
      static const char* const kSay[] = {"YOU!", "missed you", "I saved you a sequin"};
      return long_ ? "I counted every second" : kSay[n % 3];
    }
    case CritterBond::Bestie: {
      static const char* const kSay[] = {"MY PERSON", "you came back!!", "best day. BEST day."};
      return long_ ? "never leave again. ever." : kSay[n % 3];
    }
  }
  return "hi";
}

CritterReaction critterSleep(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  if (c.asleep) {
    c.asleep = false;
    return CritterReaction::Grumpy;
  }
  c.asleep = true;
  return CritterReaction::Snore;
}

const char* critterLastFood(const Critter& c) {
  return kFoods[(c.lastFood >= 0 ? c.lastFood : 0) % kFoodCount];
}

namespace {

constexpr const char* kContent[] = {
    "I am 40% dust",
    "I saw the Man blink",
    "I counted your blinks",
    "the dust whispers your name",
    "I licked an art car",
    "is this a dream or a burn",
    "the bass is my mother",
    "I love you. I think.",
    "don't tell the rangers",
    "I can hear the lamps",
    "I have so many teeth (secret)",
    "I ate a moonbeam",
    "the moon owes me money",
    "I live in your pocket now",
    "you smell like sunscreen",
};
constexpr const char* kHungry[] = {
    "feed me a sequin",
    "is that a burrito",
    "I would eat a tent stake",
    "snack. snack. SNACK.",
    "I can smell bacon camp",
};
constexpr const char* kThirsty[] = {
    "water. WATER.",
    "my tongue is a cracker",
    "hydrate or diedrate",
    "I'm basically jerky",
    "pee clear, they said",
};
constexpr const char* kSleepy[] = {
    "no more techno pls",
    "sunrise set was a lie",
    "my eyes are sand",
    "put me in a shade structure",
};
constexpr const char* kBored[] = {
    "take me to the deep playa",
    "is this the chill dome",
    "do something weird",
    "I've counted every dust grain",
};
constexpr const char* kGremlin[] = {
    "SNACK TIME",
    "who made the rules anyway",
    "I'm in your walls now",
    "feed me again. I dare you",
    "midnight was a mistake",
    "hehehehehe",
    "no light. NO LIGHT.",
    "I'm going to the pool",
    "stroke me. if you dare",
    "this is my watch now",
};

constexpr const char* kHum[] = {
    "hmm hmm hmmmm",
    "hm hm hmm hmmmm",
    "never feed me after midnight",
    "keep me dry. please",
    "bright light bad",
    "hmmmmm",
};

constexpr const char* kFeral[] = {
    "I'm fine. I'm FINE.",
    "I live under the porta-potties now",
    "who are you",
    "the dust raised me",
    "I nip now. it's my thing",
};
constexpr const char* kAsleep[] = {"zzz", "zzz... bass...", "zzz... burrito...", "zzz... the Man..."};
constexpr const char* kGrub[] = {
    "blorp",
    "I am small and damp",
    "what is a playa",
    "everything is loud",
    "mlem",
};

template <size_t N>
const char* pick(const char* const (&list)[N], uint32_t n) {
  return list[n % N];
}

}  // namespace

const char* critterSays(CritterMood mood, CritterStage stage, uint32_t n) {
  switch (mood) {
    case CritterMood::Hungry: return pick(kHungry, n);
    case CritterMood::Thirsty: return pick(kThirsty, n);
    case CritterMood::Sleepy: return pick(kSleepy, n);
    case CritterMood::Bored: return pick(kBored, n);
    case CritterMood::Feral: return pick(kFeral, n);
    case CritterMood::Asleep: return pick(kAsleep, n);
    case CritterMood::Gremlin: return pick(kGremlin, n);
    case CritterMood::Content: break;
  }
  if (stage == CritterStage::Egg) return "...";
  if (stage == CritterStage::Grub) return pick(kGrub, n);
  // Now and then it hums to itself, and reminds you of the rules.
  if (n % 5 == 0) return pick(kHum, n / 5);
  return pick(kContent, n);
}

const char* critterStageName(CritterStage s) {
  switch (s) {
    case CritterStage::Egg: return "Egg";
    case CritterStage::Grub: return "Grub";
    case CritterStage::Moth: return "Dust Moth";
    case CritterStage::Elder: return "Elder";
  }
  return "";
}

void critterEncode(const Critter& c, int64_t now, char* out, size_t size) {
  // c2 (update 32) adds what it remembers of you, c3 (update 34) the
  // gremlin time; c1 and c2 lines still load.
  std::snprintf(out, size, "c3,%d,%d,%d,%.4f,%.4f,%.4f,%.4f,%.0f,%.0f,%lu,%d,%lld,%.4f,%lu,%lu,%lu,%lu,%lu,%.0f",
                c.hatched ? 1 : 0, c.cracks, c.asleep ? 1 : 0, c.food, c.water, c.energy, c.fun, c.age, c.neglect,
                static_cast<unsigned long>(c.seed), c.lastFood, static_cast<long long>(now), c.bond,
                static_cast<unsigned long>(c.pets), static_cast<unsigned long>(c.tickles),
                static_cast<unsigned long>(c.meals), static_cast<unsigned long>(c.games),
                static_cast<unsigned long>(c.visits), c.gremlin);
}

bool critterDecode(const char* text, Critter& c, int64_t* savedAt) {
  if (text == nullptr) return false;
  int hatched = 0, cracks = 0, asleep = 0, food = 0;
  float f = 0, w = 0, e = 0, fun = 0, age = 0, neglect = 0;
  unsigned long seed = 0;
  long long when = 0;
  float bond = 0;
  unsigned long pets = 0, tickles = 0, meals = 0, games = 0, visits = 0;
  float gremlin = 0;
  if (std::strncmp(text, "c3,", 3) == 0) {
    if (std::sscanf(text, "c3,%d,%d,%d,%f,%f,%f,%f,%f,%f,%lu,%d,%lld,%f,%lu,%lu,%lu,%lu,%lu,%f", &hatched, &cracks,
                    &asleep, &f, &w, &e, &fun, &age, &neglect, &seed, &food, &when, &bond, &pets, &tickles, &meals,
                    &games, &visits, &gremlin) != 19) {
      return false;
    }
  } else if (std::strncmp(text, "c2,", 3) == 0) {
    if (std::sscanf(text, "c2,%d,%d,%d,%f,%f,%f,%f,%f,%f,%lu,%d,%lld,%f,%lu,%lu,%lu,%lu,%lu", &hatched, &cracks,
                    &asleep, &f, &w, &e, &fun, &age, &neglect, &seed, &food, &when, &bond, &pets, &tickles, &meals,
                    &games, &visits) != 18) {
      return false;
    }
  } else if (std::sscanf(text, "c1,%d,%d,%d,%f,%f,%f,%f,%f,%f,%lu,%d,%lld", &hatched, &cracks, &asleep, &f, &w, &e,
                         &fun, &age, &neglect, &seed, &food, &when) != 12) {
    return false;
  }
  Critter n;
  n.bond = clamp01(bond);
  n.pets = static_cast<uint32_t>(pets), n.tickles = static_cast<uint32_t>(tickles);
  n.meals = static_cast<uint32_t>(meals), n.games = static_cast<uint32_t>(games);
  n.visits = static_cast<uint32_t>(visits);
  n.gremlin = gremlin > 0.0f ? (gremlin < 2.0f * kCritterGremlinFor ? gremlin : 2.0f * kCritterGremlinFor) : 0.0f;
  n.hatched = hatched != 0;
  n.cracks = cracks;
  n.asleep = asleep != 0;
  n.food = clamp01(f), n.water = clamp01(w), n.energy = clamp01(e), n.fun = clamp01(fun);
  n.age = age > 0.0f ? age : 0.0f;
  n.neglect = neglect > 0.0f ? neglect : 0.0f;
  n.seed = static_cast<uint32_t>(seed);
  n.lastFood = food >= 0 ? food % kFoodCount : 0;
  c = n;
  if (savedAt) *savedAt = when;
  return true;
}

}  // namespace fx
