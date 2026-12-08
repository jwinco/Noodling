#include <unity.h>

#include "fx/lock.h"

void setUp() {}
void tearDown() {}

static void test_codes_are_read_from_the_phone() {
  char code[16];
  TEST_ASSERT_TRUE(fx::parseLockCode("abba", code, sizeof(code)));
  TEST_ASSERT_EQUAL_STRING("ABBA", code);
  TEST_ASSERT_TRUE(fx::parseLockCode("A B B A B", code, sizeof(code)));
  TEST_ASSERT_EQUAL_STRING("ABBAB", code);
  TEST_ASSERT_FALSE(fx::parseLockCode("ABA", code, sizeof(code)));        // too short
  TEST_ASSERT_FALSE(fx::parseLockCode("ABABABABA", code, sizeof(code)));  // too long
  TEST_ASSERT_FALSE(fx::parseLockCode("ABCA", code, sizeof(code)));
  TEST_ASSERT_FALSE(fx::parseLockCode("", code, sizeof(code)));
}

static void test_the_code_unlocks_after_wrong_presses() {
  fx::CodeEntry entry;
  const char* code = "ABBA";
  TEST_ASSERT_FALSE(entry.press('B', code));
  TEST_ASSERT_FALSE(entry.press('B', code));
  TEST_ASSERT_FALSE(entry.press('A', code));
  TEST_ASSERT_FALSE(entry.press('B', code));
  TEST_ASSERT_FALSE(entry.press('B', code));
  TEST_ASSERT_TRUE(entry.press('A', code));  // ...A B B A
  TEST_ASSERT_EQUAL(0, entry.count());
}

static void test_many_presses_never_overflow() {
  fx::CodeEntry entry;
  for (int i = 0; i < 100; ++i) TEST_ASSERT_FALSE(entry.press('A', "BBBBBBBB"));
  TEST_ASSERT_EQUAL(fx::kLockCodeMax, entry.count());
  for (int i = 0; i < 7; ++i) TEST_ASSERT_FALSE(entry.press('B', "BBBBBBBB"));
  TEST_ASSERT_TRUE(entry.press('B', "BBBBBBBB"));
}

static void test_no_code_never_unlocks() {
  fx::CodeEntry entry;
  for (int i = 0; i < 10; ++i) TEST_ASSERT_FALSE(entry.press(i % 2 ? 'A' : 'B', ""));
}

static void test_party_mode_locks_after_the_minutes() {
  TEST_ASSERT_FALSE(fx::autoLockDue(10000.0f, 10000.0f, 0));  // never
  TEST_ASSERT_FALSE(fx::autoLockDue(29 * 60.0f, 10000.0f, 30));
  TEST_ASSERT_FALSE(fx::autoLockDue(10000.0f, 29 * 60.0f, 30));  // a phone was near
  TEST_ASSERT_TRUE(fx::autoLockDue(30 * 60.0f, 30 * 60.0f, 30));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_codes_are_read_from_the_phone);
  RUN_TEST(test_the_code_unlocks_after_wrong_presses);
  RUN_TEST(test_many_presses_never_overflow);
  RUN_TEST(test_no_code_never_unlocks);
  RUN_TEST(test_party_mode_locks_after_the_minutes);
  return UNITY_END();
}
