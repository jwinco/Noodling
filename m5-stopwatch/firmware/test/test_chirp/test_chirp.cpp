#include <unity.h>

#include <algorithm>
#include <cstdlib>

#include "fx/chirp.h"
#include "fx/wsin.h"
#include <cmath>

void setUp() {}
void tearDown() {}

using fx::PetSound;

static int8_t buf[fx::kChirpMaxSamples + 64];

static void test_every_sound_is_audible_and_fits() {
  for (int i = 0; i < static_cast<int>(PetSound::kCount); ++i) {
    const auto s = static_cast<PetSound>(i);
    for (float growl : {0.0f, 1.0f}) {
      const size_t n = fx::renderPetSound(s, buf, fx::kChirpMaxSamples, 7, growl);
      TEST_ASSERT_TRUE_MESSAGE(n > fx::kChirpRate / 50, fx::petSoundName(s));   // over 20 ms
      TEST_ASSERT_TRUE_MESSAGE(n < fx::kChirpMaxSamples, fx::petSoundName(s));  // never cut short
      int peak = 0;
      for (size_t k = 0; k < n; ++k) peak = std::max(peak, std::abs(static_cast<int>(buf[k])));
      TEST_ASSERT_TRUE_MESSAGE(peak > 40, fx::petSoundName(s));
    }
  }
}

static void test_sounds_start_and_end_quietly() {
  // No click: the first and last samples are near silence.
  for (int i = 0; i < static_cast<int>(PetSound::kCount); ++i) {
    const auto s = static_cast<PetSound>(i);
    const size_t n = fx::renderPetSound(s, buf, fx::kChirpMaxSamples, 3);
    TEST_ASSERT_TRUE_MESSAGE(std::abs(buf[0]) < 20, fx::petSoundName(s));
    TEST_ASSERT_TRUE_MESSAGE(std::abs(buf[n - 1]) < 20, fx::petSoundName(s));
  }
}

static void test_same_seed_same_sound_new_seed_a_little_different() {
  static int8_t a[fx::kChirpMaxSamples], b[fx::kChirpMaxSamples];
  const size_t na = fx::renderPetSound(PetSound::Hello, a, fx::kChirpMaxSamples, 11);
  const size_t nb = fx::renderPetSound(PetSound::Hello, b, fx::kChirpMaxSamples, 11);
  TEST_ASSERT_EQUAL(na, nb);
  TEST_ASSERT_EQUAL_INT8_ARRAY(a, b, na);
  const size_t nc = fx::renderPetSound(PetSound::Hello, b, fx::kChirpMaxSamples, 12);
  int diff = 0;
  for (size_t k = 0; k < std::min(na, nc); ++k) diff += a[k] != b[k];
  TEST_ASSERT_TRUE(diff > 100);
  TEST_ASSERT_TRUE(nc > na * 9 / 10 && nc < na * 11 / 10);  // only a nudge
}

static void test_never_writes_past_the_buffer() {
  for (size_t k = 0; k < sizeof(buf); ++k) buf[k] = 99;
  const size_t n = fx::renderPetSound(PetSound::Purr, buf, 500, 1);
  TEST_ASSERT_TRUE(n <= 500);
  TEST_ASSERT_EQUAL_INT8(99, buf[500]);
  TEST_ASSERT_EQUAL(0, fx::renderPetSound(PetSound::kCount, buf, 500, 1));
}

// Update 67: the quick sine matches the plain one, large angles included.
void test_wsin_matches_sin() {
  const float xs[] = {0.0f, 1.0f, 6.0f, 6.3f, -1.0f, -40.0f, 250.0f, 20000.5f, 123456.0f};
  for (float x : xs) TEST_ASSERT_FLOAT_WITHIN(0.01f, std::sin(static_cast<double>(x)), fx::wsin(x));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_every_sound_is_audible_and_fits);
  RUN_TEST(test_sounds_start_and_end_quietly);
  RUN_TEST(test_same_seed_same_sound_new_seed_a_little_different);
  RUN_TEST(test_never_writes_past_the_buffer);
  RUN_TEST(test_wsin_matches_sin);
  return UNITY_END();
}
