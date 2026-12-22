#include <unity.h>

#include "fx/autooff.h"

using fx::AutoOff;
using fx::AutoOffState;

void setUp() {}
void tearDown() {}

static AutoOffState run(AutoOff& a, float seconds, float limit, bool active = false, bool keep = false) {
  AutoOffState s = AutoOffState::Awake;
  for (float t = 0; t < seconds; t += 0.05f) s = a.update(0.05f, limit, active, keep, 0.0f, 0.0f, 1.0f);
  return s;
}

static void test_still_watch_warns_then_turns_off() {
  AutoOff a;
  TEST_ASSERT_EQUAL(static_cast<int>(AutoOffState::Awake), static_cast<int>(run(a, 590, 600)));
  TEST_ASSERT_EQUAL(static_cast<int>(AutoOffState::Warning), static_cast<int>(run(a, 15, 600)));
  TEST_ASSERT_TRUE(a.warning(600) > 0.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(AutoOffState::TurnOff), static_cast<int>(run(a, 20, 600)));
}

static void test_a_touch_keeps_it_on() {
  AutoOff a;
  run(a, 605, 600);
  TEST_ASSERT_EQUAL(static_cast<int>(AutoOffState::Awake), static_cast<int>(a.update(0.05f, 600, true, false, 0, 0, 1)));
  TEST_ASSERT_EQUAL_FLOAT(0.0f, a.idle());
}

static void test_movement_keeps_it_on() {
  AutoOff a;
  run(a, 605, 600);
  // Picked up: gravity swings to the side.
  TEST_ASSERT_EQUAL(static_cast<int>(AutoOffState::Awake), static_cast<int>(a.update(0.05f, 600, false, false, 0.5f, 0, 0.8f)));
}

static void test_tiny_noise_is_not_movement() {
  AutoOff a;
  AutoOffState s = AutoOffState::Awake;
  for (int i = 0; i < 12200; ++i) s = a.update(0.05f, 600, false, false, (i % 2) * 0.02f, 0, 1.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(AutoOffState::Warning), static_cast<int>(s));
}

static void test_keep_on_and_never() {
  AutoOff a;
  TEST_ASSERT_EQUAL(static_cast<int>(AutoOffState::Awake), static_cast<int>(run(a, 700, 600, false, true)));
  TEST_ASSERT_EQUAL(static_cast<int>(AutoOffState::Awake), static_cast<int>(run(a, 2000, 0)));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_still_watch_warns_then_turns_off);
  RUN_TEST(test_a_touch_keeps_it_on);
  RUN_TEST(test_movement_keeps_it_on);
  RUN_TEST(test_tiny_noise_is_not_movement);
  RUN_TEST(test_keep_on_and_never);
  return UNITY_END();
}
