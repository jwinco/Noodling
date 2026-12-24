#include <unity.h>

#include "fx/button.h"
#include "fx/presslatch.h"

void setUp() {}
void tearDown() {}

// A press seen down for several frames reports down, then up.
void test_held_press() {
  fx::PressLatch l;
  TEST_ASSERT_TRUE(l.look(true, 1));
  TEST_ASSERT_TRUE(l.look(true, 0));
  TEST_ASSERT_FALSE(l.look(false, 0));
  TEST_ASSERT_FALSE(l.look(false, 0));
}

// A press that came and went between two looks still shows once.
void test_missed_press() {
  fx::PressLatch l;
  TEST_ASSERT_FALSE(l.look(false, 0));
  TEST_ASSERT_TRUE(l.look(false, 1));
  TEST_ASSERT_FALSE(l.look(false, 0));
}

// Two quick presses between looks become two clicks for fx::Button.
void test_two_missed_presses_make_two_clicks() {
  fx::PressLatch l;
  fx::Button b;
  b.update(0.1f, false);
  int clicks = 0;
  const uint32_t counts[] = {2, 0, 0, 0, 0};
  for (uint32_t c : counts) {
    if (b.update(0.1f, l.look(false, c)) == fx::ButtonEvent::Click) ++clicks;
  }
  TEST_ASSERT_EQUAL(2, clicks);
}

// A press already seen down isn't counted again after it ends.
void test_no_extra_click() {
  fx::PressLatch l;
  fx::Button b;
  b.update(0.1f, false);
  int clicks = 0;
  if (b.update(0.1f, l.look(true, 1)) == fx::ButtonEvent::Click) ++clicks;
  for (int i = 0; i < 4; ++i) {
    if (b.update(0.1f, l.look(false, 0)) == fx::ButtonEvent::Click) ++clicks;
  }
  TEST_ASSERT_EQUAL(1, clicks);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_held_press);
  RUN_TEST(test_missed_press);
  RUN_TEST(test_two_missed_presses_make_two_clicks);
  RUN_TEST(test_no_extra_click);
  return UNITY_END();
}
