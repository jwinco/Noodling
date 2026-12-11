#include <unity.h>

#include "fx/newyear.h"
#include "fx/rampage.h"

void setUp() {}
void tearDown() {}

static int64_t at(int year, int month, int day, int hour, int minute, int second) {
  return fx::daysFromCivil(year, month, day) * 86400 + hour * 3600 + minute * 60 + second;
}

static void test_counts_down_to_midnight() {
  fx::NewYearStatus s = fx::newYearStatus(at(2026, 12, 31, 23, 59, 50));
  TEST_ASSERT_TRUE(s.phase == fx::NewYearStatus::Phase::Counting);
  TEST_ASSERT_EQUAL_INT64(10, s.secondsLeft);
  TEST_ASSERT_EQUAL(2027, s.year);
  s = fx::newYearStatus(at(2026, 12, 31, 21, 0, 0));
  TEST_ASSERT_EQUAL_INT64(3 * 3600, s.secondsLeft);
  s = fx::newYearStatus(at(2026, 12, 8, 12, 0, 0));
  TEST_ASSERT_EQUAL_INT64(23 * 86400 + 12 * 3600, s.secondsLeft);
}

static void test_celebrates_for_the_first_hour() {
  fx::NewYearStatus s = fx::newYearStatus(at(2027, 1, 1, 0, 0, 0));
  TEST_ASSERT_TRUE(s.phase == fx::NewYearStatus::Phase::Celebrating);
  TEST_ASSERT_EQUAL(2027, s.year);
  TEST_ASSERT_EQUAL_INT64(0, s.sinceMidnight);
  s = fx::newYearStatus(at(2027, 1, 1, 0, 59, 59));
  TEST_ASSERT_TRUE(s.phase == fx::NewYearStatus::Phase::Celebrating);
  s = fx::newYearStatus(at(2027, 1, 1, 1, 0, 0));
  TEST_ASSERT_TRUE(s.phase == fx::NewYearStatus::Phase::Counting);
  TEST_ASSERT_EQUAL(2028, s.year);
}

static void test_strikes_once_at_midnight() {
  TEST_ASSERT_TRUE(fx::newYearStruck(at(2026, 12, 31, 23, 59, 59), at(2027, 1, 1, 0, 0, 0)));
  TEST_ASSERT_FALSE(fx::newYearStruck(at(2027, 1, 1, 0, 0, 0), at(2027, 1, 1, 0, 0, 1)));
  TEST_ASSERT_FALSE(fx::newYearStruck(at(2026, 12, 31, 23, 59, 58), at(2026, 12, 31, 23, 59, 59)));
  TEST_ASSERT_FALSE(fx::newYearStruck(at(2026, 6, 1, 0, 0, 0), at(2026, 6, 1, 0, 0, 1)));
}

static void test_formats_the_time_left() {
  char text[24];
  fx::formatNewYear(23 * 86400 + 4 * 3600 + 5 * 60 + 6, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("23d 04:05:06", text);
  fx::formatNewYear(4 * 3600 + 5 * 60 + 6, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("4:05:06", text);
  fx::formatNewYear(5 * 60 + 6, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("5:06", text);
  fx::formatNewYear(6, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("6", text);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_counts_down_to_midnight);
  RUN_TEST(test_celebrates_for_the_first_hour);
  RUN_TEST(test_strikes_once_at_midnight);
  RUN_TEST(test_formats_the_time_left);
  return UNITY_END();
}
