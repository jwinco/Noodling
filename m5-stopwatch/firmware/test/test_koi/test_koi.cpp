#include <unity.h>

#include <cmath>

#include "fx/koi.h"

void setUp() {}
void tearDown() {}

static void run(fx::Pond& pond, float seconds, bool touching, float tx, float ty) {
  for (float t = 0.0f; t < seconds; t += 1.0f / 60.0f) fx::pondUpdate(pond, 1.0f / 60.0f, touching, tx, ty);
}

static float headDistance(const fx::Koi& k, float x, float y) {
  return std::sqrt((k.x[0] - x) * (k.x[0] - x) + (k.y[0] - y) * (k.y[0] - y));
}

static void test_they_stay_in_the_pond() {
  for (uint32_t seed = 1; seed <= 20; ++seed) {
    fx::Pond pond;
    fx::pondBegin(pond, seed);
    for (int i = 0; i < 60 * 60; ++i) {
      fx::pondUpdate(pond, 1.0f / 60.0f, false, 0.0f, 0.0f);
      for (const fx::Koi& k : pond.koi) {
        for (int s = 0; s < fx::kKoiSpine; ++s) TEST_ASSERT_TRUE(k.x[s] * k.x[s] + k.y[s] * k.y[s] < 1.3f * 1.3f);
        TEST_ASSERT_TRUE(k.x[0] * k.x[0] + k.y[0] * k.y[0] <= 0.951f * 0.951f);
      }
    }
  }
}

static void test_the_body_keeps_its_length() {
  fx::Pond pond;
  fx::pondBegin(pond, 5);
  run(pond, 30.0f, false, 0.0f, 0.0f);
  const float segment = fx::kKoiLength / (fx::kKoiSpine - 1);
  for (const fx::Koi& k : pond.koi) {
    for (int s = 1; s < fx::kKoiSpine; ++s) {
      const float d = std::sqrt((k.x[s] - k.x[s - 1]) * (k.x[s] - k.x[s - 1]) + (k.y[s] - k.y[s - 1]) * (k.y[s] - k.y[s - 1]));
      TEST_ASSERT_FLOAT_WITHIN(0.002f, segment, d);
    }
  }
}

static void test_they_come_to_a_finger() {
  for (uint32_t seed = 1; seed <= 10; ++seed) {
    fx::Pond pond;
    fx::pondBegin(pond, seed);
    run(pond, 12.0f, true, 0.3f, -0.2f);
    int near = 0;
    for (const fx::Koi& k : pond.koi) near += headDistance(k, 0.3f, -0.2f) < 0.4f ? 1 : 0;
    TEST_ASSERT_TRUE_MESSAGE(near >= fx::kKoiCount / 2, "most koi should be near the finger");
  }
}

static void test_they_keep_moving_at_a_steady_pace() {
  fx::Pond pond;
  fx::pondBegin(pond, 2);
  const float x = pond.koi[0].x[0];
  const float y = pond.koi[0].y[0];
  fx::pondUpdate(pond, 1.0f / 60.0f, false, 0.0f, 0.0f);
  const float moved = headDistance(pond.koi[0], x, y);
  TEST_ASSERT_FLOAT_WITHIN(0.0005f, pond.koi[0].speed / 60.0f, moved);
}

static void test_bad_input_is_safe() {
  fx::Pond pond;
  fx::pondBegin(pond, 0);
  fx::pondUpdate(pond, -1.0f, true, NAN, 0.0f);
  fx::pondUpdate(pond, 50.0f, true, NAN, INFINITY);
  for (const fx::Koi& k : pond.koi) TEST_ASSERT_TRUE(std::isfinite(k.x[0]) && std::isfinite(k.heading));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_they_stay_in_the_pond);
  RUN_TEST(test_the_body_keeps_its_length);
  RUN_TEST(test_they_come_to_a_finger);
  RUN_TEST(test_they_keep_moving_at_a_steady_pace);
  RUN_TEST(test_bad_input_is_safe);
  return UNITY_END();
}
