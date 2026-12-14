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
  c.clean = 1.0f;  // a fresh diaper, so thirst shows
  TEST_ASSERT_EQUAL(static_cast<int>(CritterMood::Thirsty), static_cast<int>(critterMood(c)));
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Gulp), static_cast<int>(critterWater(c)));
}

static void test_it_grows_up() {
  Critter c = hatched();
  critterPass(c, 70 * 3600.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(CritterStage::Grub), static_cast<int>(critterStage(c)));
  critterPass(c, 3 * 3600.0f);  // three days old
  TEST_ASSERT_EQUAL(static_cast<int>(CritterStage::Moth), static_cast<int>(critterStage(c)));
  critterPass(c, 5 * 24 * 3600.0f);  // (a week at most at once)
  critterPass(c, 5 * 24 * 3600.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(CritterStage::Moth), static_cast<int>(critterStage(c)));
  critterPass(c, 24 * 3600.0f);  // fourteen days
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

// Update 9: put to bed fully rested, it still naps a while (it used to wake
// the same moment).
static void test_a_rested_pet_still_naps() {
  Critter c = hatched();
  c.energy = 1.0f;
  critterSleep(c);
  critterPass(c, 60.0f);
  TEST_ASSERT_TRUE(c.asleep);
  critterPass(c, 3600.0f);
  TEST_ASSERT_FALSE(c.asleep);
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

static void test_it_never_bites_and_sometimes_giggles() {
  Critter calm = hatched(), lonely = hatched();
  int giggles = 0;
  for (int i = 0; i < 400; ++i) {
    lonely.neglect = kCritterFeral * 1.5f;
    const auto a = critterPet(calm), b = critterPet(lonely);
    TEST_ASSERT_TRUE(a == CritterReaction::Purr || a == CritterReaction::Giggle);
    TEST_ASSERT_TRUE(b == CritterReaction::Purr || b == CritterReaction::Giggle);
    if (a == CritterReaction::Giggle) ++giggles;
  }
  TEST_ASSERT_TRUE(giggles > 60 && giggles < 200);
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


// Kids Puck update 4: a baby has a bottle and a diaper.
void test_a_baby_has_a_bottle_and_a_diaper() {
  using namespace fx;
  Critter c;
  for (int i = 0; i < kCritterHatchTaps; ++i) critterTapEgg(c);
  TEST_ASSERT_TRUE(critterBaby(c));
  c.food = 0.3f, c.water = 0.3f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Bottle), static_cast<int>(critterBottle(c)));
  TEST_ASSERT_TRUE(c.food > 0.6f && c.water > 0.6f);
  TEST_ASSERT_TRUE(c.clean < 1.0f);
  // Three hours on, the diaper needs changing and it says so.
  critterPass(c, 3.0f * 3600.0f);
  TEST_ASSERT_TRUE(c.clean < 0.05f);
  c.food = c.water = c.fun = c.energy = 0.9f;
  TEST_ASSERT_EQUAL(static_cast<int>(CritterMood::Messy), static_cast<int>(critterMood(c)));
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Fresh), static_cast<int>(critterChange(c)));
  TEST_ASSERT_EQUAL_FLOAT(1.0f, c.clean);
  TEST_ASSERT_EQUAL(static_cast<int>(CritterReaction::Full), static_cast<int>(critterChange(c)));
  // Grown up, no more diapers.
  critterPass(c, 3.0f * 24.0f * 3600.0f);
  TEST_ASSERT_FALSE(critterBaby(c));
  TEST_ASSERT_EQUAL_FLOAT(1.0f, c.clean);
  // The diaper is saved, and an older save line (no diaper) still loads.
  c.clean = 0.4f;
  char line[160];
  critterEncode(c, 0, line, sizeof(line));
  Critter d;
  TEST_ASSERT_TRUE(critterDecode(line, d, nullptr));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.4f, d.clean);
  TEST_ASSERT_TRUE(critterDecode("c1,1,5,0,0.5,0.5,0.5,0.5,100,0,123,2,0", d, nullptr));
  TEST_ASSERT_EQUAL_FLOAT(1.0f, d.clean);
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
  RUN_TEST(test_a_rested_pet_still_naps);
  RUN_TEST(test_feeding_it_asleep_wakes_it_cross);
  RUN_TEST(test_it_refuses_food_when_full);
  RUN_TEST(test_it_never_bites_and_sometimes_giggles);
  RUN_TEST(test_it_always_has_something_to_say);
  RUN_TEST(test_it_saves_and_loads);
  RUN_TEST(test_a_baby_has_a_bottle_and_a_diaper);
  return UNITY_END();
}
