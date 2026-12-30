#include <unity.h>

#include "fx/lowbatt.h"

using fx::LowBattery;
using fx::LowBattState;

void setUp() {}
void tearDown() {}

static LowBattState run(LowBattery& b, float seconds, int pct, bool charging = false, bool on = true) {
  LowBattState s = LowBattState::Fine;
  for (float t = 0; t < seconds; t += 0.05f) s = b.update(0.05f, pct, charging, on);
  return s;
}

static void test_fine_above_the_mark() {
  LowBattery b;
  TEST_ASSERT_TRUE(run(b, 120.0f, fx::kLowBattPct + 1) == LowBattState::Fine);
}

static void test_low_warns_then_turns_off() {
  LowBattery b;
  TEST_ASSERT_TRUE(run(b, fx::kLowBattHold - 1.0f, fx::kLowBattPct) == LowBattState::Fine);
  TEST_ASSERT_TRUE(run(b, 2.0f, fx::kLowBattPct) == LowBattState::Warning);
  TEST_ASSERT_TRUE(b.warning() > 0.0f && b.warning() < 0.5f);
  TEST_ASSERT_TRUE(run(b, fx::kLowBattWarn, fx::kLowBattPct) == LowBattState::TurnOff);
}

static void test_one_good_reading_starts_again() {
  LowBattery b;
  run(b, fx::kLowBattHold - 1.0f, 2);
  b.update(0.05f, 10, false, true);
  TEST_ASSERT_TRUE(run(b, fx::kLowBattHold - 1.0f, 2) == LowBattState::Fine);
}

static void test_plugging_in_stops_it() {
  LowBattery b;
  TEST_ASSERT_TRUE(run(b, fx::kLowBattHold + 2.0f, 1) == LowBattState::Warning);
  TEST_ASSERT_TRUE(b.update(0.05f, 1, true, true) == LowBattState::Fine);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, b.warning());
  TEST_ASSERT_TRUE(run(b, 120.0f, 1, true) == LowBattState::Fine);
}

static void test_switched_off_or_unknown_never_turns_off() {
  LowBattery b;
  TEST_ASSERT_TRUE(run(b, 120.0f, 0, false, false) == LowBattState::Fine);
  TEST_ASSERT_TRUE(run(b, 120.0f, -1) == LowBattState::Fine);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_fine_above_the_mark);
  RUN_TEST(test_low_warns_then_turns_off);
  RUN_TEST(test_one_good_reading_starts_again);
  RUN_TEST(test_plugging_in_stops_it);
  RUN_TEST(test_switched_off_or_unknown_never_turns_off);
  return UNITY_END();
}
