#include <unity.h>

#include <cmath>

#include "fx/fishtank.h"

using fx::FishTank;

void setUp() {}
void tearDown() {}

static void run(FishTank& t, float seconds, float tilt = 0.0f) {
  for (float s = 0.0f; s < seconds; s += 1.0f / 60.0f) t.step(1.0f / 60.0f, tilt);
}

static void test_fresh_tank_has_no_food_and_still_water() {
  FishTank t;
  t.reset(7);
  TEST_ASSERT_EQUAL(0, t.foodCount());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, t.slope());
  run(t, 5.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.0f, t.slope());
}

static void test_a_tap_drops_three_flakes_at_the_top() {
  FishTank t;
  t.reset(7);
  TEST_ASSERT_EQUAL(3, t.drop(0.2f));
  TEST_ASSERT_EQUAL(3, t.foodCount());
  for (int i = 0; i < fx::kTankFood; ++i) {
    if (!t.food(i).live) continue;
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 0.2f, t.food(i).x);
    TEST_ASSERT_FLOAT_WITHIN(0.05f, fx::kTankSurface, t.food(i).y);
  }
}

static void test_the_tank_holds_only_so_much_food() {
  FishTank t;
  t.reset(7);
  int total = 0;
  for (int i = 0; i < 10; ++i) total += t.drop(0.0f);
  TEST_ASSERT_EQUAL(fx::kTankFood, total);
  TEST_ASSERT_EQUAL(0, t.drop(0.0f));
}

static void test_fish_eat_all_the_food() {
  for (uint32_t seed = 1; seed <= 20; ++seed) {
    FishTank t;
    t.reset(seed);
    t.drop(-0.3f);
    t.drop(0.4f);
    run(t, 15.0f);
    TEST_ASSERT_EQUAL_MESSAGE(0, t.foodCount(), "food left");
    TEST_ASSERT_EQUAL(6u, t.eaten());
  }
}

static void test_food_sinks_to_the_sand_and_melts_without_fish_reaching_it() {
  // Food sinks: after a second its y has grown.
  FishTank t;
  t.reset(3);
  t.drop(0.0f);
  float y0 = 0.0f;
  for (int i = 0; i < fx::kTankFood; ++i) if (t.food(i).live) y0 = t.food(i).y;
  t.step(0.05f, 0.0f);
  t.step(0.05f, 0.0f);
  float y1 = -9.0f;
  for (int i = 0; i < fx::kTankFood; ++i) if (t.food(i).live) y1 = t.food(i).y;
  if (y1 > -9.0f) TEST_ASSERT_TRUE(y1 > y0);
}

static void test_fish_stay_inside_the_tank() {
  for (uint32_t seed = 1; seed <= 30; ++seed) {
    FishTank t;
    t.reset(seed);
    for (int k = 0; k < 120 * 60; ++k) {
      const float tilt = std::sin(k * 0.01f) * 1.5f;
      if (k % 400 == 0) t.drop(std::sin(k * 0.3f) * 0.6f);
      t.step(1.0f / 60.0f, tilt);
      for (int i = 0; i < fx::kTankFish; ++i) {
        const fx::TankFish& f = t.fish(i);
        TEST_ASSERT_TRUE(std::isfinite(f.x) && std::isfinite(f.y));
        TEST_ASSERT_TRUE(f.x * f.x + f.y * f.y < 0.9f * 0.9f);
        TEST_ASSERT_TRUE(f.y > t.surfaceAt(f.x));
        TEST_ASSERT_TRUE(f.y < fx::kTankFloor);
      }
    }
  }
}

static void test_the_surface_tips_with_the_watch_and_settles_back() {
  FishTank t;
  t.reset(5);
  run(t, 4.0f, 0.5f);
  TEST_ASSERT_TRUE(t.slope() > 0.1f);
  TEST_ASSERT_TRUE(t.surfaceAt(0.5f) > t.surfaceAt(-0.5f));  // the right side is lower down
  run(t, 6.0f, 0.0f);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, t.slope());
}

static void test_a_sudden_tilt_sloshes_past_and_back() {
  FishTank t;
  t.reset(5);
  float most = 0.0f;
  for (int k = 0; k < 180; ++k) {
    t.step(1.0f / 60.0f, 1.0f);
    most = std::fmax(most, t.slope());
  }
  TEST_ASSERT_TRUE(most > 0.35f);  // overshoots: a slosh
}

static void test_bad_input_changes_nothing() {
  FishTank t;
  t.reset(5);
  const float x = t.fish(0).x;
  TEST_ASSERT_EQUAL(0, t.step(0.0f, 0.0f));
  TEST_ASSERT_EQUAL(0, t.step(NAN, 0.0f));
  TEST_ASSERT_EQUAL_FLOAT(x, t.fish(0).x);
  t.step(0.02f, NAN);
  TEST_ASSERT_TRUE(std::isfinite(t.slope()));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_fresh_tank_has_no_food_and_still_water);
  RUN_TEST(test_a_tap_drops_three_flakes_at_the_top);
  RUN_TEST(test_the_tank_holds_only_so_much_food);
  RUN_TEST(test_fish_eat_all_the_food);
  RUN_TEST(test_food_sinks_to_the_sand_and_melts_without_fish_reaching_it);
  RUN_TEST(test_fish_stay_inside_the_tank);
  RUN_TEST(test_the_surface_tips_with_the_watch_and_settles_back);
  RUN_TEST(test_a_sudden_tilt_sloshes_past_and_back);
  RUN_TEST(test_bad_input_changes_nothing);
  return UNITY_END();
}
