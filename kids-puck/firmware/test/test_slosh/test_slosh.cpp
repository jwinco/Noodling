#include <unity.h>

#include <cmath>

#include "fx/slosh.h"

void setUp() {}
void tearDown() {}

static void run(fx::Slosh& s, float seconds, float x, float y) {
  for (float t = 0.0f; t < seconds; t += 1.0f / 60.0f) fx::sloshUpdate(s, 1.0f / 60.0f, x, y);
}

static void test_level_when_upright() {
  fx::Slosh s;
  fx::sloshBegin(s, 0.0f, 1.0f);
  run(s, 2.0f, 0.0f, 1.0f);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, s.angle);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, fx::sloshRoughness(s));
}

static void test_turns_to_follow_the_pull() {
  fx::Slosh s;
  fx::sloshBegin(s, 0.0f, 1.0f);
  run(s, 4.0f, 1.0f, 0.0f);  // turned a quarter: pull to the right
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 1.5708f, s.angle);
}

static void test_overshoots_then_settles() {
  fx::Slosh s;
  fx::sloshBegin(s, 0.0f, 1.0f);
  float most = 0.0f;
  for (int i = 0; i < 120; ++i) {
    fx::sloshUpdate(s, 1.0f / 60.0f, 0.5f, 0.866f);  // 30 degrees
    most = s.angle > most ? s.angle : most;
  }
  TEST_ASSERT_TRUE(most > 0.5236f);  // swung past
  run(s, 6.0f, 0.5f, 0.866f);
  TEST_ASSERT_FLOAT_WITHIN(0.02f, 0.5236f, s.angle);
}

static void test_a_turn_makes_waves_that_die_away() {
  fx::Slosh s;
  fx::sloshBegin(s, 0.0f, 1.0f);
  run(s, 0.5f, 0.7f, 0.7f);
  TEST_ASSERT_TRUE(fx::sloshRoughness(s) > 0.005f);
  run(s, 12.0f, 0.7f, 0.7f);
  TEST_ASSERT_TRUE(fx::sloshRoughness(s) < 0.005f);
}

static void test_kick_makes_a_bump_and_keeps_the_amount() {
  fx::Slosh s;
  fx::sloshBegin(s, 0.0f, 1.0f);
  fx::sloshKick(s, 0.0f, 0.1f);
  run(s, 0.1f, 0.0f, 1.0f);
  TEST_ASSERT_TRUE(fx::sloshHeight(s, 0.0f) > 0.01f);
  float sum = 0.0f;
  for (float h : s.height) sum += h;
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, sum);
}

static void test_hard_shaking_stays_bounded() {
  fx::Slosh s;
  fx::sloshBegin(s, 0.0f, 1.0f);
  for (int i = 0; i < 600; ++i) {
    const float side = (i / 6) % 2 ? 3.0f : -3.0f;
    fx::sloshUpdate(s, 1.0f / 60.0f, side, 1.0f);
    if (i % 20 == 0) fx::sloshKick(s, -0.5f, 0.3f);
  }
  TEST_ASSERT_TRUE(fx::sloshRoughness(s) <= 0.351f);
  TEST_ASSERT_TRUE(std::isfinite(s.angle));
}

static void test_flat_keeps_the_last_direction_and_long_frames_are_safe() {
  fx::Slosh s;
  fx::sloshBegin(s, 1.0f, 0.0f);
  run(s, 1.0f, 0.0f, 0.0f);  // lying flat
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 1.5708f, s.angle);
  fx::sloshUpdate(s, 5.0f, 0.0f, 1.0f);  // a long hitch
  fx::sloshUpdate(s, 0.0f, 0.0f, 1.0f);
  fx::sloshUpdate(s, -1.0f, 0.0f, 1.0f);
  TEST_ASSERT_TRUE(std::isfinite(s.angle));
  TEST_ASSERT_TRUE(fx::sloshRoughness(s) <= 0.351f);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_level_when_upright);
  RUN_TEST(test_turns_to_follow_the_pull);
  RUN_TEST(test_overshoots_then_settles);
  RUN_TEST(test_a_turn_makes_waves_that_die_away);
  RUN_TEST(test_kick_makes_a_bump_and_keeps_the_amount);
  RUN_TEST(test_hard_shaking_stays_bounded);
  RUN_TEST(test_flat_keeps_the_last_direction_and_long_frames_are_safe);
  return UNITY_END();
}
