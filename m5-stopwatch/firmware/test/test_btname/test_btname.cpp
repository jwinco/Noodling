#include <unity.h>

#include <cstring>

#include "fx/btname.h"
#include "fx/command.h"

void setUp() {}
void tearDown() {}

namespace {
const uint8_t kId[6] = {0x24, 0x0a, 0xc4, 0x11, 0x3f, 0x7a};
}

void test_default_is_a_code_from_the_chip() {
  char out[40];
  fx::bluetoothName("Puck ", "", "Name", "Name", kId, out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("Puck 3F7A", out);
  fx::bluetoothName("TAP ", nullptr, nullptr, "Name", kId, out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("TAP 3F7A", out);
}

void test_typed_name_is_used_when_not_default() {
  char out[40];
  fx::bluetoothName("Puck ", "", "Molly", "Name", kId, out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("Puck Molly", out);
}

void test_chosen_name_wins() {
  char out[40];
  fx::bluetoothName("Puck ", "  Jake's   blue ", "Molly", "Name", kId, out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("Puck Jake's blue", out);
}

void test_clean_limits_and_strips() {
  char out[40];
  fx::cleanBluetoothName("ab\x01" "c\xff" "defghijklmnopqrstuvwxyz", out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("abcdefghijklmnop", out);
  TEST_ASSERT_EQUAL(fx::kMaxBluetoothName, std::strlen(out));
  fx::cleanBluetoothName("   ", out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("", out);
  char small[5];
  fx::cleanBluetoothName("abcdef", small, sizeof(small));
  TEST_ASSERT_EQUAL_STRING("abcd", small);
}

void test_btname_command() {
  char a[] = "btname  Jake 2 ";
  fx::Command c = fx::parseCommand(a);
  TEST_ASSERT_EQUAL(static_cast<int>(fx::CommandType::BtName), static_cast<int>(c.type));
  TEST_ASSERT_EQUAL_STRING("Jake 2", c.text);
  char b[] = "btname";
  c = fx::parseCommand(b);
  TEST_ASSERT_EQUAL(static_cast<int>(fx::CommandType::BtName), static_cast<int>(c.type));
  TEST_ASSERT_EQUAL_STRING("", c.text);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_default_is_a_code_from_the_chip);
  RUN_TEST(test_typed_name_is_used_when_not_default);
  RUN_TEST(test_chosen_name_wins);
  RUN_TEST(test_clean_limits_and_strips);
  RUN_TEST(test_btname_command);
  return UNITY_END();
}
