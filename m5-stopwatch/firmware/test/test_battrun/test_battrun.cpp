#include <unity.h>

#include <cstring>

#include "fx/battrun.h"

void setUp() {}
void tearDown() {}

// Feeds the same reading for `seconds`, a second at a time, from `*now`.
static bool feed(fx::BatteryRun& run, bool charging, int percent, int64_t* now, int seconds) {
  bool changed = false;
  for (int i = 0; i < seconds; ++i) {
    *now += 1;
    changed |= fx::batteryRunUpdate(run, charging, percent, *now, 1.0f);
  }
  return changed;
}

static void test_starts_timing_from_start_when_off_the_charger() {
  fx::BatteryRun run;
  int64_t now = 100;
  fx::batteryRunUpdate(run, false, 90, now, 0.0f);
  TEST_ASSERT_TRUE(run.running);
  TEST_ASSERT_TRUE(run.fromStart);
  feed(run, false, 89, &now, 600);
  TEST_ASSERT_EQUAL_INT64(600, fx::batteryRunElapsed(run, now));
}

static void test_not_running_while_charging() {
  fx::BatteryRun run;
  int64_t now = 0;
  fx::batteryRunUpdate(run, true, 50, now, 0.0f);
  TEST_ASSERT_FALSE(run.running);
  TEST_ASSERT_EQUAL_INT64(0, fx::batteryRunElapsed(run, now + 100));
}

static void test_a_full_run_is_recorded() {
  fx::BatteryRun run;
  int64_t now = 0;
  fx::batteryRunUpdate(run, true, 100, now, 0.0f);
  TEST_ASSERT_TRUE(feed(run, false, 100, &now, 20));  // unplugged
  TEST_ASSERT_TRUE(run.running);
  TEST_ASSERT_FALSE(run.fromStart);
  feed(run, false, 40, &now, 3 * 3600);
  TEST_ASSERT_TRUE(feed(run, true, 38, &now, 20));  // plugged back in
  TEST_ASSERT_FALSE(run.running);
  TEST_ASSERT_INT64_WITHIN(2, 3 * 3600 + 20, run.lastRun);  // unplugged at 1 s, plugged in at 10,821 s
  TEST_ASSERT_EQUAL_INT(62, run.lastUsed);
}

static void test_flicker_is_ignored() {
  fx::BatteryRun run;
  int64_t now = 0;
  fx::batteryRunUpdate(run, false, 80, now, 0.0f);
  for (int i = 0; i < 50; ++i) {
    feed(run, true, 80, &now, 3);
    feed(run, false, 80, &now, 3);
  }
  TEST_ASSERT_TRUE(run.running);
  TEST_ASSERT_TRUE(run.fromStart);
  TEST_ASSERT_EQUAL_INT64(300, fx::batteryRunElapsed(run, now));
}

static void test_a_run_from_start_is_not_a_full_run() {
  fx::BatteryRun run;
  int64_t now = 0;
  fx::batteryRunUpdate(run, false, 70, now, 0.0f);
  feed(run, false, 60, &now, 1000);
  feed(run, true, 60, &now, 20);
  TEST_ASSERT_EQUAL_INT64(0, run.lastRun);
}

static void test_format() {
  char text[16];
  fx::formatRunTime(30, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("under 1m", text);
  fx::formatRunTime(45 * 60 + 10, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("45m", text);
  fx::formatRunTime(3 * 3600 + 5 * 60, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("3h 05m", text);
}

static void test_save_and_load() {
  fx::BatteryRun run;
  int64_t now = 0;
  fx::batteryRunUpdate(run, true, 100, now, 0.0f);
  feed(run, false, 100, &now, 20);
  feed(run, false, 50, &now, 7200);
  feed(run, true, 50, &now, 20);
  feed(run, false, 99, &now, 20);  // off again: a run in progress
  char line[80];
  fx::batteryRunSave(run, 1800000000LL, line, sizeof(line));

  fx::BatteryRun back;
  int64_t startUtc = -5;
  int startPercent = -5;
  TEST_ASSERT_TRUE(fx::batteryRunLoad(back, line, &startUtc, &startPercent));
  TEST_ASSERT_EQUAL_INT64(run.lastRun, back.lastRun);
  TEST_ASSERT_EQUAL_INT(50, back.lastUsed);
  TEST_ASSERT_EQUAL_INT64(1800000000LL, startUtc);
  TEST_ASSERT_EQUAL_INT(99, startPercent);
}

static void test_save_without_clock_keeps_only_the_last_run() {
  fx::BatteryRun run;
  run.running = true;
  run.lastRun = 900;
  run.lastUsed = 12;
  char line[80];
  fx::batteryRunSave(run, 0, line, sizeof(line));
  fx::BatteryRun back;
  int64_t startUtc = 1;
  int startPercent = 1;
  TEST_ASSERT_TRUE(fx::batteryRunLoad(back, line, &startUtc, &startPercent));
  TEST_ASSERT_EQUAL_INT64(0, startUtc);
  TEST_ASSERT_EQUAL_INT(-1, startPercent);
  TEST_ASSERT_EQUAL_INT64(900, back.lastRun);
}

static void test_bad_lines_are_refused() {
  fx::BatteryRun run;
  int64_t startUtc = 0;
  int startPercent = 0;
  TEST_ASSERT_FALSE(fx::batteryRunLoad(run, "", &startUtc, &startPercent));
  TEST_ASSERT_FALSE(fx::batteryRunLoad(run, "R2 1 2 3 4 5", &startUtc, &startPercent));
  TEST_ASSERT_FALSE(fx::batteryRunLoad(run, "R1 0 0 -1 -5 0", &startUtc, &startPercent));
  TEST_ASSERT_FALSE(fx::batteryRunLoad(run, nullptr, &startUtc, &startPercent));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_starts_timing_from_start_when_off_the_charger);
  RUN_TEST(test_not_running_while_charging);
  RUN_TEST(test_a_full_run_is_recorded);
  RUN_TEST(test_flicker_is_ignored);
  RUN_TEST(test_a_run_from_start_is_not_a_full_run);
  RUN_TEST(test_format);
  RUN_TEST(test_save_and_load);
  RUN_TEST(test_save_without_clock_keeps_only_the_last_run);
  RUN_TEST(test_bad_lines_are_refused);
  return UNITY_END();
}
