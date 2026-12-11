#include <unity.h>

#include "fx/sky.h"

void setUp() {}
void tearDown() {}

static void test_boise_midsummer_sun() {
  int rise = 0, set = 0;
  TEST_ASSERT_TRUE(fx::sunTimes(2026, 6, 21, fx::kHomeLat, fx::kHomeLon, -360, &rise, &set));
  TEST_ASSERT_INT_WITHIN(5, 6 * 60 + 2, rise);   // about 6:02 AM
  TEST_ASSERT_INT_WITHIN(5, 21 * 60 + 31, set);  // about 9:31 PM
}

static void test_no_sunset_at_the_pole_in_summer() {
  int rise = 0, set = 0;
  TEST_ASSERT_FALSE(fx::sunTimes(2026, 6, 21, 89.0, 0.0, 0, &rise, &set));
}

static void test_the_moon() {
  TEST_ASSERT_FLOAT_WITHIN(0.02f, 0.5f, fx::moonPhase(1706205240));  // full, 25 Jan 2024
  TEST_ASSERT_EQUAL_STRING("Full moon", fx::moonName(0.5f));
  TEST_ASSERT_EQUAL_STRING("New moon", fx::moonName(0.99f));
}

static void test_burn_night() {
  TEST_ASSERT_TRUE(fx::isBurnNight(2025, 8, 30));
  TEST_ASSERT_TRUE(fx::isBurnNight(2024, 8, 31));
  TEST_ASSERT_TRUE(fx::isBurnNight(2026, 9, 5));
  TEST_ASSERT_FALSE(fx::isBurnNight(2026, 9, 6));
  TEST_ASSERT_EQUAL(5, fx::weekdayOf(2026, 12, 11));  // a Friday
}

static void test_birthdays() {
  char name[24];
  TEST_ASSERT_TRUE(fx::birthdayToday("Molly 03-14|Big John 07-02", 7, 2, name, sizeof(name)));
  TEST_ASSERT_EQUAL_STRING("Big John", name);
  TEST_ASSERT_FALSE(fx::birthdayToday("Molly 03-14", 3, 15, name, sizeof(name)));
  TEST_ASSERT_FALSE(fx::birthdayToday("", 3, 15, name, sizeof(name)));
}

static void test_the_secret_code() {
  TEST_ASSERT_TRUE(fx::secretCode("ABBAABA"));
  TEST_ASSERT_FALSE(fx::secretCode("BBAAB"));
  TEST_ASSERT_FALSE(fx::secretCode("BBAABB"));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_boise_midsummer_sun);
  RUN_TEST(test_no_sunset_at_the_pole_in_summer);
  RUN_TEST(test_the_moon);
  RUN_TEST(test_burn_night);
  RUN_TEST(test_birthdays);
  RUN_TEST(test_the_secret_code);
  return UNITY_END();
}
