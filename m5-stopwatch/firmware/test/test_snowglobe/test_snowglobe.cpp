#include <unity.h>

#include "fx/snowglobe.h"

void setUp() {}
void tearDown() {}

using fx::SnowGlobe;

static SnowGlobe globe;  // big: keep it off the stack

static void run(SnowGlobe& g, float seconds, float gx, float gy, float shake) {
  for (float t = 0.0f; t < seconds; t += 1.0f / 60.0f) g.update(1.0f / 60.0f, gx, gy, shake);
}

static void meanSettled(const SnowGlobe& g, float* mx, float* my) {
  double sx = 0, sy = 0;
  int n = 0;
  for (int cy = 0; cy < SnowGlobe::kGrid; ++cy) {
    for (int cx = 0; cx < SnowGlobe::kGrid; ++cx) {
      const uint8_t c = g.cell(cx, cy);
      if (c == 0 || c == SnowGlobe::kSolid) continue;
      sx += (cx + 0.5) * SnowGlobe::kCell * c;
      sy += (cy + 0.5) * SnowGlobe::kCell * c;
      n += c;
    }
  }
  *mx = n ? static_cast<float>(sx / n) : 0.0f;
  *my = n ? static_cast<float>(sy / n) : 0.0f;
}

static void test_no_flake_is_ever_lost() {
  globe.begin(466, 7);
  TEST_ASSERT_EQUAL(SnowGlobe::kFlakes, globe.flying());
  for (int i = 0; i < 40; ++i) {
    run(globe, 0.5f, 0.0f, 1.0f, (i % 7 == 0) ? 2.5f : 0.0f);
    TEST_ASSERT_EQUAL(SnowGlobe::kFlakes, globe.flying() + globe.settled());
  }
}

static void test_left_still_it_all_settles_at_the_bottom() {
  globe.begin(466, 3);
  run(globe, 60.0f, 0.0f, 1.0f, 0.0f);
  TEST_ASSERT_TRUE(globe.flying() < SnowGlobe::kFlakes / 50);
  TEST_ASSERT_TRUE(globe.energy() < 0.01f);
  float mx, my;
  meanSettled(globe, &mx, &my);
  TEST_ASSERT_TRUE(my > globe.floorY() - 40.0f);
}

static void test_a_harder_shake_lifts_more_snow() {
  globe.begin(466, 5);
  run(globe, 60.0f, 0.0f, 1.0f, 0.0f);
  static SnowGlobe gentle, hard;
  gentle = globe;
  hard = globe;
  run(gentle, 0.5f, 0.0f, 1.0f, 0.4f);
  run(hard, 0.5f, 0.0f, 1.0f, 2.5f);
  TEST_ASSERT_TRUE(hard.flying() > gentle.flying() * 2);
  TEST_ASSERT_TRUE(hard.energy() > gentle.energy());
  // And it all settles again.
  run(hard, 70.0f, 0.0f, 1.0f, 0.0f);
  TEST_ASSERT_TRUE(hard.flying() < SnowGlobe::kFlakes / 50);
}

static void test_tilted_the_pile_slides_to_the_low_side() {
  globe.begin(466, 9);
  run(globe, 60.0f, 0.0f, 1.0f, 0.0f);
  float x0, y0;
  meanSettled(globe, &x0, &y0);
  run(globe, 30.0f, 1.0f, 0.15f, 0.0f);  // turned onto its right side
  float x1, y1;
  meanSettled(globe, &x1, &y1);
  TEST_ASSERT_TRUE(x1 > x0 + 20.0f);
}

static void test_snow_piles_on_a_snowman() {
  globe.begin(466, 11);
  globe.solidCircle(233.0f, 250.0f, 30.0f);
  run(globe, 60.0f, 0.0f, 1.0f, 0.0f);
  int onTop = 0;
  const int cx = 233 / SnowGlobe::kCell;
  for (int dx = -3; dx <= 3; ++dx) {
    for (int cy = (250 - 50) / SnowGlobe::kCell; cy < (250 - 25) / SnowGlobe::kCell; ++cy) {
      const uint8_t c = globe.cell(cx + dx, cy);
      if (c != SnowGlobe::kSolid) onTop += c;
    }
  }
  TEST_ASSERT_TRUE(onTop > 0);
}

static void test_a_tap_stirs_it_up() {
  globe.begin(466, 13);
  run(globe, 60.0f, 0.0f, 1.0f, 0.0f);
  const int before = globe.flying();
  globe.stir(233.0f, globe.floorY() - 5.0f, 1.0f);
  TEST_ASSERT_TRUE(globe.flying() > before + 10);
  TEST_ASSERT_TRUE(globe.energy() > 0.3f);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_no_flake_is_ever_lost);
  RUN_TEST(test_left_still_it_all_settles_at_the_bottom);
  RUN_TEST(test_a_harder_shake_lifts_more_snow);
  RUN_TEST(test_tilted_the_pile_slides_to_the_low_side);
  RUN_TEST(test_snow_piles_on_a_snowman);
  RUN_TEST(test_a_tap_stirs_it_up);
  return UNITY_END();
}
