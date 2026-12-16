#include <unity.h>

#include <cstdlib>
#include <cstring>

#include "fx/chirp.h"
#include "fx/meditation.h"

void setUp() {}
void tearDown() {}

static void test_a_short_sitting_does_not_count() {
  fx::MeditationLog log;
  TEST_ASSERT_FALSE(fx::meditationRecord(log, 100, fx::kMinSittingSeconds - 1));
  TEST_ASSERT_EQUAL(0, log.sittings);
  TEST_ASSERT_EQUAL(0, fx::meditationStreak(log, 100));
}

static void test_days_in_a_row_make_a_streak() {
  fx::MeditationLog log;
  TEST_ASSERT_TRUE(fx::meditationRecord(log, 100, 600));
  TEST_ASSERT_EQUAL(1, fx::meditationStreak(log, 100));
  fx::meditationRecord(log, 101, 300);
  fx::meditationRecord(log, 101, 300);  // twice in a day is still one day
  fx::meditationRecord(log, 102, 60);
  TEST_ASSERT_EQUAL(3, fx::meditationStreak(log, 102));
  TEST_ASSERT_EQUAL(3, fx::meditationStreak(log, 103));  // not broken until a day is missed
  TEST_ASSERT_EQUAL(0, fx::meditationStreak(log, 104));
  TEST_ASSERT_EQUAL(21, fx::meditationMinutes(log));
  TEST_ASSERT_EQUAL(4, log.sittings);
}

static void test_a_missed_day_starts_again_and_best_is_kept() {
  fx::MeditationLog log;
  for (int d = 0; d < 5; ++d) fx::meditationRecord(log, 200 + d, 120);
  fx::meditationRecord(log, 207, 120);
  TEST_ASSERT_EQUAL(1, log.streak);
  TEST_ASSERT_EQUAL(5, log.best);
}

static void test_without_the_date_totals_still_grow() {
  fx::MeditationLog log;
  fx::meditationRecord(log, 50, 60);
  fx::meditationRecord(log, -1, 600);
  TEST_ASSERT_EQUAL(11, fx::meditationMinutes(log));
  TEST_ASSERT_EQUAL(1, log.streak);
  TEST_ASSERT_EQUAL(1, fx::meditationStreak(log, -1));
}

static void test_the_save_line_round_trips() {
  fx::MeditationLog log;
  for (int d = 0; d < 3; ++d) fx::meditationRecord(log, 20800 + d, 900);
  char line[64];
  fx::formatMeditationLog(log, line, sizeof(line));
  fx::MeditationLog back;
  TEST_ASSERT_TRUE(fx::parseMeditationLog(line, back));
  TEST_ASSERT_EQUAL(log.lastDay, back.lastDay);
  TEST_ASSERT_EQUAL(3, back.streak);
  TEST_ASSERT_EQUAL(3, back.best);
  TEST_ASSERT_EQUAL(45, fx::meditationMinutes(back));
  TEST_ASSERT_EQUAL(3, back.sittings);
  TEST_ASSERT_FALSE(fx::parseMeditationLog("rubbish", back));
  TEST_ASSERT_EQUAL(0, back.sittings);
}

static void test_lengths_go_from_one_to_sixty_and_wrap() {
  TEST_ASSERT_EQUAL(2, fx::meditationNextLength(1, 1));
  TEST_ASSERT_EQUAL(15, fx::meditationNextLength(10, 1));
  TEST_ASSERT_EQUAL(60, fx::meditationNextLength(55, 1));
  TEST_ASSERT_EQUAL(1, fx::meditationNextLength(60, 1));
  TEST_ASSERT_EQUAL(60, fx::meditationNextLength(1, -1));
  TEST_ASSERT_EQUAL(10, fx::meditationNextLength(15, -1));
  TEST_ASSERT_EQUAL(15, fx::meditationNextLength(17, 0));  // between lengths: the one below
}

static void test_every_prompt_fits_on_the_screen() {
  TEST_ASSERT_TRUE(fx::meditationPromptCount() >= 8);
  for (int i = 0; i < fx::meditationPromptCount(); ++i) {
    const char* p = fx::meditationPrompt(i);
    TEST_ASSERT_TRUE(std::strlen(p) > 0 && std::strlen(p) <= 32);
  }
  TEST_ASSERT_EQUAL_STRING(fx::meditationPrompt(0), fx::meditationPrompt(fx::meditationPromptCount()));
  TEST_ASSERT_EQUAL_STRING(fx::meditationPrompt(fx::meditationPromptCount() - 1), fx::meditationPrompt(-1));
}

static void test_the_bell_rings_and_fades_without_a_click() {
  static int8_t buf[fx::kChirpMaxSamples * 2];
  const size_t n = fx::renderBowl(buf, sizeof(buf), 2.4f, 1.0f);
  TEST_ASSERT_EQUAL(static_cast<size_t>(2.4f * fx::kChirpRate), n);
  int early = 0, late = 0;
  for (size_t i = 0; i < 4000; ++i) early = std::abs(buf[i]) > early ? std::abs(buf[i]) : early;
  for (size_t i = n - 4000; i < n - 1600; ++i) late = std::abs(buf[i]) > late ? std::abs(buf[i]) : late;
  TEST_ASSERT_TRUE(early > 60);       // clearly heard
  TEST_ASSERT_TRUE(late < early / 2);  // and dying away
  TEST_ASSERT_TRUE(std::abs(buf[n - 1]) <= 2);
  TEST_ASSERT_TRUE(std::abs(buf[0]) <= 2);
  // Too little room: it stops at the end of the buffer.
  TEST_ASSERT_EQUAL(100u, fx::renderBowl(buf, 100, 2.0f, 0.0f));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_a_short_sitting_does_not_count);
  RUN_TEST(test_days_in_a_row_make_a_streak);
  RUN_TEST(test_a_missed_day_starts_again_and_best_is_kept);
  RUN_TEST(test_without_the_date_totals_still_grow);
  RUN_TEST(test_the_save_line_round_trips);
  RUN_TEST(test_lengths_go_from_one_to_sixty_and_wrap);
  RUN_TEST(test_every_prompt_fits_on_the_screen);
  RUN_TEST(test_the_bell_rings_and_fades_without_a_click);
  return UNITY_END();
}
