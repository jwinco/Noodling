#include <unity.h>

#include <cstdio>
#include <cstring>

#include "fx/trail.h"

using fx::Trail;

void setUp() {}
void tearDown() {}

void test_noise_is_not_a_trail() {
  Trail t;
  std::memset(&t, 0xA5, sizeof(t));
  TEST_ASSERT_FALSE(fx::trailValid(t));
  char out[64];
  TEST_ASSERT_EQUAL(0, fx::trailFormat(t, out, sizeof(out)));
  TEST_ASSERT_EQUAL_STRING("", out);
}

void test_lines_oldest_first() {
  Trail t;
  fx::trailClear(t, 3);
  fx::trailAdd(t, 1200, "open 95");
  fx::trailAdd(t, 15050, "sound Pop");
  char out[128];
  fx::trailFormat(t, out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("1.2 open 95;15.0 sound Pop", out);
  TEST_ASSERT_EQUAL(3, t.boots);
}

void test_full_drops_the_oldest() {
  Trail t;
  fx::trailClear(t, 0);
  char text[8];
  for (int i = 0; i < fx::kTrailLines + 5; ++i) {
    std::snprintf(text, sizeof(text), "e%d", i);
    fx::trailAdd(t, 1000u * i, text);
  }
  TEST_ASSERT_TRUE(fx::trailValid(t));
  TEST_ASSERT_EQUAL(fx::kTrailLines, t.count);
  char out[2048];
  fx::trailFormat(t, out, sizeof(out));
  TEST_ASSERT_EQUAL(0, std::strncmp(out, "5.0 e5;", 7));
  TEST_ASSERT_NOT_NULL(std::strstr(out, ";28.0 e28"));
  TEST_ASSERT_NULL(std::strstr(out, " e4;"));
}

void test_long_text_and_separators() {
  Trail t;
  fx::trailClear(t, 0);
  fx::trailAdd(t, 0, "a|b;c this text is far too long to keep all of it here");
  TEST_ASSERT_TRUE(fx::trailValid(t));
  TEST_ASSERT_EQUAL(fx::kTrailText - 1, std::strlen(t.lines[0].text));
  TEST_ASSERT_NULL(std::strchr(t.lines[0].text, '|'));
  TEST_ASSERT_NULL(std::strchr(t.lines[0].text, ';'));
}

void test_small_buffer_stops_whole() {
  Trail t;
  fx::trailClear(t, 0);
  fx::trailAdd(t, 0, "first");
  fx::trailAdd(t, 0, "second line");
  char out[16];
  fx::trailFormat(t, out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("0.0 first", out);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_noise_is_not_a_trail);
  RUN_TEST(test_lines_oldest_first);
  RUN_TEST(test_full_drops_the_oldest);
  RUN_TEST(test_long_text_and_separators);
  RUN_TEST(test_small_buffer_stops_whole);
  return UNITY_END();
}
