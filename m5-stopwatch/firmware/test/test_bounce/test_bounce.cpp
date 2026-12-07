#include <unity.h>

#include <cmath>
#include <cstring>

#include "fx/bounce.h"

void setUp() {}
void tearDown() {}

namespace {
constexpr float kDt = 1.0f / 40.0f;

// Rocking at `perMinute`, `size` g, along `axis`, for `seconds`.
void rock(fx::BounceCounter& c, float& clock, float seconds, float perMinute, float size, fx::Vec3 axis) {
  const fx::Vec3 down = {0.0f, 0.0f, 1.0f};  // lying on its back
  for (float t = 0.0f; t < seconds; t += kDt, clock += kDt) {
    const float a = size * std::sin(clock * perMinute / 60.0f * 6.2832f);
    c.update(kDt, down + axis * a);
  }
}
}  // namespace

static void test_steady_bouncing_is_counted() {
  fx::BounceCounter c;
  float clock = 0.0f;
  rock(c, clock, 60.0f, 120.0f, 0.6f, {0.0f, 1.0f, 0.0f});
  TEST_ASSERT_INT_WITHIN(6, 120, c.count());
  TEST_ASSERT_FLOAT_WITHIN(12.0f, 120.0f, c.pace());
  TEST_ASSERT_GREATER_THAN(7.0f, c.rhythm());
  TEST_ASSERT_FLOAT_WITHIN(1.5f, 6.0f, c.intensity());
}

static void test_any_direction_counts() {
  fx::BounceCounter c;
  float clock = 0.0f;
  rock(c, clock, 30.0f, 90.0f, 0.4f, fx::normalize({1.0f, 0.0f, 1.0f}));
  TEST_ASSERT_INT_WITHIN(4, 45, c.count());
}

static void test_stillness_counts_nothing_and_pauses() {
  fx::BounceCounter c;
  float clock = 0.0f;
  rock(c, clock, 10.0f, 0.0f, 0.0f, {0.0f, 1.0f, 0.0f});
  TEST_ASSERT_EQUAL(0, c.count());
  TEST_ASSERT_TRUE(c.paused());
}

static void test_a_pause_ends_a_run() {
  fx::BounceCounter c;
  float clock = 0.0f;
  rock(c, clock, 20.0f, 120.0f, 0.5f, {0.0f, 1.0f, 0.0f});
  rock(c, clock, 5.0f, 0.0f, 0.0f, {0.0f, 1.0f, 0.0f});
  rock(c, clock, 10.0f, 120.0f, 0.5f, {0.0f, 1.0f, 0.0f});
  TEST_ASSERT_FLOAT_WITHIN(2.0f, 20.0f, c.longestRun());
}

static void test_sessions_survive_being_saved() {
  fx::BounceSession s;
  s.start = 1797053440;
  s.seconds = 900;
  s.count = 1500;
  s.rating = 9;
  s.emoji = 1;
  std::strcpy(s.comment, "wow, again");
  char line[128];
  TEST_ASSERT_GREATER_THAN(0, fx::encodeSession(s, line, sizeof(line)));
  fx::BounceSession back;
  TEST_ASSERT_TRUE(fx::decodeSession(line, &back));
  TEST_ASSERT_EQUAL(1797053440, back.start);
  TEST_ASSERT_EQUAL(1500, back.count);
  TEST_ASSERT_EQUAL(1, back.emoji);
  TEST_ASSERT_EQUAL_STRING("wow; again", back.comment);
  TEST_ASSERT_FALSE(fx::decodeSession("nonsense", &back));
}

static void test_ratings_reward_length_and_effort() {
  TEST_ASSERT_LESS_THAN(3, fx::rateSession(60, 2, 2, 40));
  TEST_ASSERT_GREATER_THAN(8, fx::rateSession(1200, 9, 9, 130));
  TEST_ASSERT_EQUAL_STRING("LEGENDARY", fx::ratingWord(10));
}

static void test_the_log_keeps_the_newest() {
  fx::BounceLog log;
  for (int i = 0; i < fx::BounceLog::kMax + 5; ++i) {
    fx::BounceSession s;
    s.count = i;
    s.seconds = 10;
    log.add(s);
  }
  TEST_ASSERT_EQUAL(fx::BounceLog::kMax, log.count());
  TEST_ASSERT_EQUAL(fx::BounceLog::kMax + 4, log.session(0).count);
  TEST_ASSERT_EQUAL(fx::BounceLog::kMax + 4, log.bestCount());
  TEST_ASSERT_EQUAL(10 * fx::BounceLog::kMax, log.totalSeconds());
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_steady_bouncing_is_counted);
  RUN_TEST(test_any_direction_counts);
  RUN_TEST(test_stillness_counts_nothing_and_pauses);
  RUN_TEST(test_a_pause_ends_a_run);
  RUN_TEST(test_sessions_survive_being_saved);
  RUN_TEST(test_ratings_reward_length_and_effort);
  RUN_TEST(test_the_log_keeps_the_newest);
  return UNITY_END();
}
