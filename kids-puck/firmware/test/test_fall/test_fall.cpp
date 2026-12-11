#include <unity.h>

#include <cmath>

#include "fx/fall.h"

void setUp() {}
void tearDown() {}

namespace {
constexpr float kDt = 1.0f / 50.0f;

// Feeds `seconds` of one reading; returns true if a fall was seen.
bool feed(fx::FallDetector& f, fx::Vec3 pull, float seconds) {
  bool fell = false;
  for (float t = 0.0f; t < seconds; t += kDt) fell = f.update(kDt, pull) || fell;
  return fell;
}

// Dancing: the pull swings about.
bool dance(fx::FallDetector& f, float seconds, float& clock) {
  bool fell = false;
  for (float t = 0.0f; t < seconds; t += kDt, clock += kDt) {
    const fx::Vec3 pull = {0.6f * std::sin(clock * 13.0f), 1.0f + 0.7f * std::sin(clock * 9.0f), 0.0f};
    fell = f.update(kDt, pull) || fell;
  }
  return fell;
}
}  // namespace

static void test_a_drop_then_stillness_is_a_fall() {
  fx::FallDetector f;
  TEST_ASSERT_FALSE(feed(f, {0, 1, 0}, 1.0f));
  TEST_ASSERT_FALSE(feed(f, {0, 0.1f, 0}, 0.3f));  // falling
  TEST_ASSERT_FALSE(feed(f, {0, 3.0f, 0}, 0.04f)); // the knock
  TEST_ASSERT_TRUE(feed(f, {0, 0, 1.0f}, 3.0f));   // lying on the ground
}

static void test_a_jump_while_dancing_is_not() {
  fx::FallDetector f;
  float clock = 0.0f;
  TEST_ASSERT_FALSE(dance(f, 2.0f, clock));
  TEST_ASSERT_FALSE(feed(f, {0, 0.1f, 0}, 0.35f));  // in the air
  TEST_ASSERT_FALSE(feed(f, {0, 2.8f, 0}, 0.05f));  // landing
  TEST_ASSERT_FALSE(dance(f, 6.0f, clock));         // still dancing
}

static void test_a_short_dip_is_not() {
  fx::FallDetector f;
  TEST_ASSERT_FALSE(feed(f, {0, 0.2f, 0}, 0.05f));
  TEST_ASSERT_FALSE(feed(f, {0, 3.0f, 0}, 0.04f));
  TEST_ASSERT_FALSE(feed(f, {0, 1.0f, 0}, 4.0f));
}

static void test_the_still_meter_counts_untouched_time() {
  fx::StillMeter s;
  for (int i = 0; i < 100; ++i) s.update(kDt, {0, 0, 1});
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 2.0f, s.seconds());
  s.update(kDt, {0.5f, 0.5f, 0.5f});
  TEST_ASSERT_EQUAL_FLOAT(0.0f, s.seconds());
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_a_drop_then_stillness_is_a_fall);
  RUN_TEST(test_a_jump_while_dancing_is_not);
  RUN_TEST(test_a_short_dip_is_not);
  RUN_TEST(test_the_still_meter_counts_untouched_time);
  return UNITY_END();
}
