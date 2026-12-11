#include <unity.h>

#include <cstdlib>
#include <vector>

#include "fx/sound.h"

using fx::Sound;

void setUp() {}
void tearDown() {}

static std::vector<int16_t> make(Sound s, float pitch = 1.0f, uint32_t seed = 1) {
  std::vector<int16_t> buf(fx::soundMaxLength());
  buf.resize(fx::renderSound(s, pitch, seed, buf.data(), buf.size()));
  return buf;
}

static int peakOf(const std::vector<int16_t>& v) {
  int p = 0;
  for (int16_t x : v) p = std::abs(x) > p ? std::abs(x) : p;
  return p;
}

void test_every_sound_is_heard_and_fits() {
  for (int i = 0; i < static_cast<int>(Sound::kCount); ++i) {
    const Sound s = static_cast<Sound>(i);
    for (float pitch : {0.7f, 1.0f, 1.4f}) {
      const auto v = make(s, pitch);
      TEST_ASSERT_TRUE_MESSAGE(v.size() > 100, fx::soundName(s));
      TEST_ASSERT_TRUE_MESSAGE(v.size() <= fx::soundMaxLength(), fx::soundName(s));
      const int peak = peakOf(v);
      TEST_ASSERT_TRUE_MESSAGE(peak > 2000, fx::soundName(s));    // loud enough to hear
      TEST_ASSERT_TRUE_MESSAGE(peak < 32767, fx::soundName(s));   // and never clipped
    }
  }
}

void test_sounds_start_and_end_quietly() {
  for (int i = 0; i < static_cast<int>(Sound::kCount); ++i) {
    const auto v = make(static_cast<Sound>(i));
    TEST_ASSERT_TRUE(std::abs(v.front()) < 200);
    TEST_ASSERT_TRUE(std::abs(v.back()) < 200);
  }
}

void test_the_same_seed_makes_the_same_sound() {
  TEST_ASSERT_TRUE(make(Sound::Giggle, 1.0f, 3) == make(Sound::Giggle, 1.0f, 3));
  TEST_ASSERT_FALSE(make(Sound::Giggle, 1.0f, 3) == make(Sound::Giggle, 1.0f, 4));
}

void test_a_small_buffer_is_never_overrun() {
  std::vector<int16_t> buf(1000, 0x5555);
  const size_t n = fx::renderSound(Sound::Lullaby, 1.0f, 1, buf.data(), 500);
  TEST_ASSERT_TRUE(n <= 500);
  for (size_t i = 500; i < buf.size(); ++i) TEST_ASSERT_EQUAL_INT16(0x5555, buf[i]);
}

void test_babble_grows_with_the_words() {
  std::vector<int16_t> buf(fx::kSoundRate * 4);
  const size_t shortOne = fx::renderBabble("hi", 1.0f, buf.data(), buf.size());
  const size_t longOne = fx::renderBabble("hello there, my lovely friend", 1.0f, buf.data(), buf.size());
  TEST_ASSERT_TRUE(shortOne > 0);
  TEST_ASSERT_TRUE(longOne > shortOne * 3);
  TEST_ASSERT_EQUAL(0u, fx::renderBabble("", 1.0f, buf.data(), buf.size()) > 4000 ? 1u : 0u);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_every_sound_is_heard_and_fits);
  RUN_TEST(test_sounds_start_and_end_quietly);
  RUN_TEST(test_the_same_seed_makes_the_same_sound);
  RUN_TEST(test_a_small_buffer_is_never_overrun);
  RUN_TEST(test_babble_grows_with_the_words);
  return UNITY_END();
}
