#include <unity.h>

#include <cmath>

#include "fx/sway.h"

void setUp() {}
void tearDown() {}

static float run(fx::Sway& s, float seconds, float gx, float gy) {
  for (float t = 0.0f; t < seconds; t += 1.0f / 60.0f) s.update(1.0f / 60.0f, gx, gy);
  return s.angle();
}

static void test_upright_it_stays_near_the_middle_but_moves() {
  fx::Sway s;
  float lo = 1.0f, hi = -1.0f;
  for (int i = 0; i < 60 * 30; ++i) {
    const float a = s.update(1.0f / 60.0f, 0.0f, 1.0f);
    lo = a < lo ? a : lo;
    hi = a > hi ? a : hi;
  }
  TEST_ASSERT_TRUE(hi < 0.08f && lo > -0.08f);
  TEST_ASSERT_TRUE(hi - lo > 0.01f);  // never frozen
}

static void test_tilted_it_leans_part_of_the_way() {
  fx::Sway s;
  const float tilt = 0.5236f;  // 30 degrees, gravity toward the right
  const float a = run(s, 10.0f, std::sin(tilt), std::cos(tilt));
  TEST_ASSERT_FLOAT_WITHIN(0.07f, 0.35f * tilt, a);
}

static void test_a_flame_leans_the_other_way() {
  fx::SwayConfig c;
  c.follow = -1.0f;
  fx::Sway s(c);
  const float a = run(s, 10.0f, 0.5f, 0.866f);
  TEST_ASSERT_TRUE(a < -0.4f);
}

static void test_a_jolt_swings_it_then_it_settles() {
  fx::Sway s;
  run(s, 5.0f, 0.0f, 1.0f);
  float most = 0.0f;
  for (int i = 0; i < 6; ++i) s.update(1.0f / 60.0f, 1.2f, 1.0f);  // a quick shove
  for (int i = 0; i < 60; ++i) {
    const float a = std::fabs(s.update(1.0f / 60.0f, 0.0f, 1.0f));
    most = a > most ? a : most;
  }
  TEST_ASSERT_TRUE(most > 0.1f);
  TEST_ASSERT_TRUE(std::fabs(run(s, 8.0f, 0.0f, 1.0f)) < 0.08f);
}

static void test_flat_on_a_table_it_stays_calm() {
  fx::Sway s;
  TEST_ASSERT_TRUE(std::fabs(run(s, 10.0f, 0.05f, 0.02f)) < 0.08f);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_upright_it_stays_near_the_middle_but_moves);
  RUN_TEST(test_tilted_it_leans_part_of_the_way);
  RUN_TEST(test_a_flame_leans_the_other_way);
  RUN_TEST(test_a_jolt_swings_it_then_it_settles);
  RUN_TEST(test_flat_on_a_table_it_stays_calm);
  return UNITY_END();
}
