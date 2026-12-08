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
  uint8_t packet[128];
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

static void test_new_fields_survive_the_radio() {
  fx::CrewMessage m = from("Amy", 1, 1, false);
  m.help = true;
  m.fun = 11;
  m.falls = 4;
  m.shoutTo = 77;
  m.notes = 9;
  m.note = 3;
  std::strcpy(m.meet, "Center Camp 2AM");
  m.meets = 2;
  uint8_t packet[128];
  const size_t n = fx::encodeCrew(m, packet, sizeof(packet));
  fx::CrewMessage back;
  TEST_ASSERT_TRUE(fx::decodeCrew(packet, n, &back));
  TEST_ASSERT_TRUE(back.help);
  TEST_ASSERT_FALSE(back.lost);
  TEST_ASSERT_EQUAL(11, back.fun);
  TEST_ASSERT_EQUAL(4, back.falls);
  TEST_ASSERT_EQUAL_UINT32(77, back.shoutTo);
  TEST_ASSERT_EQUAL(3, back.note);
  TEST_ASSERT_EQUAL_STRING("Center Camp 2AM", back.meet);
  TEST_ASSERT_EQUAL(2, back.meets);
}

// Amy's watch says what mine sends, as if over the radio.
static void relay(fx::Crew& sender, const char* name, fx::Crew& receiver, const uint8_t senderId[6]) {
  uint8_t packet[128];
  const size_t n = fx::encodeCrew(sender.message(name), packet, sizeof(packet));
  fx::CrewMessage m;
  TEST_ASSERT_TRUE(fx::decodeCrew(packet, n, &m));
  receiver.hear(senderId, -60, m);
}

static void test_events_reach_the_right_watch() {
  fx::Crew amy, ben, me;
  amy.reset(kAmy, "B14", 0);
  ben.reset(kBen, "B14", 0);
  me.reset(kMe, "B14", 0);
  relay(me, "Me", amy, kMe);  // they meet
  relay(me, "Me", ben, kMe);
  relay(amy, "Amy", me, kAmy);
  relay(ben, "Ben", me, kBen);
  fx::CrewEvent e;
  TEST_ASSERT_FALSE(amy.nextEvent(&e));

  me.fell();
  me.shout(0);           // only Amy should strobe
  me.sendNote(1, 2);     // "You OK?" to Ben only
  me.setMeet("The Man");
  me.setHelp(true);
  relay(me, "Me", amy, kMe);
  relay(me, "Me", ben, kMe);

  TEST_ASSERT_TRUE(amy.nextEvent(&e));
  TEST_ASSERT_EQUAL(fx::CrewEvent::Kind::Fell, e.kind);
  TEST_ASSERT_EQUAL_STRING("Me", e.name);
  TEST_ASSERT_TRUE(amy.nextEvent(&e));
  TEST_ASSERT_EQUAL(fx::CrewEvent::Kind::Shout, e.kind);
  TEST_ASSERT_TRUE(amy.nextEvent(&e));
  TEST_ASSERT_EQUAL(fx::CrewEvent::Kind::Meet, e.kind);
  TEST_ASSERT_EQUAL_STRING("The Man", e.text);
  TEST_ASSERT_TRUE(amy.nextEvent(&e));
  TEST_ASSERT_EQUAL(fx::CrewEvent::Kind::Help, e.kind);
  TEST_ASSERT_FALSE(amy.nextEvent(&e));

  TEST_ASSERT_TRUE(ben.nextEvent(&e));  // fell
  TEST_ASSERT_TRUE(ben.nextEvent(&e));
  TEST_ASSERT_EQUAL(fx::CrewEvent::Kind::Note, e.kind);
  TEST_ASSERT_EQUAL_STRING("You OK?", e.text);

  // Hearing the same message again says nothing new.
  relay(me, "Me", amy, kMe);
  TEST_ASSERT_FALSE(amy.nextEvent(&e));
  me.setHelp(false);
  relay(me, "Me", amy, kMe);
  TEST_ASSERT_TRUE(amy.nextEvent(&e));
  TEST_ASSERT_EQUAL(fx::CrewEvent::Kind::HelpOver, e.kind);
}

static void test_help_is_news_even_to_a_new_friend() {
  fx::Crew me;
  me.reset(kMe, "B14", 0);
  fx::CrewMessage m = from("Amy", 0, 0, false);
  m.help = true;
  m.falls = 3;  // an old fall is not
  me.hear(kAmy, -60, m);
  fx::CrewEvent e;
  TEST_ASSERT_TRUE(me.nextEvent(&e));
  TEST_ASSERT_EQUAL(fx::CrewEvent::Kind::Help, e.kind);
  TEST_ASSERT_FALSE(me.nextEvent(&e));
}

static void test_a_cue_reaches_the_crew_with_its_age() {
  fx::Crew me;
  me.reset(kMe, "B14", 0);
  fx::CrewMessage m = from("Amy", 3, 0, false);
  me.hear(kAmy, -60, m);  // met: old cues are not news
  fx::CrewEvent e;
  while (me.nextEvent(&e)) {}
  fx::Crew amy;
  amy.reset(kAmy, "B14", 0);
  amy.startCue(3, 0);
  amy.update(1.2f);  // this packet went a second after the cue
  m = amy.message("Amy");
  TEST_ASSERT_EQUAL(1200, m.cueAgeMs);
  uint8_t packet[128];
  fx::CrewMessage back;
  TEST_ASSERT_TRUE(fx::decodeCrew(packet, fx::encodeCrew(m, packet, sizeof(packet)), &back));
  me.hear(kAmy, -60, back);
  TEST_ASSERT_TRUE(me.nextEvent(&e));
  TEST_ASSERT_TRUE(e.kind == fx::CrewEvent::Kind::Cue);
  TEST_ASSERT_EQUAL(3, e.cue);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.2f, e.cueAge);
  // Heard again a second later: the same cue, not a new one.
  me.hear(kAmy, -60, back);
  TEST_ASSERT_FALSE(me.nextEvent(&e));
}

static void test_rank_and_who_is_showing_what() {
  fx::Crew me;
  me.reset(kMe, "B14", 0);
  TEST_ASSERT_EQUAL(0, me.rank());
  TEST_ASSERT_EQUAL(1, me.size());
  me.hear(kAmy, -60, from("Amy", 49, 0, false));
  me.hear(kBen, -60, from("Ben", 49, 0, false));
  TEST_ASSERT_EQUAL(3, me.size());
  TEST_ASSERT_EQUAL(2, me.showing(49));
  TEST_ASSERT_EQUAL(0, me.showing(5));
  // Every watch works out a different place in the same order.
  fx::Crew amy, ben;
  amy.reset(kAmy, "B14", 0);
  ben.reset(kBen, "B14", 0);
  amy.hear(kMe, -60, from("Me", 0, 0, false));
  amy.hear(kBen, -60, from("Ben", 0, 0, false));
  ben.hear(kMe, -60, from("Me", 0, 0, false));
  ben.hear(kAmy, -60, from("Amy", 0, 0, false));
  const int ranks = (1 << me.rank()) | (1 << amy.rank()) | (1 << ben.rank());
  TEST_ASSERT_EQUAL(7, ranks);
}

// Sends what `from` says to `to`, through the radio's bytes.
static void deliver(const fx::Crew& from, const uint8_t fromId[6], fx::Crew& to, const char* name) {
  uint8_t packet[160];
  fx::CrewMessage back;
  const size_t n = fx::encodeCrew(from.message(name), packet, sizeof(packet));
  TEST_ASSERT_TRUE(fx::decodeCrew(packet, n, &back));
  to.hear(fromId, -60, back);
}

static void test_the_potato_goes_round_and_burns() {
  fx::Crew me, amy;
  me.reset(kMe, "B14", 0);
  amy.reset(kAmy, "B14", 0);
  deliver(amy, kAmy, me, "Amy");
  deliver(me, kMe, amy, "Me");
  me.startPotato(0);  // 15 seconds
  TEST_ASSERT_TRUE(me.holding());
  TEST_ASSERT_EQUAL_STRING("You", me.potatoHolder());
  deliver(me, kMe, amy, "Me");
  TEST_ASSERT_EQUAL_STRING("Me", amy.potatoHolder());
  TEST_ASSERT_FALSE(amy.throwPotato(1));  // not hers to throw
  TEST_ASSERT_TRUE(me.throwPotato(7));
  deliver(me, kMe, amy, "Me");
  TEST_ASSERT_TRUE(amy.holding());
  for (int i = 0; i < 200; ++i) {
    amy.update(0.1f);
    me.update(0.1f);
  }
  TEST_ASSERT_FALSE(amy.potato().playing());
  TEST_ASSERT_TRUE(amy.holding() == false && amy.potato().holder == fx::idHash(kAmy));
}

static void test_a_leader_is_seen() {
  fx::Crew me, amy;
  me.reset(kMe, "B14", 0);
  amy.reset(kAmy, "B14", 0);
  deliver(amy, kAmy, me, "Amy");
  TEST_ASSERT_EQUAL(-1, me.leader());
  amy.setLeading(true);
  amy.setMood(120);
  amy.setBpm(128);
  amy.setPhase(0.5f);
  deliver(amy, kAmy, me, "Amy");
  TEST_ASSERT_EQUAL(0, me.leader());
  TEST_ASSERT_EQUAL(1, me.member(0).leads);
  TEST_ASSERT_EQUAL(120, me.member(0).mood);
  TEST_ASSERT_EQUAL(128, me.member(0).bpm);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.5f, me.member(0).phase);
  amy.setLeading(false);
  deliver(amy, kAmy, me, "Amy");
  TEST_ASSERT_EQUAL(-1, me.leader());
}

// Following the leader changes what a watch shows without counting as a
// change of its own: the crew hears the pattern, and sync does not take it up.
static void test_what_is_showing_is_told() {
  fx::Crew me, amy;
  me.reset(kMe, "B14", 3);
  amy.reset(kAmy, "B14", 3);
  amy.setSync(true);
  me.setSync(true);
  me.setShowing(9);
  deliver(me, kMe, amy, "Me");
  TEST_ASSERT_EQUAL(9, amy.member(0).pattern);
  uint16_t follow = 0;
  TEST_ASSERT_FALSE(amy.followPattern(&follow));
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
  RUN_TEST(test_new_fields_survive_the_radio);
  RUN_TEST(test_events_reach_the_right_watch);
  RUN_TEST(test_help_is_news_even_to_a_new_friend);
  RUN_TEST(test_a_cue_reaches_the_crew_with_its_age);
  RUN_TEST(test_rank_and_who_is_showing_what);
  RUN_TEST(test_the_potato_goes_round_and_burns);
  RUN_TEST(test_a_leader_is_seen);
  RUN_TEST(test_what_is_showing_is_told);
  return UNITY_END();
}
