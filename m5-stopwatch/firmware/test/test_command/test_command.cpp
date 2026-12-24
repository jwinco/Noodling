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

static void test_night_out_commands() {
  char a[] = "timer Big John 75";
  fx::Command c = fx::parseCommand(a);
  TEST_ASSERT_EQUAL(fx::CommandType::Timer, c.type);
  TEST_ASSERT_EQUAL_STRING("Big John", c.text);
  TEST_ASSERT_EQUAL(75, c.number);
  char b[] = "timer John";
  TEST_ASSERT_EQUAL(fx::CommandType::Unknown, fx::parseCommand(b).type);
  char w[] = "where 40.786 -119.206";
  c = fx::parseCommand(w);
  TEST_ASSERT_EQUAL(fx::CommandType::Where, c.type);
  TEST_ASSERT_EQUAL(40786000, c.number);
  TEST_ASSERT_EQUAL(-119206000, c.number2);
  char l[] = "lost Ann|555|a@b.c|Camp";
  c = fx::parseCommand(l);
  TEST_ASSERT_EQUAL(fx::CommandType::Lost, c.type);
  TEST_ASSERT_EQUAL_STRING("Ann|555|a@b.c|Camp", c.text);
  char m[] = "meet";
  TEST_ASSERT_EQUAL(fx::CommandType::Unknown, fx::parseCommand(m).type);
  char s[] = "shout";
  TEST_ASSERT_EQUAL(fx::CommandType::Shout, fx::parseCommand(s).type);
}

static void test_swarm_cues() {
  char a[] = "swarm wave";
  fx::Command c = fx::parseCommand(a);
  TEST_ASSERT_TRUE(c.type == fx::CommandType::Swarm);
  TEST_ASSERT_EQUAL_STRING("wave", c.text);
  char b[] = "swarm colour 170";
  c = fx::parseCommand(b);
  TEST_ASSERT_TRUE(c.type == fx::CommandType::Swarm);
  TEST_ASSERT_EQUAL_STRING("colour", c.text);
  TEST_ASSERT_EQUAL(170, c.number);
  char d[] = "swarm";
  TEST_ASSERT_TRUE(fx::parseCommand(d).type == fx::CommandType::Unknown);
}

static void test_lock_commands() {
  char a[] = "lockcode abba";
  fx::Command c = fx::parseCommand(a);
  TEST_ASSERT_TRUE(c.type == fx::CommandType::LockCode);
  TEST_ASSERT_EQUAL_STRING("abba", c.text);
  char b[] = "unlock";
  TEST_ASSERT_TRUE(fx::parseCommand(b).type == fx::CommandType::Unlock);
  char d[] = "autolock 30";
  c = fx::parseCommand(d);
  TEST_ASSERT_TRUE(c.type == fx::CommandType::AutoLock);
  TEST_ASSERT_EQUAL(30, c.number);
  char e[] = "autolock soon";
  TEST_ASSERT_TRUE(fx::parseCommand(e).type == fx::CommandType::Unknown);
  char f[] = "touchreset";
  TEST_ASSERT_TRUE(fx::parseCommand(f).type == fx::CommandType::TouchReset);
  char g[] = "log clear";
  c = fx::parseCommand(g);
  TEST_ASSERT_TRUE(c.type == fx::CommandType::Log);
  TEST_ASSERT_EQUAL_STRING("clear", c.text);
  char h[] = "speed";
  TEST_ASSERT_TRUE(fx::parseCommand(h).type == fx::CommandType::Speed);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_simple_commands);
  RUN_TEST(test_numbers);
  RUN_TEST(test_text);
  RUN_TEST(test_lines_arrive_in_pieces);
  RUN_TEST(test_too_long_a_line_is_dropped);
  RUN_TEST(test_night_out_commands);
  RUN_TEST(test_swarm_cues);
  RUN_TEST(test_lock_commands);
  return UNITY_END();
}
