#include <unity.h>

#include <cstring>

#include "fx/badge.h"

void setUp() {}
void tearDown() {}

static void test_starts_as_cadet() {
  TEST_ASSERT_EQUAL_INT(0, fx::danceRank(0));
  TEST_ASSERT_EQUAL_STRING("Cadet", fx::danceRankName(fx::danceRank(15)));
}

static void test_promoted_every_16_beats() {
  TEST_ASSERT_EQUAL_INT(1, fx::danceRank(16));
  TEST_ASSERT_EQUAL_INT(2, fx::danceRank(47));
  TEST_ASSERT_EQUAL_STRING("General", fx::danceRankName(fx::danceRank(7 * 16)));
}

static void test_holds_the_top_rank_then_starts_over() {
  const uint32_t top = (fx::kDanceRanks - 1) * fx::kBeatsPerRank;
  TEST_ASSERT_EQUAL_STRING("Dance Commander", fx::danceRankName(fx::danceRank(top)));
  TEST_ASSERT_EQUAL_INT(fx::kDanceRanks - 1, fx::danceRank(top + fx::kTopRankBeats - 1));
  TEST_ASSERT_EQUAL_INT(0, fx::danceRank(top + fx::kTopRankBeats));
}

static void test_beats_into_rank() {
  TEST_ASSERT_EQUAL_UINT32(0, fx::beatsIntoRank(16));
  TEST_ASSERT_EQUAL_UINT32(5, fx::beatsIntoRank(21));
  const uint32_t top = (fx::kDanceRanks - 1) * fx::kBeatsPerRank;
  TEST_ASSERT_EQUAL_UINT32(20, fx::beatsIntoRank(top + 20));
}

static void test_names_are_clamped() {
  TEST_ASSERT_EQUAL_STRING("Cadet", fx::danceRankName(-3));
  TEST_ASSERT_EQUAL_STRING("Dance Commander", fx::danceRankName(99));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_starts_as_cadet);
  RUN_TEST(test_promoted_every_16_beats);
  RUN_TEST(test_holds_the_top_rank_then_starts_over);
  RUN_TEST(test_beats_into_rank);
  RUN_TEST(test_names_are_clamped);
  return UNITY_END();
}
