#include <unity.h>

#include "fx/fastcharge.h"

using fx::FastCharge;
using fx::fastChargeUpdate;

void setUp() {}
void tearDown() {}

// Plugged in below 80% with the switch on: fast, but only after the charging
// signal has held for 10 seconds.
void test_waits_for_steady_charging() {
  FastCharge f;
  TEST_ASSERT_FALSE(fastChargeUpdate(f, true, true, 50, 5.0f));
  TEST_ASSERT_FALSE(f.fast);
  TEST_ASSERT_TRUE(fastChargeUpdate(f, true, true, 50, 5.0f));
  TEST_ASSERT_TRUE(f.fast);
}

void test_switch_off_or_full_goes_back() {
  FastCharge f;
  fastChargeUpdate(f, true, true, 50, 11.0f);
  fastChargeUpdate(f, true, true, 50, 0.1f);
  TEST_ASSERT_TRUE(f.fast);
  TEST_ASSERT_TRUE(fastChargeUpdate(f, true, true, 80, 0.1f));
  TEST_ASSERT_FALSE(f.fast);
  fastChargeUpdate(f, true, true, 50, 0.1f);
  TEST_ASSERT_TRUE(f.fast);
  TEST_ASSERT_TRUE(fastChargeUpdate(f, false, true, 50, 0.1f));
  TEST_ASSERT_FALSE(f.fast);
}

void test_never_when_off_or_unknown() {
  FastCharge f;
  for (int i = 0; i < 100; ++i) fastChargeUpdate(f, false, true, 30, 1.0f);
  TEST_ASSERT_FALSE(f.fast);
  for (int i = 0; i < 100; ++i) fastChargeUpdate(f, true, true, -1, 1.0f);
  TEST_ASSERT_FALSE(f.fast);
}

// A flickering charging signal doesn't switch it back and forth.
void test_flicker_ignored() {
  FastCharge f;
  fastChargeUpdate(f, true, true, 50, 11.0f);
  fastChargeUpdate(f, true, true, 50, 0.1f);
  TEST_ASSERT_TRUE(f.fast);
  for (int i = 0; i < 20; ++i) {
    fastChargeUpdate(f, true, false, 50, 2.0f);
    fastChargeUpdate(f, true, true, 50, 2.0f);
    TEST_ASSERT_TRUE(f.fast);
  }
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_waits_for_steady_charging);
  RUN_TEST(test_switch_off_or_full_goes_back);
  RUN_TEST(test_never_when_off_or_unknown);
  RUN_TEST(test_flicker_ignored);
  return UNITY_END();
}
