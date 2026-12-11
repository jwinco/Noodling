#include <unity.h>

#include <cstring>

#include "fx/critter.h"

void setUp() {}
void tearDown() {}

using namespace fx;

static Critter hatched() {
  Critter c;
  for (int i = 0; i < kCritterHatchTaps; ++i) critterTapEgg(c);
  return c;
}

static void test_the_egg_hatches_after_five_taps() {
  Critter c;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterStage::Egg), static_cast<int>(critterStage(c)));
  for (int i = 0; i < kCritterHatchTaps - 1; ++i) {
    TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Crack), static_cast<int>(critterTapEgg(c)));
  }
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Hatch), static_cast<int>(critterTapEgg(c)));
  TEST_ASSERT_EQUAL(static_cast<int>(CritterStage::Grub), static_cast<int>(critterStage(c)));
}

static void test_an_egg_needs_nothing() {
  Critter c;
  const float food = c.food;
  critterPass(c, 48 * 3600.0f);
  TEST_ASSERT_EQUAL_FLOAT(food, c.food);
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::None), static_cast<int>(critterFeed(c)));
}

static void test_it_gets_thirsty_first() {
  Critter c = hatched();
  c.food = c.water = c.fun = c.energy = 1.0f;
  critterPass(c, 3 * 3600.0f, 1.0f);  // music keeps it amused
  TEST_ASSERT_TRUE(c.water < c.food);
  critterPass(c, 3 * 3600.0f, 1.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(CritterMood::Thirsty), static_cast<int>(critterMood(c)));
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Gulp), static_cast<int>(critterWater(c)));
}

static void test_it_grows_up() {
  Critter c = hatched();
  critterPass(c, 7 * 3600.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(CritterStage::Moth), static_cast<int>(critterStage(c)));
  critterPass(c, 72 * 3600.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(CritterStage::Elder), static_cast<int>(critterStage(c)));
}

static void test_neglect_makes_it_feral_and_care_brings_it_back() {
  Critter c = hatched();
  critterPass(c, 3 * 24 * 3600.0f);
  TEST_ASSERT_TRUE(critterFeral(c));
  TEST_ASSERT_EQUAL(static_cast<int>(CritterMood::Feral), static_cast<int>(critterMood(c)));
  for (int hour = 0; hour < 12 && critterFeral(c); ++hour) {
    critterFeed(c);
    critterWater(c);
    critterPlay(c);
    if (c.energy < 0.5f) {
      critterSleep(c);
      critterPass(c, 2 * 3600.0f);
    }
    critterPass(c, 3600.0f);
  }
  TEST_ASSERT_FALSE(critterFeral(c));
}

static void test_stroking_never_bites() {
  Critter c = hatched();
  c.neglect = kCritterFeral * 1.5f;
  for (int i = 0; i < 200; ++i) {
    TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Purr), static_cast<int>(critterStroke(c)));
  }
  TEST_ASSERT_FALSE(critterFeral(c));  // enough strokes bring it round
}

static void test_it_never_dies() {
  Critter c = hatched();
  critterPass(c, 1e9f);
  TEST_ASSERT_TRUE(c.hatched);
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Yum), static_cast<int>(critterFeed(c)));
}

static void test_sleep_restores_it_and_it_wakes_itself() {
  Critter c = hatched();
  c.energy = 0.1f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Snore), static_cast<int>(critterSleep(c)));
  TEST_ASSERT_EQUAL(static_cast<int>(CritterMood::Asleep), static_cast<int>(critterMood(c)));
  critterPass(c, 2 * 3600.0f);
  TEST_ASSERT_FALSE(c.asleep);
  TEST_ASSERT_TRUE(c.energy > 0.95f);
}

static void test_feeding_it_asleep_wakes_it_cross() {
  Critter c = hatched();
  critterSleep(c);
  const float food = c.food;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Grumpy), static_cast<int>(critterFeed(c)));
  TEST_ASSERT_FALSE(c.asleep);
  TEST_ASSERT_EQUAL_FLOAT(food, c.food);
}

static void test_it_refuses_food_when_full() {
  Critter c = hatched();
  c.food = 1.0f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Full), static_cast<int>(critterFeed(c)));
}

static void test_a_feral_one_bites_more() {
  Critter calm = hatched(), feral = hatched();
  feral.neglect = kCritterFeral * 1.5f;
  int calmBites = 0, feralBites = 0;
  for (int i = 0; i < 400; ++i) {
    calm.fun = 0.6f;
    if (critterPet(calm) == CritterReaction::Bite) ++calmBites;
    feral.neglect = kCritterFeral * 1.5f;
    if (critterPet(feral) == CritterReaction::Bite) ++feralBites;
  }
  TEST_ASSERT_TRUE(calmBites > 0);  // it is a little off, after all
  TEST_ASSERT_TRUE(feralBites > 3 * calmBites);
}

static void test_it_always_has_something_to_say() {
  for (int m = 0; m <= static_cast<int>(CritterMood::Asleep); ++m) {
    for (int s = 0; s <= static_cast<int>(CritterStage::Elder); ++s) {
      for (uint32_t n = 0; n < 20; ++n) {
        const char* t = critterSays(static_cast<CritterMood>(m), static_cast<CritterStage>(s), n);
        TEST_ASSERT_NOT_NULL(t);
        TEST_ASSERT_TRUE(std::strlen(t) > 0 && std::strlen(t) < 40);
      }
    }
  }
}

static void test_it_saves_and_loads() {
  Critter c = hatched();
  critterPass(c, 5 * 3600.0f);
  critterFeed(c);
  critterSleep(c);
  char text[160];
  critterEncode(c, 1800000000LL, text, sizeof(text));
  Critter d;
  int64_t when = 0;
  TEST_ASSERT_TRUE(critterDecode(text, d, &when));
  TEST_ASSERT_EQUAL_INT64(1800000000LL, when);
  TEST_ASSERT_TRUE(d.hatched && d.asleep);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, c.food, d.food);
  TEST_ASSERT_FLOAT_WITHIN(1.0f, c.age, d.age);
  TEST_ASSERT_EQUAL_UINT32(c.seed, d.seed);
  TEST_ASSERT_EQUAL_STRING(critterLastFood(c), critterLastFood(d));
  Critter e;
  TEST_ASSERT_FALSE(critterDecode("tally,1,2", e, &when));
  TEST_ASSERT_FALSE(e.hatched);
}

static void test_care_makes_a_friend_it_remembers() {
  Critter c = hatched();
  TEST_ASSERT_EQUAL(static_cast<int>(CritterBond::Stranger), static_cast<int>(critterBond(c)));
  TEST_ASSERT_NULL(critterFavourite(c));
  for (int i = 0; i < 60; ++i) {
    critterStroke(c);
    critterTickle(c);
    critterPlay(c);
  }
  TEST_ASSERT_EQUAL(static_cast<int>(CritterBond::Bestie), static_cast<int>(critterBond(c)));
  TEST_ASSERT_TRUE(c.bond <= 1.0f);
  TEST_ASSERT_EQUAL_UINT32(60, c.tickles);
  // Stroked 60 times, tickled 60, played 60: a tie goes to the first, pets.
  TEST_ASSERT_EQUAL_STRING("pets", critterFavourite(c));
  critterTickle(c);
  TEST_ASSERT_EQUAL_STRING("tickles", critterFavourite(c));
}

static void test_neglect_cools_a_friendship_but_never_to_below_zero() {
  Critter c = hatched();
  c.bond = 0.9f;
  critterPass(c, kCritterMaxPass);  // a week alone
  critterPass(c, kCritterMaxPass);
  TEST_ASSERT_TRUE(c.bond < 0.9f);
  TEST_ASSERT_TRUE(c.bond >= 0.0f);
  // Looked after, a short time away costs nothing.
  Critter d = hatched();
  d.bond = 0.5f;
  critterPass(d, 600.0f);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.5f, d.bond);
}

static void test_tickling_giggles_and_wakes_it() {
  Critter c = hatched();
  c.asleep = true;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Giggle), static_cast<int>(critterTickle(c)));
  TEST_ASSERT_FALSE(c.asleep);
  Critter egg;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::None), static_cast<int>(critterTickle(egg)));
  // A friend never nips, even sulking.
  Critter f = hatched();
  f.bond = 0.6f;
  f.neglect = kCritterFeral * 2.0f;
  for (int i = 0; i < 200; ++i) {
    TEST_ASSERT_NOT_EQUAL(static_cast<int>(CritterReaction::Bite), static_cast<int>(critterTickle(f)));
  }
}

static void test_greetings_warm_up_and_count_visits() {
  Critter c = hatched();
  const char* cold = critterGreet(c, 7200.0f, 0);
  c.bond = 0.95f;
  const char* warm = critterGreet(c, 7200.0f, 0);
  TEST_ASSERT_TRUE(std::strcmp(cold, warm) != 0);
  TEST_ASSERT_EQUAL_UINT32(2, c.visits);
}

static void test_memories_are_saved_and_old_saves_still_load() {
  Critter c = hatched();
  c.bond = 0.42f;
  c.pets = 7, c.tickles = 3, c.meals = 5, c.games = 2, c.visits = 9;
  char text[160];
  critterEncode(c, 1800000000LL, text, sizeof(text));
  Critter d;
  int64_t when = 0;
  TEST_ASSERT_TRUE(critterDecode(text, d, &when));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.42f, d.bond);
  TEST_ASSERT_EQUAL_UINT32(7, d.pets);
  TEST_ASSERT_EQUAL_UINT32(3, d.tickles);
  TEST_ASSERT_EQUAL_UINT32(5, d.meals);
  TEST_ASSERT_EQUAL_UINT32(2, d.games);
  TEST_ASSERT_EQUAL_UINT32(9, d.visits);
  TEST_ASSERT_TRUE(when == 1800000000LL);
  // An update 27 to 31 save: everything loads, the memories start fresh.
  Critter e;
  TEST_ASSERT_TRUE(critterDecode("c1,1,5,0,0.5000,0.6000,0.7000,0.8000,3600,0,99,2,1800000000", e, &when));
  TEST_ASSERT_TRUE(e.hatched);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.6f, e.water);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, e.bond);
}

static void test_a_midnight_snack_makes_a_gremlin() {
  Critter c = hatched();
  c.food = 0.3f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Yum), static_cast<int>(critterFeed(c, 20)));
  TEST_ASSERT_FALSE(critterIsGremlin(c));
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Yum), static_cast<int>(critterFeed(c, -1)));  // time unknown
  c.food = 0.3f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Gremlin), static_cast<int>(critterFeed(c, 1)));
  TEST_ASSERT_TRUE(critterIsGremlin(c));
  TEST_ASSERT_EQUAL(static_cast<int>(CritterMood::Gremlin), static_cast<int>(critterMood(c)));
  // A gremlin is never full, and more snacks keep it one longer (up to a limit).
  const float left = c.gremlin;
  c.food = 1.0f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Yum), static_cast<int>(critterFeed(c, 2)));
  TEST_ASSERT_TRUE(c.gremlin > left);
  for (int i = 0; i < 10; ++i) critterFeed(c, 3);
  TEST_ASSERT_TRUE(c.gremlin <= 2.0f * kCritterGremlinFor);
  // Six in the morning is safe again.
  TEST_ASSERT_FALSE(critterAfterMidnight(6));
  TEST_ASSERT_TRUE(critterAfterMidnight(0));
}

static void test_light_strokes_and_time_bring_it_back() {
  Critter c = hatched();
  c.gremlin = kCritterGremlinFor;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Dazzled), static_cast<int>(critterFlash(c)));
  TEST_ASSERT_FLOAT_WITHIN(1.0f, kCritterGremlinFor - 600.0f, c.gremlin);
  critterStroke(c);
  TEST_ASSERT_FLOAT_WITHIN(1.0f, kCritterGremlinFor - 660.0f, c.gremlin);
  critterPass(c, kCritterGremlinFor);
  TEST_ASSERT_FALSE(critterIsGremlin(c));
}

static void test_never_get_it_wet() {
  Critter c = hatched();
  c.water = 0.5f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Gulp), static_cast<int>(critterWater(c)));
  c.water = 1.0f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Multiply), static_cast<int>(critterWater(c)));
}

static void test_a_gremlin_is_saved_too() {
  Critter c = hatched();
  c.gremlin = 1234.0f;
  c.bond = 0.5f;
  char text[200];
  critterEncode(c, 0, text, sizeof(text));
  Critter d;
  int64_t when = 0;
  TEST_ASSERT_TRUE(critterDecode(text, d, &when));
  TEST_ASSERT_FLOAT_WITHIN(1.0f, 1234.0f, d.gremlin);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.5f, d.bond);
  // An update 32 or 33 save still loads, not a gremlin.
  Critter e;
  TEST_ASSERT_TRUE(critterDecode("c2,1,5,0,0.8,0.8,0.9,0.7,30000,0,777,1,0,0.7,30,12,6,4,3", e, &when));
  TEST_ASSERT_FALSE(critterIsGremlin(e));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.7f, e.bond);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_the_egg_hatches_after_five_taps);
  RUN_TEST(test_an_egg_needs_nothing);
  RUN_TEST(test_it_gets_thirsty_first);
  RUN_TEST(test_it_grows_up);
  RUN_TEST(test_neglect_makes_it_feral_and_care_brings_it_back);
  RUN_TEST(test_stroking_never_bites);
  RUN_TEST(test_it_never_dies);
  RUN_TEST(test_sleep_restores_it_and_it_wakes_itself);
  RUN_TEST(test_feeding_it_asleep_wakes_it_cross);
  RUN_TEST(test_it_refuses_food_when_full);
  RUN_TEST(test_a_feral_one_bites_more);
  RUN_TEST(test_it_always_has_something_to_say);
  RUN_TEST(test_it_saves_and_loads);
  RUN_TEST(test_care_makes_a_friend_it_remembers);
  RUN_TEST(test_neglect_cools_a_friendship_but_never_to_below_zero);
  RUN_TEST(test_tickling_giggles_and_wakes_it);
  RUN_TEST(test_greetings_warm_up_and_count_visits);
  RUN_TEST(test_memories_are_saved_and_old_saves_still_load);
  RUN_TEST(test_a_midnight_snack_makes_a_gremlin);
  RUN_TEST(test_light_strokes_and_time_bring_it_back);
  RUN_TEST(test_never_get_it_wet);
  RUN_TEST(test_a_gremlin_is_saved_too);
  return UNITY_END();
}
