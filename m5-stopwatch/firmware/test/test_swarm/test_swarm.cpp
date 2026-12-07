#include <unity.h>

#include "fx/swarm.h"

void setUp() {}
void tearDown() {}

static void test_words_go_both_ways() {
  for (int i = 1; i <= fx::kCueCount; ++i) {
    fx::Cue cue = fx::Cue::None;
    TEST_ASSERT_TRUE(fx::parseCue(fx::cueWord(static_cast<fx::Cue>(i)), &cue));
    TEST_ASSERT_EQUAL(i, static_cast<int>(cue));
  }
  fx::Cue cue = fx::Cue::None;
  TEST_ASSERT_TRUE(fx::parseCue("color", &cue));
  TEST_ASSERT_TRUE(cue == fx::Cue::Colour);
  TEST_ASSERT_FALSE(fx::parseCue("disco", &cue));
}

static void test_a_pulse_flashes_on_time_on_every_watch() {
  for (int rank = 0; rank < 5; ++rank) {
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, fx::cueLook(fx::Cue::Pulse, 0.0f, rank, 5).flash);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, fx::cueLook(fx::Cue::Pulse, 1.5f, rank, 5).flash);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, fx::cueLook(fx::Cue::Pulse, 0.45f, rank, 5).flash);
  }
  TEST_ASSERT_EQUAL_FLOAT(0.0f, fx::cueLook(fx::Cue::Pulse, 5.0f, 0, 1).flash);
}

static void test_a_wave_goes_round_in_rank_order() {
  // Watch 2 of 4 flashes a half second in, then once a round (a second).
  TEST_ASSERT_EQUAL_FLOAT(0.0f, fx::cueLook(fx::Cue::Wave, 0.0f, 2, 4).flash);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, fx::cueLook(fx::Cue::Wave, 0.5f, 2, 4).flash);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, fx::cueLook(fx::Cue::Wave, 1.5f, 2, 4).flash);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, fx::cueLook(fx::Cue::Wave, 0.0f, 0, 4).flash);
  TEST_ASSERT_TRUE(fx::cueLength(fx::Cue::Wave, 4) >= 3.0f);
}

static void test_the_countdown_counts_then_drops() {
  TEST_ASSERT_EQUAL(3, fx::cueLook(fx::Cue::Countdown, 0.2f, 0, 3).count);
  TEST_ASSERT_EQUAL(2, fx::cueLook(fx::Cue::Countdown, 1.2f, 0, 3).count);
  TEST_ASSERT_EQUAL(1, fx::cueLook(fx::Cue::Countdown, 2.9f, 0, 3).count);
  const fx::CueLook drop = fx::cueLook(fx::Cue::Countdown, 3.0f, 0, 3);
  TEST_ASSERT_EQUAL(0, drop.count);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, drop.flash);
}

static void test_colour_glows_then_fades() {
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, fx::cueLook(fx::Cue::Colour, 1.5f, 0, 1).flash);
  TEST_ASSERT_TRUE(fx::cueLook(fx::Cue::Colour, 3.3f, 0, 1).flash < 0.5f);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, fx::cueLook(fx::Cue::Colour, 4.0f, 0, 1).flash);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_words_go_both_ways);
  RUN_TEST(test_a_pulse_flashes_on_time_on_every_watch);
  RUN_TEST(test_a_wave_goes_round_in_rank_order);
  RUN_TEST(test_the_countdown_counts_then_drops);
  RUN_TEST(test_colour_glows_then_fades);
  return UNITY_END();
}
