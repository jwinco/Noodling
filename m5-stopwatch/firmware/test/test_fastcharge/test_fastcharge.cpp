#include <unity.h>

#include "fx/fastcharge.h"

void setUp() {}
void tearDown() {}

// Feeds the same reading for `seconds`, a second at a time.
static bool feed(fx::FastCharge& f, bool enabled, bool charging, int percent, int seconds) {
  bool changed = false;
  for (int i = 0; i < seconds; ++i) changed |= fx::fastChargeUpdate(f, enabled, charging, percent, 1.0f);
  return changed;
}

static void test_off_when_switched_off() {
  fx::FastCharge f;
  feed(f, false, true, 30, 60);
  TEST_ASSERT_FALSE(f.fast);
}

static void test_fast_once_charging_has_held() {
  fx::FastCharge f;
  feed(f, true, true, 30, 5);
  TEST_ASSERT_FALSE(f.fast);
  TEST_ASSERT_TRUE(feed(f, true, true, 30, 10));
  TEST_ASSERT_TRUE(f.fast);
}

static void test_a_flicker_does_not_count() {
  fx::FastCharge f;
  feed(f, true, true, 30, 20);
  TEST_ASSERT_TRUE(f.fast);
  feed(f, true, false, 30, 3);   // the signal blinks off for 3 s
  feed(f, true, true, 30, 1);
  TEST_ASSERT_TRUE(f.fast);
}

static void test_back_to_normal_when_unplugged() {
  fx::FastCharge f;
  feed(f, true, true, 30, 20);
  TEST_ASSERT_TRUE(feed(f, true, false, 30, 15));
  TEST_ASSERT_FALSE(f.fast);
}

static void test_gentle_from_80_percent() {
  fx::FastCharge f;
  feed(f, true, true, 79, 20);
  TEST_ASSERT_TRUE(f.fast);
  TEST_ASSERT_TRUE(fx::fastChargeUpdate(f, true, true, 80, 1.0f));
  TEST_ASSERT_FALSE(f.fast);
}

static void test_unknown_percent_stays_gentle() {
  fx::FastCharge f;
  feed(f, true, true, -1, 20);
  TEST_ASSERT_FALSE(f.fast);
}

static void test_switching_off_stops_at_once() {
  fx::FastCharge f;
  feed(f, true, true, 30, 20);
  TEST_ASSERT_TRUE(fx::fastChargeUpdate(f, false, true, 30, 0.02f));
  TEST_ASSERT_FALSE(f.fast);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_off_when_switched_off);
  RUN_TEST(test_fast_once_charging_has_held);
  RUN_TEST(test_a_flicker_does_not_count);
  RUN_TEST(test_back_to_normal_when_unplugged);
  RUN_TEST(test_gentle_from_80_percent);
  RUN_TEST(test_unknown_percent_stays_gentle);
  RUN_TEST(test_switching_off_stops_at_once);
  return UNITY_END();
}
