#include <unity.h>

#include <cmath>

#include "fx/flame.h"

using fx::FlameTilt;

namespace {
constexpr float kPi = 3.14159265f;
float settle(FlameTilt& f, float gx, float gy, float seconds = 4.0f) {
  for (int i = 0; i < static_cast<int>(seconds * 60); ++i) f.update(1.0f / 60.0f, gx, gy);
  return f.angle();
}
}  // namespace

void setUp() {}
void tearDown() {}

void test_upright_points_up() {
  FlameTilt f;
  TEST_ASSERT_FLOAT_WITHIN(0.02f, 0.0f, settle(f, 0.0f, 1.0f));
}

void test_turned_points_against_gravity() {
  FlameTilt f;
  // Gravity toward the screen's right: the flame leans to the left.
  TEST_ASSERT_FLOAT_WITHIN(0.03f, -kPi / 2, settle(f, 1.0f, 0.0f));
  // Toward the left: it leans right.
  TEST_ASSERT_FLOAT_WITHIN(0.03f, kPi / 2, settle(f, -1.0f, 0.0f));
  // A little tilt, a little lean, the same way the water's surface tips.
  FlameTilt g;
  const float a = settle(g, 0.26f, 0.97f);
  TEST_ASSERT_FLOAT_WITHIN(0.03f, -std::atan2(0.26f, 0.97f), a);
}

void test_upside_down_points_down_the_screen() {
  FlameTilt f;
  settle(f, -1.0f, 0.0f);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, kPi, std::fabs(settle(f, -0.05f, -1.0f)));
}

void test_goes_the_short_way_round() {
  FlameTilt f;
  f.reset(3.0f);
  // From just short of pi to just past it the short way crosses pi, never 0.
  float nearest = 10.0f;
  for (int i = 0; i < 240; ++i) {
    f.update(1.0f / 60.0f, -0.2f, -1.0f);  // up is about +2.95 ... -2.95 rad
    nearest = std::fmin(nearest, std::fabs(f.angle()));
  }
  TEST_ASSERT_TRUE(nearest > 2.5f);
}

void test_flat_keeps_its_way() {
  FlameTilt f;
  settle(f, 1.0f, 0.0f);
  const float before = f.angle();
  TEST_ASSERT_FLOAT_WITHIN(0.05f, before, settle(f, 0.05f, 0.02f));
}

void test_swings_and_settles() {
  FlameTilt f;
  settle(f, 0.0f, 1.0f);
  // A sideways jolt swings it, then it comes back.
  float most = 0.0f;
  for (int i = 0; i < 6; ++i) f.update(1.0f / 60.0f, 1.5f, 1.0f);
  for (int i = 0; i < 30; ++i) most = std::fmax(most, std::fabs(f.update(1.0f / 60.0f, 0.0f, 1.0f)));
  TEST_ASSERT_TRUE(most > 0.1f);
  TEST_ASSERT_FLOAT_WITHIN(0.03f, 0.0f, settle(f, 0.0f, 1.0f));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_upright_points_up);
  RUN_TEST(test_turned_points_against_gravity);
  RUN_TEST(test_upside_down_points_down_the_screen);
  RUN_TEST(test_goes_the_short_way_round);
  RUN_TEST(test_flat_keeps_its_way);
  RUN_TEST(test_swings_and_settles);
  return UNITY_END();
}
