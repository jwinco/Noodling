#include <unity.h>

#include <cstring>

#include "fx/crew.h"
#include "fx/rampage.h"
#include "fx/swarm.h"

void setUp() {}
void tearDown() {}

static int64_t at(int day, int hour, int minute) { return fx::daysFromCivil(2026, 12, day) * 86400 + hour * 3600 + minute * 60; }

static void test_days_from_civil() {
  TEST_ASSERT_EQUAL_INT64(0, fx::daysFromCivil(1970, 1, 1));
  TEST_ASSERT_EQUAL_INT64(11017, fx::daysFromCivil(2000, 3, 1));
  TEST_ASSERT_EQUAL_INT64(20806, fx::daysFromCivil(2026, 12, 19));
}

static void test_the_route_through_the_night() {
  fx::RouteStatus s = fx::routeStatus(at(8, 12, 0));
  TEST_ASSERT_TRUE(s.phase == fx::RouteStatus::Phase::Before);
  TEST_ASSERT_EQUAL_INT64(at(19, 19, 30) - at(8, 12, 0), s.seconds);
  s = fx::routeStatus(at(19, 20, 0));
  TEST_ASSERT_TRUE(s.phase == fx::RouteStatus::Phase::AtStop);
  TEST_ASSERT_EQUAL(0, s.stop);
  TEST_ASSERT_EQUAL_INT64(60 * 60, s.seconds);
  s = fx::routeStatus(at(19, 22, 0));
  TEST_ASSERT_EQUAL(1, s.stop);
  s = fx::routeStatus(at(20, 1, 0));  // after midnight: still the rave
  TEST_ASSERT_TRUE(s.phase == fx::RouteStatus::Phase::AtStop);
  TEST_ASSERT_EQUAL(2, s.stop);
  TEST_ASSERT_EQUAL_STRING("Hot Santa Rave", fx::routeStop(2).note);
  s = fx::routeStatus(at(20, 3, 0));
  TEST_ASSERT_TRUE(s.phase == fx::RouteStatus::Phase::After);
}

static void test_the_sleigh_warns_ten_minutes_before_each_move() {
  int stop = -1;
  TEST_ASSERT_FALSE(fx::sleighWarning(at(19, 20, 0), at(19, 20, 49), 10, &stop));
  TEST_ASSERT_TRUE(fx::sleighWarning(at(19, 20, 49), at(19, 20, 50), 10, &stop));
  TEST_ASSERT_EQUAL(0, stop);
  TEST_ASSERT_TRUE(fx::sleighWarning(at(19, 22, 19), at(19, 22, 20), 10, &stop));
  TEST_ASSERT_EQUAL(1, stop);
  // The rave is the last stop: no warning to leave it.
  TEST_ASSERT_FALSE(fx::sleighWarning(at(20, 2, 19), at(20, 2, 21), 10, &stop));
}

static void test_countdowns_read_short() {
  char s[16];
  fx::formatCountdown(2 * 86400 + 4 * 3600 + 5, s, sizeof(s));
  TEST_ASSERT_EQUAL_STRING("2d 4h", s);
  fx::formatCountdown(3 * 3600 + 12 * 60, s, sizeof(s));
  TEST_ASSERT_EQUAL_STRING("3h 12m", s);
  fx::formatCountdown(45, s, sizeof(s));
  TEST_ASSERT_EQUAL_STRING("45s", s);
}

static void test_the_roster_remembers_who_wandered_off() {
  fx::Roster roster;
  roster.heard("Molly");
  roster.heard("Justin");
  TEST_ASSERT_EQUAL(2, roster.count());
  TEST_ASSERT_EQUAL(2, roster.hereCount());
  fx::Crew crew;  // nobody in range
  roster.update(5.0f, crew);
  TEST_ASSERT_EQUAL(2, roster.count());
  TEST_ASSERT_EQUAL(0, roster.hereCount());
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 5.0f, roster.since(0));
  roster.heard("Justin");
  TEST_ASSERT_TRUE(roster.here(1));
  TEST_ASSERT_FALSE(roster.here(0));
}

static void test_the_spicy_deck_adds_to_the_mild_one() {
  TEST_ASSERT_TRUE(fx::dareCount(true) > fx::dareCount(false));
  for (int i = 0; i < fx::dareCount(false); ++i) TEST_ASSERT_EQUAL_STRING(fx::dare(i, false), fx::dare(i, true));
  TEST_ASSERT_NOT_NULL(fx::dare(-1, false));
  for (int i = 0; i < fx::dareCount(true); ++i) TEST_ASSERT_TRUE(std::strlen(fx::dare(i, true)) < 48);
}

static void test_spelling_goes_letter_by_letter() {
  TEST_ASSERT_EQUAL_STRING("HOHOHO", fx::spellWord(0));
  TEST_ASSERT_EQUAL('R', fx::spellLetter(1, 0));
  TEST_ASSERT_EQUAL('E', fx::spellLetter(1, 6));
  TEST_ASSERT_EQUAL('R', fx::spellLetter(1, 7));  // a big crew starts again
}

static void test_rudolph_stops_on_the_same_watch_for_everyone() {
  bool landed = false;
  for (int arg = 0; arg < 20; ++arg) {
    const int end = fx::rudolphAt(fx::kRudolphSpin, 5, arg, &landed);
    TEST_ASSERT_TRUE(landed);
    TEST_ASSERT_TRUE(end >= 0 && end < 5);
    // Just before it stops, the nose is on its last step: the same watch.
    TEST_ASSERT_EQUAL(end, fx::rudolphAt(fx::kRudolphSpin - 0.001f, 5, arg, &landed));
    TEST_ASSERT_FALSE(landed);
  }
  TEST_ASSERT_EQUAL(0, fx::rudolphAt(0.0f, 5, 3, &landed));
}

static void test_verdicts_are_mixed_and_agreed() {
  int naughty = 0;
  for (int rank = 0; rank < 40; ++rank) naughty += fx::naughtyVerdict(9, rank) ? 1 : 0;
  TEST_ASSERT_TRUE(naughty > 5 && naughty < 35);
  TEST_ASSERT_EQUAL(fx::naughtyVerdict(9, 3), fx::naughtyVerdict(9, 3));
}

static void test_the_rampage_cues_have_words_and_lengths() {
  fx::Cue cue = fx::Cue::None;
  TEST_ASSERT_TRUE(fx::parseCue("hohoho", &cue));
  TEST_ASSERT_TRUE(cue == fx::Cue::HoHoHo);
  TEST_ASSERT_TRUE(fx::parseCue("naughty", &cue));
  TEST_ASSERT_TRUE(cue == fx::Cue::Naughty);
  for (int i = fx::kBasicCueCount + 1; i <= fx::kRampageCueLast; ++i) {
    TEST_ASSERT_TRUE(fx::cueLength(static_cast<fx::Cue>(i), 4) > 2.0f);
  }
  // The snowstorm strobes, then stops.
  TEST_ASSERT_EQUAL_FLOAT(1.0f, fx::cueLook(fx::Cue::Snowstorm, 0.01f, 0, 3).flash);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, fx::cueLook(fx::Cue::Snowstorm, 0.10f, 0, 3).flash);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, fx::cueLook(fx::Cue::Snowstorm, 6.0f, 0, 3).flash);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_days_from_civil);
  RUN_TEST(test_the_route_through_the_night);
  RUN_TEST(test_the_sleigh_warns_ten_minutes_before_each_move);
  RUN_TEST(test_countdowns_read_short);
  RUN_TEST(test_the_roster_remembers_who_wandered_off);
  RUN_TEST(test_the_spicy_deck_adds_to_the_mild_one);
  RUN_TEST(test_spelling_goes_letter_by_letter);
  RUN_TEST(test_rudolph_stops_on_the_same_watch_for_everyone);
  RUN_TEST(test_verdicts_are_mixed_and_agreed);
  RUN_TEST(test_the_rampage_cues_have_words_and_lengths);
  return UNITY_END();
}
