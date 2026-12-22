#include <unity.h>

#include <cmath>

#include "fx/brush.h"

using fx::BrushEvent;
using fx::BrushTimer;

void setUp() {}
void tearDown() {}

static void test_waits_for_a_tap() {
  BrushTimer b;
  b.reset();
  TEST_ASSERT_FALSE(b.started());
  TEST_ASSERT_EQUAL(static_cast<int>(BrushEvent::None), static_cast<int>(b.update(10.0f, 1.0f)));
  TEST_ASSERT_EQUAL_FLOAT(0.0f, b.progress());
}

static void test_one_minute_in_four_corners() {
  BrushTimer b;
  b.start();
  int corners = 0, done = 0;
  float t = 0.0f;
  while (!b.done() && t < 200.0f) {
    const BrushEvent e = b.update(0.02f, 0.0f);
    t += 0.02f;
    if (e == BrushEvent::NextZone) {
      ++corners;
      TEST_ASSERT_FLOAT_WITHIN(0.05f, fx::kBrushZoneSeconds * corners, t);
      TEST_ASSERT_EQUAL(corners, b.zone());
    }
    if (e == BrushEvent::Done) ++done;
  }
  TEST_ASSERT_EQUAL(3, corners);
  TEST_ASSERT_EQUAL(1, done);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 4.0f * fx::kBrushZoneSeconds, t);
  TEST_ASSERT_EQUAL_FLOAT(1.0f, b.progress());
  TEST_ASSERT_EQUAL(static_cast<int>(BrushEvent::None), static_cast<int>(b.update(1.0f, 0.0f)));
}

static void test_corners_shine_in_turn() {
  BrushTimer b;
  b.start();
  const int steps = static_cast<int>(fx::kBrushZoneSeconds * 1.5f * 10.0f + 0.5f);
  for (int i = 0; i < steps; ++i) b.update(0.1f, 0.0f);  // a corner and a half
  TEST_ASSERT_EQUAL(1, b.zone());
  TEST_ASSERT_EQUAL_FLOAT(1.0f, b.clean(0));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.5f, b.clean(1));
  TEST_ASSERT_EQUAL_FLOAT(0.0f, b.clean(2));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.5f / 4.0f, b.progress());
}

static void test_a_long_hitch_skips_no_corner() {
  BrushTimer b;
  b.start();
  b.update(40.0f, 0.0f);
  TEST_ASSERT_EQUAL(0, b.zone());
}

static void test_scrub_follows_the_brushing() {
  BrushTimer b;
  b.start();
  for (int i = 0; i < 60; ++i) b.update(1.0f / 60.0f, 0.8f);
  TEST_ASSERT_TRUE(b.scrub() > 0.9f);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, b.still());
  for (int i = 0; i < 180; ++i) b.update(1.0f / 60.0f, 0.02f);
  TEST_ASSERT_TRUE(b.scrub() < 0.1f);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 3.0f, b.still());
}

static void test_the_clock_runs_even_when_still() {
  // A watch on the other wrist still times the two minutes.
  BrushTimer b;
  b.start();
  for (int i = 0; i < 1300; ++i) b.update(0.1f, 0.0f);
  TEST_ASSERT_TRUE(b.done());
}

static void test_bad_input_changes_nothing() {
  BrushTimer b;
  b.start();
  b.update(NAN, 1.0f);
  b.update(-1.0f, 1.0f);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, b.progress());
  b.update(0.1f, NAN);
  TEST_ASSERT_TRUE(std::isfinite(b.scrub()));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_waits_for_a_tap);
  RUN_TEST(test_one_minute_in_four_corners);
  RUN_TEST(test_corners_shine_in_turn);
  RUN_TEST(test_a_long_hitch_skips_no_corner);
  RUN_TEST(test_scrub_follows_the_brushing);
  RUN_TEST(test_the_clock_runs_even_when_still);
  RUN_TEST(test_bad_input_changes_nothing);
  return UNITY_END();
}
