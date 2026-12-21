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

static void test_dj_cues_are_neither_basic_nor_rampage() {
  fx::Cue cue = fx::Cue::None;
  TEST_ASSERT_TRUE(fx::parseCue("show", &cue));
  TEST_ASSERT_TRUE(fx::isDjCue(static_cast<int>(cue)));
  TEST_ASSERT_TRUE(fx::parseCue("dj", &cue));
  TEST_ASSERT_TRUE(fx::isDjCue(static_cast<int>(cue)));
  TEST_ASSERT_FALSE(fx::isRampageCue(static_cast<int>(cue)));
  TEST_ASSERT_TRUE(fx::isRampageCue(static_cast<int>(fx::Cue::Naughty)));
  TEST_ASSERT_FALSE(fx::isDjCue(static_cast<int>(fx::Cue::Naughty)));
  // They draw nothing over the screen.
  TEST_ASSERT_EQUAL_FLOAT(0.0f, fx::cueLook(fx::Cue::Show, 0.05f, 0, 3).flash);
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

static void test_fireflies_fall_into_step() {
  fx::FireflyClock a, b, c;
  a.setPhase(0.0f);
  b.setPhase(0.35f);
  c.setPhase(0.7f);
  float ph[3] = {a.phase(), b.phase(), c.phase()};
  TEST_ASSERT_TRUE(fx::phaseTogether(ph, 3) < 0.2f);
  for (int i = 0; i < 60 * 40; ++i) {  // 40 seconds
    const float pa[2] = {b.phase(), c.phase()}, pb[2] = {a.phase(), c.phase()}, pc[2] = {a.phase(), b.phase()};
    a.update(1.0f / 60, pa, 2);
    b.update(1.0f / 60, pb, 2);
    c.update(1.0f / 60, pc, 2);
  }
  const float after[3] = {a.phase(), b.phase(), c.phase()};
  TEST_ASSERT_TRUE(fx::phaseTogether(after, 3) > 0.95f);
}

static void test_a_lone_firefly_keeps_time() {
  fx::FireflyClock a;
  int blinks = 0;
  for (int i = 0; i < 610; ++i) blinks += a.update(0.01f, nullptr, 0) ? 1 : 0;  // just over 6 seconds
  TEST_ASSERT_EQUAL(5, blinks);
}

static void test_hues_blend_round_the_wheel() {
  float agree = 0.0f;
  const float two[2] = {0.95f, 0.05f};  // either side of red
  const float h = fx::meanHue(two, 2, &agree);
  TEST_ASSERT_TRUE(h < 0.01f || h > 0.99f);
  TEST_ASSERT_TRUE(agree > 0.9f);
  const float apart[2] = {0.0f, 0.5f};
  fx::meanHue(apart, 2, &agree);
  TEST_ASSERT_TRUE(agree < 0.05f);
}

static void test_the_newest_potato_wins() {
  fx::Potato a{3, 2, 100, 150};
  fx::Potato thrown{3, 3, 200, 140};
  fx::Potato newGame{4, 0, 300, 300};
  fx::Potato later{3, 2, 100, 120};
  TEST_ASSERT_TRUE(a.olderThan(thrown));
  TEST_ASSERT_FALSE(thrown.olderThan(a));
  TEST_ASSERT_TRUE(thrown.olderThan(newGame));
  TEST_ASSERT_TRUE(a.olderThan(later));
  TEST_ASSERT_TRUE(a.playing());
  fx::Potato burned{3, 5, 100, 0};
  TEST_ASSERT_FALSE(burned.playing());
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_words_go_both_ways);
  RUN_TEST(test_dj_cues_are_neither_basic_nor_rampage);
  RUN_TEST(test_a_pulse_flashes_on_time_on_every_watch);
  RUN_TEST(test_a_wave_goes_round_in_rank_order);
  RUN_TEST(test_the_countdown_counts_then_drops);
  RUN_TEST(test_colour_glows_then_fades);
  RUN_TEST(test_fireflies_fall_into_step);
  RUN_TEST(test_a_lone_firefly_keeps_time);
  RUN_TEST(test_hues_blend_round_the_wheel);
  RUN_TEST(test_the_newest_potato_wins);
  return UNITY_END();
}
