#include "fx/critter.h"

#include <cstdio>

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

// A baby's diaper lasts about three hours, less after a bottle.
constexpr float kCleanLasts = 3.0f * kHour;
// Update 5: two weeks to grow up. A baby for 3 days, a moth until day 14.
constexpr float kGrubUntil = 3.0f * 24.0f * kHour;
constexpr float kMothUntil = 14.0f * 24.0f * kHour;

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
    "a strawberry",  "a cookie",       "a blueberry",   "a pancake",     "a carrot",
    "a moonbeam",    "a snowflake",    "a gingerbread man", "some honey", "a candy cane",
    "a noodle",      "a grape",        "a cheese cube", "a star",        "a sugar plum",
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
    const float slow = c.asleep ? 0.5f : 1.0f;
    if (c.age < kGrubUntil) {
      c.clean = clamp01(c.clean - slow * dt / kCleanLasts);
    } else {
      c.clean = 1.0f;  // big moths don't wear diapers
    }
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

// Kids Puck update 33 (the owner: "I really don't like anything that creates
// emotional attachment and guilt in order to keep kids engaged. None of
// that"): the pet is never lonely or sulking, however long it was left.
// `neglect` is still counted and saved, so old save lines load as before.
bool critterFeral(const Critter& c) {
  (void)c;
  return false;
}

CritterMood critterMood(const Critter& c) {
  if (!c.hatched) return CritterMood::Content;
  if (c.asleep) return CritterMood::Asleep;
  if (critterFeral(c)) return CritterMood::Feral;
  // The most urgent need wins.
  float worst = 0.25f;
  CritterMood mood = CritterMood::Content;
  if (c.water < worst) worst = c.water, mood = CritterMood::Thirsty;
  if (c.food < worst) worst = c.food, mood = CritterMood::Hungry;
  if (c.energy < 0.2f && c.energy < worst) worst = c.energy, mood = CritterMood::Sleepy;
  if (c.fun < worst) worst = c.fun, mood = CritterMood::Bored;
  if (critterBaby(c) && c.clean < worst) mood = CritterMood::Messy;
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

CritterReaction critterFeed(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  if (wokenBy(c)) return CritterReaction::Grumpy;
  if (c.food > 0.92f) return CritterReaction::Full;
  c.food = clamp01(c.food + 0.35f);
  c.lastFood = static_cast<int>(next(c) % kFoodCount);
  careHelps(c);
  return CritterReaction::Yum;
}

CritterReaction critterWater(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  if (wokenBy(c)) return CritterReaction::Grumpy;
  if (c.water > 0.95f) return CritterReaction::Full;
  c.water = clamp01(c.water + 0.4f);
  careHelps(c);
  return CritterReaction::Gulp;
}

bool critterBaby(const Critter& c) { return c.hatched && c.age < kGrubUntil; }

CritterReaction critterBottle(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  if (wokenBy(c)) return CritterReaction::Grumpy;
  if (c.food > 0.92f && c.water > 0.92f) return CritterReaction::Full;
  c.food = clamp01(c.food + 0.35f);
  c.water = clamp01(c.water + 0.4f);
  c.clean = clamp01(c.clean - 0.15f);
  careHelps(c);
  return CritterReaction::Bottle;
}

CritterReaction critterChange(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  // A sleeping baby can be changed without waking it.
  if (c.clean > 0.9f) return CritterReaction::Full;
  c.clean = 1.0f;
  careHelps(c);
  return CritterReaction::Fresh;
}

CritterReaction critterPlay(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  if (wokenBy(c)) return CritterReaction::Grumpy;
  c.fun = clamp01(c.fun + 0.3f);
  c.energy = clamp01(c.energy - 0.04f);
  careHelps(c);
  return CritterReaction::Play;
}

CritterReaction critterPet(Critter& c) {
  if (!c.hatched) return critterTapEgg(c);
  if (c.asleep) return CritterReaction::Purr;
  // It never bites: out of every 100 pets, about 30 tickle and make it giggle.
  const bool tickled = next(c) % 100 < 30;
  c.fun = clamp01(c.fun + 0.08f);
  c.neglect -= 0.05f * kHour;
  if (c.neglect < 0.0f) c.neglect = 0.0f;
  return tickled ? CritterReaction::Giggle : CritterReaction::Purr;
}

CritterReaction critterStroke(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  c.fun = clamp01(c.fun + 0.04f);
  c.neglect -= 0.03f * kHour;
  if (c.neglect < 0.0f) c.neglect = 0.0f;
  return CritterReaction::Purr;
}

CritterReaction critterSleep(Critter& c) {
  if (!c.hatched) return CritterReaction::None;
  if (c.asleep) {
    c.asleep = false;
    return CritterReaction::Grumpy;
  }
  c.asleep = true;
  // Kids Puck update 9: rested or not, it naps at least a little (about 12
  // minutes). Before, a pet put to bed with full energy woke the same moment.
  if (c.energy > 0.9f) c.energy = 0.9f;
  return CritterReaction::Snore;
}

const char* critterLastFood(const Critter& c) {
  return kFoods[(c.lastFood >= 0 ? c.lastFood : 0) % kFoodCount];
}

namespace {

constexpr const char* kContent[] = {
    "I like butterflies",
    "the grass is tickly",
    "I can hop!",
    "I like your smile",
    "I can fly! a little.",
    "I ate a moonbeam",
    "do you like to dance?",
    "my wings are sparkly",
    "I'm a little bit fluffy",
    "the moon is my nightlight",
    "sing me a song?",
    "I had a happy dream",
    "I like bubbles",
    "hug!",
    "I can see the stars",
    "is it snowing?",
    "what a nice day",
};
constexpr const char* kHungry[] = {
    "my tummy is rumbly",
    "snack time?",
    "I'm hungry!",
    "can I have a cookie?",
    "yum yum!",
};
constexpr const char* kThirsty[] = {
    "I'm thirsty!",
    "drink of water?",
    "water time!",
    "my mouth is dry",
};
constexpr const char* kSleepy[] = {
    "I'm sleepy...",
    "*yawn*",
    "time for bed?",
    "my eyes are heavy",
};
constexpr const char* kBored[] = {
    "let's play!",
    "play with me?",
    "want to play?",
    "let's dance!",
};
constexpr const char* kFeral[] = {
    "hello!",
    "what a nice day",
    "let's play!",
    "hi there!",
};
constexpr const char* kMessy[] = {
    "uh oh! stinky!",
    "new diaper time!",
    "new diaper?",
    "pee-yew!",
};
constexpr const char* kAsleep[] = {"zzz", "zzz... cookies...", "zzz... stars...", "zzz..."};
constexpr const char* kGrub[] = {
    "goo goo!",
    "I'm new!",
    "what's that?",
    "hello world!",
    "mama?",
    "I'm tiny",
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
    case CritterMood::Messy: return pick(kMessy, n);
    case CritterMood::Content: break;
  }
  if (stage == CritterStage::Egg) return "...";
  if (stage == CritterStage::Grub) return pick(kGrub, n);
  return pick(kContent, n);
}

const char* critterStageName(CritterStage s) {
  switch (s) {
    case CritterStage::Egg: return "Egg";
    case CritterStage::Grub: return "Baby";
    case CritterStage::Moth: return "Moth";
    case CritterStage::Elder: return "Big Moth";
  }
  return "";
}

void critterEncode(const Critter& c, int64_t now, char* out, size_t size) {
  std::snprintf(out, size, "c1,%d,%d,%d,%.4f,%.4f,%.4f,%.4f,%.0f,%.0f,%lu,%d,%lld,%.4f", c.hatched ? 1 : 0, c.cracks,
                c.asleep ? 1 : 0, c.food, c.water, c.energy, c.fun, c.age, c.neglect,
                static_cast<unsigned long>(c.seed), c.lastFood, static_cast<long long>(now), c.clean);
}

bool critterDecode(const char* text, Critter& c, int64_t* savedAt) {
  if (text == nullptr) return false;
  int hatched = 0, cracks = 0, asleep = 0, food = 0;
  float f = 0, w = 0, e = 0, fun = 0, age = 0, neglect = 0;
  unsigned long seed = 0;
  long long when = 0;
  float clean = 1.0f;  // saved since update 4; older lines have none
  if (std::sscanf(text, "c1,%d,%d,%d,%f,%f,%f,%f,%f,%f,%lu,%d,%lld,%f", &hatched, &cracks, &asleep, &f, &w, &e, &fun,
                  &age, &neglect, &seed, &food, &when, &clean) < 12) {
    return false;
  }
  Critter n;
  n.hatched = hatched != 0;
  n.cracks = cracks;
  n.asleep = asleep != 0;
  n.food = clamp01(f), n.water = clamp01(w), n.energy = clamp01(e), n.fun = clamp01(fun);
  n.age = age > 0.0f ? age : 0.0f;
  n.neglect = neglect > 0.0f ? neglect : 0.0f;
  n.seed = static_cast<uint32_t>(seed);
  n.clean = clamp01(clean);
  n.lastFood = food >= 0 ? food % kFoodCount : 0;
  c = n;
  if (savedAt) *savedAt = when;
  return true;
}

}  // namespace fx
