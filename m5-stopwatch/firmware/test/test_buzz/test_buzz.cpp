#include <unity.h>

#include "fx/buzz.h"

using fx::Buzz;
using fx::BuzzPlayer;

void setUp() {}
void tearDown() {}

void test_nothing_until_started() {
  BuzzPlayer p;
  TEST_ASSERT_FALSE(p.on(0.0f));
  TEST_ASSERT_FALSE(p.playing(0.0f));
}

void test_a_tap_is_short() {
  BuzzPlayer p;
  p.start(Buzz::Tap, 10.0f);
  TEST_ASSERT_TRUE(p.on(10.0f));
  TEST_ASSERT_TRUE(p.on(10.05f));
  TEST_ASSERT_FALSE(p.on(10.07f));
  TEST_ASSERT_FALSE(p.playing(10.1f));
}

void test_twice_has_a_gap() {
  BuzzPlayer p;
  p.start(Buzz::Twice, 0.0f);
  TEST_ASSERT_TRUE(p.on(0.05f));
  TEST_ASSERT_FALSE(p.on(0.15f));  // the gap
  TEST_ASSERT_TRUE(p.on(0.25f));
  TEST_ASSERT_TRUE(p.playing(0.25f));
  TEST_ASSERT_FALSE(p.on(0.3f));
  TEST_ASSERT_FALSE(p.playing(0.3f));
}

void test_alarm_is_three_buzzes() {
  BuzzPlayer p;
  p.start(Buzz::Alarm, 0.0f);
  int buzzes = 0;
  bool was = false;
  for (float t = 0.0f; t < 2.0f; t += 0.01f) {
    const bool now = p.on(t);
    if (now && !was) ++buzzes;
    was = now;
  }
  TEST_ASSERT_EQUAL(3, buzzes);
}

void test_a_new_buzz_replaces_the_old() {
  BuzzPlayer p;
  p.start(Buzz::Long, 0.0f);
  p.start(Buzz::Tap, 0.1f);
  TEST_ASSERT_TRUE(p.on(0.12f));
  TEST_ASSERT_FALSE(p.on(0.3f));  // the long one would still be on
}

void test_stop() {
  BuzzPlayer p;
  p.start(Buzz::Long, 0.0f);
  p.stop();
  TEST_ASSERT_FALSE(p.on(0.1f));
  TEST_ASSERT_FALSE(p.playing(0.1f));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_nothing_until_started);
  RUN_TEST(test_a_tap_is_short);
  RUN_TEST(test_twice_has_a_gap);
  RUN_TEST(test_alarm_is_three_buzzes);
  RUN_TEST(test_a_new_buzz_replaces_the_old);
  RUN_TEST(test_stop);
  return UNITY_END();
}
