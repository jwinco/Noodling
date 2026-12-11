#include <unity.h>

#include <cmath>

#include "fx/party.h"

void setUp() {}
void tearDown() {}

// rms that the default calibration reads as `db`.
static float rmsFor(float db) { return std::pow(10.0f, (db - fx::EarGuard::kDefaultCalibration) / 20.0f); }

static void test_ear_guard_reads_the_level() {
  fx::EarGuard ears;
  for (int i = 0; i < 600; ++i) ears.update(1.0f / 60.0f, rmsFor(94.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.5f, 94.0f, ears.level());
}

static void test_fifteen_minutes_at_100_db_is_a_full_dose() {
  fx::EarGuard ears;
  for (int i = 0; i < 600; ++i) ears.update(0.01f, rmsFor(100.0f));  // settle
  ears.setDose(0.0f);
  for (int i = 0; i < 15 * 60; ++i) ears.update(1.0f, rmsFor(100.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.02f, 1.0f, ears.dose());
}

static void test_time_above_100_db_is_counted() {
  fx::EarGuard ears;
  for (int i = 0; i < 600; ++i) ears.update(1.0f, rmsFor(103.0f));
  TEST_ASSERT_TRUE(ears.loudSeconds() > 590.0f);
}

static void test_quiet_adds_no_dose() {
  fx::EarGuard ears;
  for (int i = 0; i < 3600; ++i) ears.update(1.0f, rmsFor(60.0f));
  TEST_ASSERT_EQUAL_FLOAT(0.0f, ears.dose());
  TEST_ASSERT_TRUE(ears.minutesLeft() > 1000.0f);
}

static void test_standing_still_is_not_dancing() {
  fx::DanceMeter dance;
  for (int i = 0; i < 600; ++i) dance.update(1.0f / 60.0f, {0.0f, 1.0f, 0.0f});
  TEST_ASSERT_TRUE(dance.intensity() < 0.01f);
  TEST_ASSERT_TRUE(dance.points() < 0.1f);
  TEST_ASSERT_EQUAL_STRING("chilling", dance.mood());
}

static void test_bouncing_scores() {
  fx::DanceMeter dance;
  for (int i = 0; i < 600; ++i) {
    const float bounce = 0.6f * std::sin(i * 2.0f * 3.14159f * 2.0f / 60.0f);  // 2 bounces a second
    dance.update(1.0f / 60.0f, {0.2f * bounce, 1.0f + bounce, 0.0f});
  }
  TEST_ASSERT_TRUE(dance.intensity() > 0.5f);
  TEST_ASSERT_TRUE(dance.points() > 10.0f);
}

static void test_set_times_are_read_and_sorted() {
  fx::SetTimes sets;
  TEST_ASSERT_EQUAL(3, sets.parse("Sat 1:00 Late One @ Tent|Fri 21:30 Opener @ Main\nnonsense line\nFriday 23:00 Headliner @ Main"));
  TEST_ASSERT_EQUAL_STRING("Opener", sets.set(0).artist);
  TEST_ASSERT_EQUAL_STRING("Main", sets.set(0).stage);
  TEST_ASSERT_EQUAL((5 * 24 + 21) * 60 + 30, sets.set(0).start);
  TEST_ASSERT_EQUAL_STRING("Late One", sets.set(2).artist);
}

static void test_now_and_next() {
  fx::SetTimes sets;
  sets.parse("Fri 21:30 Opener @ Main|Fri 23:00 Headliner @ Main|Fri 22:00 Side @ Tent");
  const fx::Set* found[4];
  const int now = (5 * 24 + 23) * 60 + 15;  // Fri 23:15
  int n = sets.onNow(now, found, 4);
  TEST_ASSERT_EQUAL(2, n);  // the opener is over: the headliner followed on Main
  n = sets.upNext((5 * 24 + 21) * 60, found, 4);  // Fri 21:00
  TEST_ASSERT_EQUAL(3, n);
  TEST_ASSERT_EQUAL_STRING("Opener", found[0]->artist);
  TEST_ASSERT_EQUAL_STRING("Side", found[1]->artist);
}

static void test_week_maths() {
  // 1 Jan 1970 00:00 was a Thursday.
  TEST_ASSERT_EQUAL(4 * 24 * 60, fx::minuteOfWeek(0));
  TEST_ASSERT_EQUAL(4 * 24 * 60 + 90, fx::minuteOfWeek(90 * 60));
  TEST_ASSERT_EQUAL(10, fx::minutesUntil(fx::SetTimes::kMinutesPerWeek - 5, 5));
}

static void test_calendar() {
  const fx::LocalTime t = fx::localTimeOf(1797056100LL - 7 * 3600);  // 2026-12-11 23:15 in Boise
  TEST_ASSERT_EQUAL(2026, t.year);
  TEST_ASSERT_EQUAL(12, t.month);
  TEST_ASSERT_EQUAL(11, t.day);
  TEST_ASSERT_EQUAL(5, t.weekday);  // Friday
  TEST_ASSERT_EQUAL(23, t.hour);
  TEST_ASSERT_EQUAL(15, t.minute);
  const fx::LocalTime leap = fx::localTimeOf(951782400LL);  // 2000-02-29
  TEST_ASSERT_EQUAL(2, leap.month);
  TEST_ASSERT_EQUAL(29, leap.day);
  TEST_ASSERT_EQUAL_STRING("Friday", fx::weekdayName(5));
  TEST_ASSERT_EQUAL_STRING("Dec", fx::monthName(12));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_ear_guard_reads_the_level);
  RUN_TEST(test_fifteen_minutes_at_100_db_is_a_full_dose);
  RUN_TEST(test_time_above_100_db_is_counted);
  RUN_TEST(test_quiet_adds_no_dose);
  RUN_TEST(test_standing_still_is_not_dancing);
  RUN_TEST(test_bouncing_scores);
  RUN_TEST(test_set_times_are_read_and_sorted);
  RUN_TEST(test_now_and_next);
  RUN_TEST(test_week_maths);
  RUN_TEST(test_calendar);
  return UNITY_END();
}
