#include <unity.h>

#include <cstring>

#include "fx/holiday.h"

using namespace fx;

void setUp() {}
void tearDown() {}

static void check(Holiday h, int year, int month, int day) {
  int m = 0, d = 0;
  holidayDate(h, year, &m, &d);
  TEST_ASSERT_EQUAL(month, m);
  TEST_ASSERT_EQUAL(day, d);
}

static void test_dates() {
  check(Holiday::Easter, 2026, 4, 5);
  check(Holiday::Easter, 2027, 3, 28);
  check(Holiday::Easter, 2028, 4, 16);
  check(Holiday::Easter, 2019, 4, 21);
  check(Holiday::MothersDay, 2027, 5, 9);
  check(Holiday::FathersDay, 2027, 6, 20);
  check(Holiday::Thanksgiving, 2026, 11, 26);
  check(Holiday::Thanksgiving, 2027, 11, 25);
  check(Holiday::Halloween, 2027, 10, 31);
  TEST_ASSERT_EQUAL(static_cast<int>(Holiday::Christmas), holidayOn(2026, 12, 25));
  TEST_ASSERT_EQUAL(static_cast<int>(Holiday::Easter), holidayOn(2027, 3, 28));
  TEST_ASSERT_EQUAL(-1, holidayOn(2026, 12, 22));
}

static void test_sleeps() {
  TEST_ASSERT_EQUAL(3, sleepsToHoliday(Holiday::Christmas, 2026, 12, 22));
  TEST_ASSERT_EQUAL(0, sleepsToHoliday(Holiday::Christmas, 2026, 12, 25));
  TEST_ASSERT_EQUAL(364, sleepsToHoliday(Holiday::Christmas, 2026, 12, 26));
  TEST_ASSERT_EQUAL(10, sleepsToHoliday(Holiday::NewYear, 2026, 12, 22));
  TEST_ASSERT_EQUAL(96, sleepsToHoliday(Holiday::Easter, 2026, 12, 22));  // 28 March 2027
  TEST_ASSERT_EQUAL(1, sleepsToYearly(12, 23, 2026, 12, 22));
  TEST_ASSERT_EQUAL(364, sleepsToYearly(12, 21, 2026, 12, 22));
  TEST_ASSERT_EQUAL(68, sleepsToYearly(2, 29, 2026, 12, 22));  // 28 February 2027
  TEST_ASSERT_EQUAL(-1, sleepsToDate(2026, 12, 21, 2026, 12, 22));
}

static void test_lists() {
  char b[kBirthdayListSize] = "";
  TEST_ASSERT_TRUE(birthdayAdd(b, sizeof(b), "Grandma", 12, 24));
  TEST_ASSERT_TRUE(birthdayAdd(b, sizeof(b), " Uncle | Bob: ", 1, 3));
  TEST_ASSERT_FALSE(birthdayAdd(b, sizeof(b), "Nobody", 2, 30));
  TEST_ASSERT_FALSE(birthdayAdd(b, sizeof(b), "   ", 2, 3));
  TEST_ASSERT_EQUAL_STRING("Grandma 12-24|Uncle  Bob 01-03", b);
  for (int i = 2; i < kMaxBirthdays; ++i) TEST_ASSERT_TRUE(birthdayAdd(b, sizeof(b), "Cousin Someone", 5, 5));
  TEST_ASSERT_FALSE(birthdayAdd(b, sizeof(b), "One too many", 5, 5));
  TEST_ASSERT_EQUAL(kMaxBirthdays, listCount(b));
  TEST_ASSERT_TRUE(listRemove(b, 0));
  TEST_ASSERT_FALSE(listRemove(b, 99));
  TEST_ASSERT_EQUAL(kMaxBirthdays - 1, listCount(b));
  TEST_ASSERT_EQUAL(0, std::strncmp(b, "Uncle  Bob 01-03|", 17));

  char c[kCountdownListSize] = "";
  TEST_ASSERT_TRUE(countdownAdd(c, sizeof(c), "School", 2027, 1, 6, 1));
  TEST_ASSERT_TRUE(countdownAdd(c, sizeof(c), "Beach day", 0, 8, 15, 4));
  TEST_ASSERT_TRUE(countdownAdd(c, sizeof(c), "Old trip", 2026, 12, 1, 2));
  TEST_ASSERT_EQUAL_STRING("1:2027-01-06:School|4:08-15:Beach day|2:2026-12-01:Old trip", c);
  TEST_ASSERT_EQUAL(1, countPictureOf("school"));
  TEST_ASSERT_EQUAL(-1, countPictureOf("dragon"));
}

static void test_countdown_list() {
  CountItem items[40];
  const int n = countdownList("Grandma 12-24|Bjorn 07-02", "1:2027-01-06:School|2:2026-12-01:Old trip", 2026, 12, 22,
                              items, 40);
  TEST_ASSERT_EQUAL(kHolidayCount + 3, n);  // the old trip is left out
  TEST_ASSERT_EQUAL_STRING("Grandma", items[0].name);
  TEST_ASSERT_EQUAL(2, items[0].sleeps);
  TEST_ASSERT_EQUAL(static_cast<int>(CountItem::Kind::Birthday), static_cast<int>(items[0].kind));
  TEST_ASSERT_EQUAL_STRING("Christmas", items[1].name);
  TEST_ASSERT_EQUAL_STRING("New Year", items[2].name);
  TEST_ASSERT_EQUAL_STRING("School", items[3].name);
  TEST_ASSERT_EQUAL(15, items[3].sleeps);
  TEST_ASSERT_EQUAL(1, items[3].what);
  for (int i = 1; i < n; ++i) TEST_ASSERT_TRUE(items[i - 1].sleeps <= items[i].sleeps);
  TEST_ASSERT_EQUAL(3, countdownList("", "", 2026, 12, 22, items, 3));
  // A short list still holds the soonest, the birthday added last included.
  TEST_ASSERT_EQUAL(2, countdownList("Grandma 12-24", "", 2026, 12, 22, items, 2));
  TEST_ASSERT_EQUAL_STRING("Grandma", items[0].name);
  TEST_ASSERT_EQUAL_STRING("Christmas", items[1].name);
}

static void test_birthday_soon() {
  char name[24];
  int sleeps = 0;
  TEST_ASSERT_TRUE(birthdaySoon("Bjorn 07-02|Grandma 12-24|Dad 12-23", 2026, 12, 22, 7, name, sizeof(name), &sleeps));
  TEST_ASSERT_EQUAL_STRING("Dad", name);
  TEST_ASSERT_EQUAL(1, sleeps);
  TEST_ASSERT_FALSE(birthdaySoon("Bjorn 07-02|Mum 12-22", 2026, 12, 22, 7, name, sizeof(name), &sleeps));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_dates);
  RUN_TEST(test_sleeps);
  RUN_TEST(test_lists);
  RUN_TEST(test_countdown_list);
  RUN_TEST(test_birthday_soon);
  return UNITY_END();
}
