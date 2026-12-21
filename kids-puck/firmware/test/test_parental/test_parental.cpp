#include <unity.h>

#include <cstring>

#include "fx/parental.h"

using fx::ParentalDay;
using fx::ParentalRules;
using fx::RestReason;

void setUp() {}
void tearDown() {}

static ParentalRules rules() {
  ParentalRules r;
  fx::parentalDefaults(r);
  return r;
}

void test_no_rules_never_rests() {
  const ParentalRules r = rules();
  ParentalDay d;
  fx::parentalCount(d, 20 * 3600.0f);
  TEST_ASSERT_EQUAL(RestReason::None, fx::parentalRest(r, d, true, 22 * 60));
  TEST_ASSERT_EQUAL(-1, fx::parentalMinutesLeft(r, d));
  TEST_ASSERT_TRUE(fx::parentalAllows(r, RestReason::None, 92));
}

void test_daily_time_runs_out_and_bonus_adds_more() {
  ParentalRules r = rules();
  r.dailyMinutes = 30;
  ParentalDay d;
  fx::parentalNewDay(d, 100);
  fx::parentalCount(d, 29 * 60.0f + 30.0f);
  TEST_ASSERT_EQUAL(1, fx::parentalMinutesLeft(r, d));
  TEST_ASSERT_EQUAL(RestReason::None, fx::parentalRest(r, d, false, 0));
  fx::parentalCount(d, 31.0f);
  TEST_ASSERT_EQUAL(0, fx::parentalMinutesLeft(r, d));
  TEST_ASSERT_EQUAL(RestReason::TimeUp, fx::parentalRest(r, d, false, 0));
  d.bonusMinutes = 15;
  TEST_ASSERT_EQUAL(15, fx::parentalMinutesLeft(r, d));
  TEST_ASSERT_EQUAL(RestReason::None, fx::parentalRest(r, d, false, 0));
}

void test_a_new_day_starts_again() {
  ParentalRules r = rules();
  r.dailyMinutes = 10;
  ParentalDay d;
  fx::parentalNewDay(d, 5);
  fx::parentalCount(d, 3600.0f - 1.0f);
  d.bonusMinutes = 4;
  fx::parentalNewDay(d, 5);  // the same day: nothing changes
  TEST_ASSERT_EQUAL(RestReason::TimeUp, fx::parentalRest(r, d, false, 0));
  fx::parentalNewDay(d, 6);
  TEST_ASSERT_EQUAL(10, fx::parentalMinutesLeft(r, d));
  TEST_ASSERT_EQUAL(0, d.bonusMinutes);
}

void test_quiet_hours_past_midnight() {
  TEST_ASSERT_TRUE(fx::parentalInQuiet(19 * 60 + 30, 7 * 60, 23 * 60));
  TEST_ASSERT_TRUE(fx::parentalInQuiet(19 * 60 + 30, 7 * 60, 3 * 60));
  TEST_ASSERT_TRUE(fx::parentalInQuiet(19 * 60 + 30, 7 * 60, 19 * 60 + 30));
  TEST_ASSERT_FALSE(fx::parentalInQuiet(19 * 60 + 30, 7 * 60, 7 * 60));
  TEST_ASSERT_FALSE(fx::parentalInQuiet(19 * 60 + 30, 7 * 60, 12 * 60));
  TEST_ASSERT_TRUE(fx::parentalInQuiet(8 * 60, 15 * 60, 10 * 60));  // school
  TEST_ASSERT_FALSE(fx::parentalInQuiet(8 * 60, 15 * 60, 16 * 60));
  TEST_ASSERT_FALSE(fx::parentalInQuiet(-1, -1, 10 * 60));
}

void test_quiet_hours_need_the_time_and_can_be_skipped() {
  ParentalRules r = rules();
  r.quietFrom = 19 * 60 + 30, r.quietTo = 7 * 60;
  ParentalDay d;
  TEST_ASSERT_EQUAL(RestReason::Quiet, fx::parentalRest(r, d, true, 20 * 60));
  TEST_ASSERT_EQUAL(RestReason::None, fx::parentalRest(r, d, false, 20 * 60));
  fx::parentalFree(d, 20 * 60, 30);
  TEST_ASSERT_EQUAL(RestReason::None, fx::parentalRest(r, d, true, 20 * 60 + 29));
  TEST_ASSERT_EQUAL(RestReason::Quiet, fx::parentalRest(r, d, true, 20 * 60 + 30));
  // Free across midnight.
  fx::parentalFree(d, 23 * 60 + 50, 20);
  TEST_ASSERT_EQUAL(RestReason::None, fx::parentalRest(r, d, true, 5));
  TEST_ASSERT_EQUAL(RestReason::Quiet, fx::parentalRest(r, d, true, 11));
}

void test_the_parent_lock_wins() {
  ParentalRules r = rules();
  ParentalDay d;
  d.parentLock = true;
  TEST_ASSERT_EQUAL(RestReason::Parent, fx::parentalRest(r, d, false, 0));
}

void test_resting_only_rest_ok_apps_open_and_blocked_never() {
  ParentalRules r = rules();
  TEST_ASSERT_TRUE(fx::parentalAllows(r, RestReason::Quiet, 51));   // Flashlight
  TEST_ASSERT_TRUE(fx::parentalAllows(r, RestReason::TimeUp, 36));  // Clock
  TEST_ASSERT_FALSE(fx::parentalAllows(r, RestReason::Quiet, 92));  // Dusty
  fx::parentalSetBit(r.blocked, 51, true);
  TEST_ASSERT_FALSE(fx::parentalAllows(r, RestReason::Quiet, 51));
  TEST_ASSERT_FALSE(fx::parentalAllows(r, RestReason::None, 51));
  TEST_ASSERT_FALSE(fx::parentalAllows(r, RestReason::None, 200));
  fx::parentalSetBit(r.blocked, 51, false);
  TEST_ASSERT_TRUE(fx::parentalAllows(r, RestReason::None, 51));
}

void test_pin() {
  ParentalRules r = rules();
  TEST_ASSERT_TRUE(fx::parentalPinOk(r, "anything"));
  std::strcpy(r.pin, "2468");
  TEST_ASSERT_TRUE(fx::parentalPinOk(r, "2468"));
  TEST_ASSERT_FALSE(fx::parentalPinOk(r, "1234"));
  TEST_ASSERT_FALSE(fx::parentalPinOk(r, ""));
  TEST_ASSERT_FALSE(fx::parentalPinOk(r, nullptr));
}

void test_parses_clocks_and_app_lists() {
  int m = 0;
  TEST_ASSERT_TRUE(fx::parentalParseClock("19:30", &m));
  TEST_ASSERT_EQUAL(19 * 60 + 30, m);
  TEST_ASSERT_TRUE(fx::parentalParseClock("7:05", &m));
  TEST_ASSERT_EQUAL(7 * 60 + 5, m);
  TEST_ASSERT_FALSE(fx::parentalParseClock("24:00", &m));
  TEST_ASSERT_FALSE(fx::parentalParseClock("7", &m));
  TEST_ASSERT_FALSE(fx::parentalParseClock("7:30pm", &m));

  uint8_t bits[16] = {};
  TEST_ASSERT_TRUE(fx::parentalParseApps("36, 51,92", bits));
  char text[64];
  fx::parentalFormatApps(bits, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("36,51,92", text);
  TEST_ASSERT_FALSE(fx::parentalParseApps("36,x", bits));
  TEST_ASSERT_FALSE(fx::parentalParseApps("128", bits));
  fx::parentalFormatApps(bits, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("36,51,92", text);  // unchanged by a bad list
  TEST_ASSERT_TRUE(fx::parentalParseApps("", bits));
  fx::parentalFormatApps(bits, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("", text);
}

void test_saves_and_reads_back() {
  ParentalRules r = rules();
  r.dailyMinutes = 45;
  r.quietFrom = 19 * 60, r.quietTo = 7 * 60;
  fx::parentalSetBit(r.blocked, 44, true);
  std::strcpy(r.pin, "9753");
  char text[160];
  fx::parentalEncodeRules(r, text, sizeof(text));
  ParentalRules back;
  TEST_ASSERT_TRUE(fx::parentalDecodeRules(text, back));
  TEST_ASSERT_EQUAL(45, back.dailyMinutes);
  TEST_ASSERT_EQUAL(19 * 60, back.quietFrom);
  TEST_ASSERT_EQUAL(7 * 60, back.quietTo);
  TEST_ASSERT_TRUE(fx::parentalBit(back.blocked, 44));
  TEST_ASSERT_TRUE(fx::parentalBit(back.restOk, 51));
  TEST_ASSERT_FALSE(fx::parentalBit(back.restOk, 92));
  TEST_ASSERT_EQUAL_STRING("9753", back.pin);
  // No PIN yet still reads back.
  r.pin[0] = '\0';
  fx::parentalEncodeRules(r, text, sizeof(text));
  TEST_ASSERT_TRUE(fx::parentalDecodeRules(text, back));
  TEST_ASSERT_EQUAL_STRING("", back.pin);
  TEST_ASSERT_FALSE(fx::parentalDecodeRules("nonsense", back));

  ParentalDay d;
  d.day = 20800, d.usedSeconds = 1234, d.bonusMinutes = 10, d.parentLock = true;
  fx::parentalFree(d, 100, 20);
  fx::parentalEncodeDay(d, text, sizeof(text));
  ParentalDay db;
  TEST_ASSERT_TRUE(fx::parentalDecodeDay(text, db));
  TEST_ASSERT_EQUAL(20800, db.day);
  TEST_ASSERT_EQUAL_FLOAT(1234.0f, db.usedSeconds);
  TEST_ASSERT_EQUAL(10, db.bonusMinutes);
  TEST_ASSERT_TRUE(db.parentLock);
  TEST_ASSERT_EQUAL(100, db.freeFrom);
  TEST_ASSERT_EQUAL(120, db.freeUntil);
}

// Update 13: the pet's bedtime, its own or the quiet hours'.
void test_bedtime() {
  ParentalRules r = rules();
  TEST_ASSERT_FALSE(fx::parentalBedtime(r, true, 22 * 60));  // none set
  r.quietFrom = 20 * 60, r.quietTo = 7 * 60;
  TEST_ASSERT_TRUE(fx::parentalBedtime(r, true, 22 * 60));
  TEST_ASSERT_FALSE(fx::parentalBedtime(r, true, 12 * 60));
  TEST_ASSERT_FALSE(fx::parentalBedtime(r, false, 22 * 60));  // time unknown
  r.bedFrom = 19 * 60 + 30, r.bedTo = 6 * 60 + 30;
  TEST_ASSERT_TRUE(fx::parentalBedtime(r, true, 19 * 60 + 45));
  TEST_ASSERT_FALSE(fx::parentalBedtime(r, true, 6 * 60 + 45));
  TEST_ASSERT_TRUE(fx::parentalBedtime(r, true, 2 * 60));
  char text[160];
  fx::parentalEncodeRules(r, text, sizeof(text));
  ParentalRules back;
  TEST_ASSERT_TRUE(fx::parentalDecodeRules(text, back));
  TEST_ASSERT_EQUAL(19 * 60 + 30, back.bedFrom);
  TEST_ASSERT_EQUAL(6 * 60 + 30, back.bedTo);
  TEST_ASSERT_EQUAL(20 * 60, back.quietFrom);
}

// A watch saved before update 13 keeps its rules, with no pet bedtime.
void test_old_save_line_reads() {
  ParentalRules back;
  TEST_ASSERT_TRUE(fx::parentalDecodeRules("p1,45,1140,420,00000000000000000000000000000000,00000000000000000000000000000000,9753", back));
  TEST_ASSERT_EQUAL(45, back.dailyMinutes);
  TEST_ASSERT_EQUAL(1140, back.quietFrom);
  TEST_ASSERT_EQUAL(-1, back.bedFrom);
  TEST_ASSERT_EQUAL_STRING("9753", back.pin);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_no_rules_never_rests);
  RUN_TEST(test_daily_time_runs_out_and_bonus_adds_more);
  RUN_TEST(test_a_new_day_starts_again);
  RUN_TEST(test_quiet_hours_past_midnight);
  RUN_TEST(test_quiet_hours_need_the_time_and_can_be_skipped);
  RUN_TEST(test_the_parent_lock_wins);
  RUN_TEST(test_resting_only_rest_ok_apps_open_and_blocked_never);
  RUN_TEST(test_pin);
  RUN_TEST(test_parses_clocks_and_app_lists);
  RUN_TEST(test_saves_and_reads_back);
  RUN_TEST(test_bedtime);
  RUN_TEST(test_old_save_line_reads);
  return UNITY_END();
}
