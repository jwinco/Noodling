#include <unity.h>

#include <cstring>

#include "fx/command.h"

void setUp() {}
void tearDown() {}

static fx::Command parse(const char* text, char* buffer) {
  std::strcpy(buffer, text);
  return fx::parseCommand(buffer);
}

static void test_simple_commands() {
  char b[256];
  TEST_ASSERT_EQUAL(fx::CommandType::Next, parse("next", b).type);
  TEST_ASSERT_EQUAL(fx::CommandType::Previous, parse("  PREV \r", b).type);
  TEST_ASSERT_EQUAL(fx::CommandType::Call, parse("call", b).type);
  TEST_ASSERT_EQUAL(fx::CommandType::Unknown, parse("dance", b).type);
}

static void test_numbers() {
  char b[256];
  fx::Command c = parse("pattern 29", b);
  TEST_ASSERT_EQUAL(fx::CommandType::Pattern, c.type);
  TEST_ASSERT_EQUAL(29, c.number);
  TEST_ASSERT_EQUAL(fx::CommandType::Unknown, parse("bright 101", b).type);
  TEST_ASSERT_EQUAL(fx::CommandType::Unknown, parse("pattern", b).type);
  c = parse("time 1796000000 -420", b);
  TEST_ASSERT_EQUAL(fx::CommandType::Time, c.type);
  TEST_ASSERT_EQUAL(1796000000LL, c.number);
  TEST_ASSERT_EQUAL(-420, c.number2);
  c = parse("sync off", b);
  TEST_ASSERT_EQUAL(fx::CommandType::Sync, c.type);
  TEST_ASSERT_EQUAL(0, c.number);
}

static void test_text() {
  char b[256];
  fx::Command c = parse("name  Molly Rose ", b);
  TEST_ASSERT_EQUAL(fx::CommandType::Name, c.type);
  TEST_ASSERT_EQUAL_STRING("Molly Rose", c.text);
  c = parse("wifi My Phone|pass|word", b);
  TEST_ASSERT_EQUAL(fx::CommandType::Wifi, c.type);
  TEST_ASSERT_EQUAL_STRING("My Phone", c.text);
  TEST_ASSERT_EQUAL_STRING("pass|word", c.text2);
  c = parse("flight", b);
  TEST_ASSERT_EQUAL(fx::CommandType::Flight, c.type);
  TEST_ASSERT_EQUAL_STRING("", c.text);
}

static void test_lines_arrive_in_pieces() {
  fx::LineReader reader;
  size_t used = 0;
  TEST_ASSERT_FALSE(reader.add("pat", 3, &used));
  TEST_ASSERT_TRUE(reader.add("tern 5\nnext\n", 12, &used));
  TEST_ASSERT_EQUAL_STRING("pattern 5", reader.line());
  TEST_ASSERT_EQUAL(7, used);
  TEST_ASSERT_TRUE(reader.add("next\n", 5, &used));
  TEST_ASSERT_EQUAL_STRING("next", reader.line());
}

static void test_too_long_a_line_is_dropped() {
  fx::LineReader reader;
  size_t used = 0;
  char big[fx::LineReader::kMaxLine + 10];
  std::memset(big, 'x', sizeof(big));
  TEST_ASSERT_FALSE(reader.add(big, sizeof(big), &used));
  TEST_ASSERT_FALSE(reader.add("\n", 1, &used));
  TEST_ASSERT_TRUE(reader.add("next\n", 5, &used));
  TEST_ASSERT_EQUAL_STRING("next", reader.line());
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_simple_commands);
  RUN_TEST(test_numbers);
  RUN_TEST(test_text);
  RUN_TEST(test_lines_arrive_in_pieces);
  RUN_TEST(test_too_long_a_line_is_dropped);
  return UNITY_END();
}
