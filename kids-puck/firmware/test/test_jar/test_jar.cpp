#include <unity.h>

#include <cmath>

#include "fx/jar.h"

void setUp() {}
void tearDown() {}

// Runs `seconds` at 60 frames a second with a kick every `beatEvery` seconds (0 = none).
static void run(fx::Jar& jar, float seconds, float beatEvery, float shake) {
  float sinceBeat = 0.0f;
  for (float t = 0.0f; t < seconds; t += 1.0f / 60.0f) {
    sinceBeat += 1.0f / 60.0f;
    const bool beat = beatEvery > 0.0f && sinceBeat >= beatEvery;
    if (beat) sinceBeat -= beatEvery;
    fx::jarUpdate(jar, 1.0f / 60.0f, beat, beatEvery > 0.0f ? 1.0f / beatEvery : 0.0f, shake);
  }
}

static bool allInside(const fx::Jar& jar) {
  for (const fx::Firefly& f : jar.flies) {
    if (std::fabs(f.x) > fx::kJarHalfWidth + 1e-4f || std::fabs(f.y) > fx::kJarHalfHeight + 1e-4f) return false;
  }
  return true;
}

static void test_the_beat_brings_them_into_step() {
  for (uint32_t seed = 1; seed <= 20; ++seed) {
    fx::Jar jar;
    fx::jarBegin(jar, seed);
    run(jar, 20.0f, 1.0f, 0.0f);  // every other kick at 120 beats a minute
    TEST_ASSERT_TRUE_MESSAGE(fx::jarSpread(jar) < 0.08f, "not in step after 20 flashes");
  }
}

static void test_a_shake_knocks_them_out_of_step() {
  fx::Jar jar;
  fx::jarBegin(jar, 7);
  run(jar, 20.0f, 1.0f, 0.0f);
  const float together = fx::jarSpread(jar);
  run(jar, 2.0f, 0.0f, 2.5f);
  TEST_ASSERT_TRUE(fx::jarSpread(jar) > together + 0.05f);
}

static void test_they_stay_in_the_jar() {
  for (uint32_t seed = 1; seed <= 20; ++seed) {
    fx::Jar jar;
    fx::jarBegin(jar, seed);
    run(jar, 10.0f, 0.0f, 0.0f);
    TEST_ASSERT_TRUE(allInside(jar));
    run(jar, 5.0f, 0.0f, 3.0f);
    TEST_ASSERT_TRUE(allInside(jar));
  }
}

static void test_they_twinkle_without_music() {
  fx::Jar jar;
  fx::jarBegin(jar, 3);
  int flashes = 0;
  float before[fx::kJarFlies];
  for (int i = 0; i < 600; ++i) {
    for (int k = 0; k < fx::kJarFlies; ++k) before[k] = jar.flies[k].glow;
    fx::jarUpdate(jar, 1.0f / 60.0f, false, 0.0f, 0.0f);
    for (int k = 0; k < fx::kJarFlies; ++k) flashes += jar.flies[k].glow > before[k] + 0.5f ? 1 : 0;
  }
  TEST_ASSERT_TRUE(flashes > fx::kJarFlies * 2);  // ten seconds: every fly flashes a few times
}

static void test_bad_input_is_safe() {
  fx::Jar jar;
  fx::jarBegin(jar, 0);
  fx::jarUpdate(jar, -1.0f, true, 2.0f, 1.0f);
  fx::jarUpdate(jar, 10.0f, true, 2.0f, NAN);
  fx::jarUpdate(jar, 1.0f / 60.0f, true, 2.0f, 100.0f);
  TEST_ASSERT_TRUE(allInside(jar));
  for (const fx::Firefly& f : jar.flies) TEST_ASSERT_TRUE(f.phase >= 0.0f && f.phase < 1.0f);
}

static void test_they_dont_hug_the_glass() {
  int nearGlass = 0;
  int total = 0;
  for (uint32_t seed = 1; seed <= 10; ++seed) {
    fx::Jar jar;
    fx::jarBegin(jar, seed);
    for (int i = 0; i < 60 * 20; ++i) {
      fx::jarUpdate(jar, 1.0f / 60.0f, false, 0.0f, 0.0f);
      if (i % 30 != 0) continue;
      for (const fx::Firefly& f : jar.flies) {
        ++total;
        if (std::fabs(f.x) > fx::kJarHalfWidth * 0.95f || std::fabs(f.y) > fx::kJarHalfHeight * 0.95f) ++nearGlass;
      }
    }
  }
  TEST_ASSERT_TRUE_MESSAGE(nearGlass * 10 < total, "more than a tenth of the time against the glass");
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_the_beat_brings_them_into_step);
  RUN_TEST(test_a_shake_knocks_them_out_of_step);
  RUN_TEST(test_they_stay_in_the_jar);
  RUN_TEST(test_they_twinkle_without_music);
  RUN_TEST(test_they_dont_hug_the_glass);
  RUN_TEST(test_bad_input_is_safe);
  return UNITY_END();
}
