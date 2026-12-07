#include <unity.h>

#include <cstring>

#include "fx/crew.h"

namespace {
const uint8_t kMe[6] = {1, 1, 1, 1, 1, 1};
const uint8_t kAmy[6] = {2, 2, 2, 2, 2, 2};
const uint8_t kBen[6] = {3, 3, 3, 3, 3, 3};

fx::CrewMessage from(const char* name, uint16_t pattern, uint32_t change, bool sync, const char* code = "B14") {
  fx::CrewMessage m;
  m.crew = fx::crewHash(code);
  std::strcpy(m.name, name);
  m.pattern = pattern;
  m.change = change;
  m.sync = sync;
  return m;
}
}  // namespace

void setUp() {}
void tearDown() {}

static void test_a_message_survives_the_radio() {
  fx::CrewMessage m = from("Molly", 27, 5, true);
  m.calls = 3;
  uint8_t packet[64];
  const size_t n = fx::encodeCrew(m, packet, sizeof(packet));
  TEST_ASSERT_EQUAL(fx::kCrewMessageSize, n);
  fx::CrewMessage back;
  TEST_ASSERT_TRUE(fx::decodeCrew(packet, n, &back));
  TEST_ASSERT_EQUAL_UINT32(m.crew, back.crew);
  TEST_ASSERT_EQUAL_STRING("Molly", back.name);
  TEST_ASSERT_EQUAL(27, back.pattern);
  TEST_ASSERT_EQUAL_UINT32(5, back.change);
  TEST_ASSERT_TRUE(back.sync);
  TEST_ASSERT_EQUAL_UINT32(3, back.calls);
}

static void test_other_packets_are_ignored() {
  uint8_t junk[40] = {'X', 'Y', 1};
  fx::CrewMessage m;
  TEST_ASSERT_FALSE(fx::decodeCrew(junk, sizeof(junk), &m));
  TEST_ASSERT_FALSE(fx::decodeCrew(junk, 3, &m));
}

static void test_crew_codes_ignore_case() {
  TEST_ASSERT_EQUAL_UINT32(fx::crewHash("b14"), fx::crewHash("B14"));
  TEST_ASSERT_NOT_EQUAL(fx::crewHash("B14"), fx::crewHash("B15"));
}

static void test_members_are_listed_and_forgotten() {
  fx::Crew crew;
  crew.reset(kMe, "B14", 0);
  TEST_ASSERT_TRUE(crew.hear(kAmy, -60, from("Amy", 0, 0, false)));
  TEST_ASSERT_FALSE(crew.hear(kBen, -60, from("Ben", 0, 0, false, "OTHER")));
  TEST_ASSERT_FALSE(crew.hear(kMe, -30, from("Me", 0, 0, false)));
  TEST_ASSERT_EQUAL(1, crew.count());
  TEST_ASSERT_EQUAL_STRING("Amy", crew.member(0).name);
  crew.update(fx::Crew::kForgetAfter + 1.0f);
  TEST_ASSERT_EQUAL(0, crew.count());
}

static void test_closeness_follows_signal() {
  TEST_ASSERT_EQUAL(fx::Closeness::RightHere, fx::closenessOf(-45.0f));
  TEST_ASSERT_EQUAL(fx::Closeness::Close, fx::closenessOf(-65.0f));
  TEST_ASSERT_EQUAL(fx::Closeness::Nearby, fx::closenessOf(-80.0f));
  TEST_ASSERT_EQUAL(fx::Closeness::Far, fx::closenessOf(-95.0f));
}

static void test_sync_follows_a_newer_change() {
  fx::Crew crew;
  crew.reset(kMe, "B14", 3);
  crew.setSync(true);
  uint16_t p = 0;
  crew.hear(kAmy, -60, from("Amy", 12, 4, true));
  TEST_ASSERT_TRUE(crew.followPattern(&p));
  TEST_ASSERT_EQUAL(12, p);
  TEST_ASSERT_FALSE(crew.followPattern(&p));  // once only
  crew.hear(kAmy, -60, from("Amy", 12, 4, true));
  TEST_ASSERT_FALSE(crew.followPattern(&p));  // nothing new
  // An older change does not win.
  crew.hear(kBen, -60, from("Ben", 7, 2, true));
  TEST_ASSERT_FALSE(crew.followPattern(&p));
  // My own change goes past what I have seen.
  crew.changedPattern(20);
  TEST_ASSERT_EQUAL_UINT32(5, crew.message("Me").change);
  TEST_ASSERT_EQUAL(20, crew.message("Me").pattern);
}

static void test_no_following_without_sync_on_both() {
  fx::Crew crew;
  crew.reset(kMe, "B14", 3);
  uint16_t p = 0;
  crew.hear(kAmy, -60, from("Amy", 12, 4, true));
  TEST_ASSERT_FALSE(crew.followPattern(&p));
  crew.setSync(true);
  crew.hear(kAmy, -60, from("Amy", 13, 5, false));
  TEST_ASSERT_FALSE(crew.followPattern(&p));
}

static void test_ties_go_to_the_higher_id() {
  fx::Crew crew;
  crew.reset(kMe, "B14", 3);
  crew.setSync(true);
  crew.changedPattern(4);  // change 1, mine
  uint16_t p = 0;
  crew.hear(kAmy, -60, from("Amy", 9, 1, true));  // change 1, Amy's id is higher
  TEST_ASSERT_TRUE(crew.followPattern(&p));
  TEST_ASSERT_EQUAL(9, p);
}

static void test_a_call_is_reported_once() {
  fx::Crew crew;
  crew.reset(kMe, "B14", 0);
  fx::CrewMessage m = from("Amy", 0, 0, false);
  m.calls = 2;  // calls before we met are not news
  crew.hear(kAmy, -60, m);
  TEST_ASSERT_NULL(crew.newCall());
  m.calls = 3;
  crew.hear(kAmy, -60, m);
  TEST_ASSERT_EQUAL_STRING("Amy", crew.newCall());
  TEST_ASSERT_NULL(crew.newCall());
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_a_message_survives_the_radio);
  RUN_TEST(test_other_packets_are_ignored);
  RUN_TEST(test_crew_codes_ignore_case);
  RUN_TEST(test_members_are_listed_and_forgotten);
  RUN_TEST(test_closeness_follows_signal);
  RUN_TEST(test_sync_follows_a_newer_change);
  RUN_TEST(test_no_following_without_sync_on_both);
  RUN_TEST(test_ties_go_to_the_higher_id);
  RUN_TEST(test_a_call_is_reported_once);
  return UNITY_END();
}
