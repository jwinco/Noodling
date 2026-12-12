#include <unity.h>

#include <cstring>

#include "fx/dustylife.h"

using namespace fx;

static const float kDay = 86400.0f;

static Critter hatched(float days) {
  Critter c;
  for (int i = 0; i < kCritterHatchTaps; ++i) critterTapEgg(c);
  c.age = days * kDay;
  return c;
}

void setUp() {}
void tearDown() {}

// Two weeks of new things: every trick by day 14, the games by day 6.
static void test_it_learns_over_two_weeks() {
  TEST_ASSERT_EQUAL(0, tricksKnown(0.5f * kDay));
  TEST_ASSERT_EQUAL(1, tricksKnown(1.0f * kDay));
  TEST_ASSERT_EQUAL(kTrickCount, tricksKnown(14.0f * kDay));
  TEST_ASSERT_TRUE(tricksKnown(13.9f * kDay) < kTrickCount);
  TEST_ASSERT_EQUAL(1, petGamesKnown(0.0f));
  TEST_ASSERT_EQUAL(kPetGameCount, petGamesKnown(6.0f * kDay));
  // Flying a loop needs wings: not before day 3.
  TEST_ASSERT_TRUE(trickDay(Trick::Loop) >= 3.0f);
}

static void test_milestones_come_with_age_and_party_once() {
  DustyLife life;
  Critter c = hatched(0.1f);
  lifeCheck(life, c, 20800, 12, 20);
  TEST_ASSERT_TRUE(lifeHas(life, Milestone::Hatched));
  TEST_ASSERT_FALSE(lifeHas(life, Milestone::Wings));
  TEST_ASSERT_EQUAL(static_cast<int>(Milestone::Hatched), lifeNextParty(life));
  TEST_ASSERT_EQUAL(-1, lifeNextParty(life));
  c.age = 7.5f * kDay;
  lifeCheck(life, c, 20807, 12, 25);
  TEST_ASSERT_TRUE(lifeHas(life, Milestone::Wings));
  TEST_ASSERT_TRUE(lifeHas(life, Milestone::OneWeek));
  TEST_ASSERT_TRUE(lifeHas(life, Milestone::Christmas));
  TEST_ASSERT_FALSE(lifeHas(life, Milestone::BigMoth));
  int parties = 0;
  while (lifeNextParty(life) >= 0) ++parties;
  TEST_ASSERT_EQUAL(3 + 5, parties);  // wings, week, Christmas, five tricks
  // A grown-up setting its age: everything quietly in the book.
  c.age = 15.0f * kDay;
  lifeCheck(life, c, 20815, 1, 2);
  lifeQuiet(life);
  TEST_ASSERT_EQUAL(-1, lifeNextParty(life));
  Milestone pages[kMilestoneCount];
  const int n = lifePages(life, pages, kMilestoneCount);
  TEST_ASSERT_EQUAL(static_cast<int>(Milestone::Hatched), static_cast<int>(pages[0]));
  TEST_ASSERT_EQUAL(5 + kTrickCount, n);  // hatched, wings, week, Christmas, big moth, tricks
  char text[48];
  milestoneText(trickMilestone(Trick::Rainbow), text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("I learned to make a rainbow!", text);
}

static void test_a_surprise_a_day() {
  DustyLife life;
  Critter c = hatched(0.5f);
  TEST_ASSERT_FALSE(surpriseReady(life, c, 20800));  // not on its first day
  c.age = 1.5f * kDay;
  TEST_ASSERT_TRUE(surpriseReady(life, c, 20800));
  const int s = surpriseOpen(life, c, 20800, 12, 20);
  TEST_ASSERT_TRUE(s >= 0 && s < kSurpriseCount);
  TEST_ASSERT_TRUE(std::strlen(surpriseText(s)) > 0);
  TEST_ASSERT_FALSE(surpriseReady(life, c, 20800));
  TEST_ASSERT_TRUE(surpriseReady(life, c, 20801));
  TEST_ASSERT_EQUAL(kChristmasSurprise, surpriseOpen(life, c, 20805, 12, 25));
  TEST_ASSERT_TRUE(lifeHas(life, Milestone::FirstSurprise));
  // With no clock, its age in days stands in for the date.
  TEST_ASSERT_EQUAL(1000001, lifeToday(c, false, 0));
  TEST_ASSERT_EQUAL(20800, lifeToday(c, true, 20800LL * 86400 + 5));
}

static void test_it_saves_and_loads() {
  DustyLife life;
  Critter c = hatched(5.0f);
  lifeCheck(life, c, 20805, 12, 20);
  surpriseOpen(life, c, 20805, 12, 20);
  lifeNextParty(life);
  char line[400];
  lifeEncode(life, line, sizeof(line));
  DustyLife back;
  TEST_ASSERT_TRUE(lifeDecode(line, back));
  TEST_ASSERT_EQUAL_UINT32(life.reached, back.reached);
  TEST_ASSERT_EQUAL_UINT32(life.celebrated, back.celebrated);
  TEST_ASSERT_EQUAL(life.surpriseDay, back.surpriseDay);
  TEST_ASSERT_EQUAL(life.surprises, back.surprises);
  for (int i = 0; i < kMilestoneCount; ++i) {
    TEST_ASSERT_EQUAL(life.ageDay[i], back.ageDay[i]);
    TEST_ASSERT_EQUAL(life.date[i], back.date[i]);
  }
  TEST_ASSERT_FALSE(lifeDecode("c1,1,2", back));
}

// Set straight to 10 days old (the phone), each page keeps its own day and
// date, counted back from today.
static void test_pages_keep_their_own_day() {
  DustyLife life;
  const Critter c = hatched(10.5f);
  lifeCheck(life, c, 20000, 1, 5);
  const int dance = static_cast<int>(trickMilestone(Trick::Dance));
  TEST_ASSERT_EQUAL(7, life.ageDay[dance]);
  TEST_ASSERT_EQUAL(20000 - 3, life.date[dance]);
  TEST_ASSERT_EQUAL(0, life.ageDay[static_cast<int>(Milestone::Hatched)]);
  TEST_ASSERT_EQUAL(3, life.ageDay[static_cast<int>(Milestone::Wings)]);
  // Without a clock there are no dates, only days.
  DustyLife noClock;
  lifeCheck(noClock, c, lifeToday(c, false, 0), 0, 0);
  TEST_ASSERT_EQUAL(7, noClock.ageDay[dance]);
  TEST_ASSERT_EQUAL(-1, noClock.date[dance]);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_it_learns_over_two_weeks);
  RUN_TEST(test_milestones_come_with_age_and_party_once);
  RUN_TEST(test_a_surprise_a_day);
  RUN_TEST(test_it_saves_and_loads);
  RUN_TEST(test_pages_keep_their_own_day);
  return UNITY_END();
}
