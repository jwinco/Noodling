#include <unity.h>

#include <cstring>

#include "fx/petlink.h"

using namespace fx;

void setUp() {}
void tearDown() {}

static const uint8_t kA[6] = {2, 0, 0, 0, 0, 1};
static const uint8_t kB[6] = {2, 0, 0, 0, 0, 2};

struct Pair {
  PetLink a, b;
  bool aOn = true, bOn = true;
  int rssi = -50;
  bool radio = true;
  Pair() {
    a.reset(kA, crewHash("B14"));
    b.reset(kB, crewHash("B14"));
  }
  // `seconds` of both watches running, beacons swapped every 0.1 s.
  void run(float seconds) {
    for (float t = 0.0f; t < seconds; t += 0.1f) {
      a.update(0.1f, aOn);
      b.update(0.1f, bOn);
      if (!radio) continue;
      const PetBeacon ba = a.beacon("Bjorn", 2, 0, a.me.asleep);
      const PetBeacon bb = b.beacon("Artemis", 2, 0, b.me.asleep);
      b.hear(kA, rssi, ba);
      a.hear(kB, rssi, bb);
    }
  }
};

static void test_beacon_round_trip() {
  PetBeacon b;
  b.family = 77;
  std::strcpy(b.owner, "Artemis");
  b.stage = 2;
  b.hue = 200;
  b.onPet = true;
  b.visitTo = 1234567;
  b.visits = 3;
  b.care[2] = 9;
  b.bumps = 5;
  b.bumpAgeMs = 400;
  b.hearts = 4;
  b.plays = 300;
  b.play = 2;
  uint8_t data[kCrewPacketMax];
  const size_t n = encodePet(b, data, sizeof(data));
  TEST_ASSERT_EQUAL(kPetBeaconSize, n);
  PetBeacon r;
  TEST_ASSERT_TRUE(decodePet(data, n, &r));
  TEST_ASSERT_EQUAL_STRING("Artemis", r.owner);
  TEST_ASSERT_EQUAL(1234567u, r.visitTo);
  TEST_ASSERT_EQUAL(9, r.care[2]);
  TEST_ASSERT_EQUAL(400, r.bumpAgeMs);
  TEST_ASSERT_TRUE(r.onPet);
  TEST_ASSERT_EQUAL(300, r.plays);
  TEST_ASSERT_EQUAL(2, r.play);
  // A crew message is not a pet beacon.
  CrewMessage m;
  const size_t c = encodeCrew(m, data, sizeof(data));
  TEST_ASSERT_FALSE(decodePet(data, c, &r));
}

static void test_friend_shows_only_when_close_and_on_pet() {
  Pair p;
  p.rssi = -90;
  p.run(1.0f);
  TEST_ASSERT_FALSE(p.a.friendHere());  // too far
  p.rssi = -60;
  p.run(2.0f);
  TEST_ASSERT_TRUE(p.a.friendHere());
  p.bOn = false;
  p.run(0.5f);
  TEST_ASSERT_FALSE(p.a.friendHere());  // not on its pet screen
  p.bOn = true;
  p.radio = false;
  p.run(5.0f);
  TEST_ASSERT_FALSE(p.a.friendHere());  // gone quiet
}

static void test_a_visit_flies_over_and_home_again() {
  Pair p;
  p.run(1.0f);
  TEST_ASSERT_TRUE(p.a.visit());
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Leaving), static_cast<int>(p.a.mine()));
  p.run(0.3f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Guest::Arriving), static_cast<int>(p.b.guest()));
  p.run(2.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Away), static_cast<int>(p.a.mine()));
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Guest::Here), static_cast<int>(p.b.guest()));
  TEST_ASSERT_EQUAL_STRING("Bjorn", p.b.guestInfo().owner);
  TEST_ASSERT_FALSE(p.a.visit());  // already out
  // The host feeds the guest; the guest's own watch hears it.
  p.b.careForGuest(0);
  p.run(0.3f);
  int kind = -1;
  TEST_ASSERT_TRUE(p.a.caredFor(&kind));
  TEST_ASSERT_EQUAL(0, kind);
  TEST_ASSERT_FALSE(p.a.caredFor(&kind));
  // Long enough for a heart, then called home.
  p.run(20.0f);
  p.a.callHome();
  p.run(0.3f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Guest::Leaving), static_cast<int>(p.b.guest()));
  p.run(2.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Home), static_cast<int>(p.a.mine()));
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Guest::None), static_cast<int>(p.b.guest()));
  TEST_ASSERT_EQUAL(1, p.a.hearts());
  TEST_ASSERT_EQUAL(1, p.b.hearts());
  TEST_ASSERT_TRUE(p.a.heartsChanged());
}

static void test_visit_ends_by_itself() {
  Pair p;
  p.run(1.0f);
  p.a.visit();
  p.run(PetLink::kFly + PetLink::kVisitFor + 0.5f);
  TEST_ASSERT_TRUE(p.a.mine() == PetLink::Mine::Returning || p.a.mine() == PetLink::Mine::Home);
  p.run(2.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Guest::None), static_cast<int>(p.b.guest()));
}

// Never stranded: out of range, the pet comes home and the guest leaves.
static void test_losing_each_other_ends_the_visit() {
  Pair p;
  p.run(1.0f);
  p.a.visit();
  p.run(3.0f);
  p.radio = false;
  p.run(PetLink::kLostAfter + PetLink::kFly + 0.5f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Home), static_cast<int>(p.a.mine()));
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Guest::None), static_cast<int>(p.b.guest()));
}

// The friend's watch went quiet just as the pet set off: it comes back.
static void test_nobody_home() {
  Pair p;
  p.run(1.0f);
  p.a.visit();
  p.radio = false;
  p.run(PetLink::kAckWait + 0.2f);
  TEST_ASSERT_TRUE(p.a.nobodyHome());
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Returning), static_cast<int>(p.a.mine()));
}

static void test_bump_sends_the_one_whose_turn_it_is_then_brings_it_home() {
  Pair p;
  p.run(1.0f);
  p.a.bump();
  p.run(0.4f);
  p.b.bump();
  p.run(0.5f);
  // Neither has visited: the lower id goes, and only one.
  const bool aGoes = idHash(kA) < idHash(kB);
  PetLink& goer = aGoes ? p.a : p.b;
  PetLink& host = aGoes ? p.b : p.a;
  TEST_ASSERT_TRUE(goer.mine() != PetLink::Mine::Home);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Home), static_cast<int>(host.mine()));
  TEST_ASSERT_TRUE(goer.bumped());
  p.run(3.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Guest::Here), static_cast<int>(host.guest()));
  // Bump again: the visitor comes home.
  p.a.bump();
  p.b.bump();
  p.run(3.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Home), static_cast<int>(goer.mine()));
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Guest::None), static_cast<int>(host.guest()));
  // Next bump, the other one's turn.
  p.run(1.0f);
  p.a.bump();
  p.b.bump();
  p.run(0.5f);
  TEST_ASSERT_TRUE(host.mine() != PetLink::Mine::Home);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Home), static_cast<int>(goer.mine()));
}

// The second watch to match may already hear the first one's pet setting
// off: still only one pet goes, whichever way round the bumps come.
static void test_a_bump_never_sends_both() {
  for (int order = 0; order < 2; ++order) {
    Pair p;
    p.run(1.0f);
    (order == 0 ? p.b : p.a).bump();
    p.run(0.4f);
    (order == 0 ? p.a : p.b).bump();
    p.run(3.0f);
    const int out = (p.a.mine() != PetLink::Mine::Home ? 1 : 0) + (p.b.mine() != PetLink::Mine::Home ? 1 : 0);
    TEST_ASSERT_EQUAL(1, out);
  }
}

static void test_bumps_far_apart_in_time_do_nothing() {
  Pair p;
  p.run(1.0f);
  p.a.bump();
  p.run(2.5f);
  p.b.bump();
  p.run(1.0f);
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Home), static_cast<int>(p.a.mine()));
  TEST_ASSERT_EQUAL(static_cast<int>(PetLink::Mine::Home), static_cast<int>(p.b.mine()));
}

static void test_stickers_arrive_once_and_only_new_ones() {
  Pair p;
  p.run(1.0f);
  int which = -1;
  TEST_ASSERT_FALSE(p.b.stickerArrived(&which));
  TEST_ASSERT_TRUE(p.a.sendSticker(2));
  p.run(0.3f);
  TEST_ASSERT_TRUE(p.b.stickerArrived(&which));
  TEST_ASSERT_EQUAL(2, which);
  p.run(1.0f);
  TEST_ASSERT_FALSE(p.b.stickerArrived(&which));
}

// Update 17: games together, from either watch, only during a visit.
static void test_play_together_both_ways_only_during_a_visit() {
  Pair p;
  p.run(1.0f);
  int kind = -1;
  TEST_ASSERT_FALSE(p.a.playTogether(1));  // no visit yet
  TEST_ASSERT_TRUE(p.a.visit());
  p.run(3.0f);
  TEST_ASSERT_TRUE(p.a.visitOn());  // a's pet is over at b's
  TEST_ASSERT_TRUE(p.b.visitOn());  // b has it
  TEST_ASSERT_FALSE(p.b.togetherStarted(&kind));
  // The away watch starts one: the host hears it once.
  TEST_ASSERT_TRUE(p.a.playTogether(0));
  p.run(0.3f);
  TEST_ASSERT_TRUE(p.b.togetherStarted(&kind));
  TEST_ASSERT_EQUAL(0, kind);
  TEST_ASSERT_FALSE(p.b.togetherStarted(&kind));
  // The host starts one: the away watch hears it.
  TEST_ASSERT_TRUE(p.b.playTogether(3));
  p.run(0.3f);
  TEST_ASSERT_TRUE(p.a.togetherStarted(&kind));
  TEST_ASSERT_EQUAL(3, kind);
  TEST_ASSERT_FALSE(p.a.playTogether(7));  // not a game
  // Home again: no more games.
  p.a.callHome();
  p.run(3.0f);
  TEST_ASSERT_FALSE(p.a.visitOn());
  TEST_ASSERT_FALSE(p.b.playTogether(2));
}

static void test_other_families_are_ignored() {
  PetLink a;
  a.reset(kA, crewHash("B14"));
  PetLink c;
  c.reset(kB, crewHash("SMITH"));
  for (int i = 0; i < 10; ++i) {
    a.update(0.1f, true);
    c.update(0.1f, true);
    a.hear(kB, -40, c.beacon("X", 2, 0, false));
  }
  TEST_ASSERT_FALSE(a.friendHere());
}

// Update 9: goodnight together.
static void test_goodnight_together() {
  Pair p;
  p.run(1.0f);
  TEST_ASSERT_FALSE(p.b.friendFellAsleep());
  p.a.me.asleep = true;
  p.run(0.3f);
  TEST_ASSERT_TRUE(p.b.friendFellAsleep());
  TEST_ASSERT_FALSE(p.b.friendFellAsleep());  // once
  p.run(2.0f);
  TEST_ASSERT_FALSE(p.b.friendFellAsleep());
  // Not when the other watch isn't showing its pet.
  p.a.me.asleep = false;
  p.run(0.3f);
  p.bOn = false;
  p.a.me.asleep = true;
  p.run(0.3f);
  TEST_ASSERT_FALSE(p.b.friendFellAsleep());
}

static void test_dance_follows_the_lower_id() {
  Pair p;
  p.a.me.dancing = p.b.me.dancing = true;
  p.a.me.dancePhase = 0.25f;
  p.b.me.dancePhase = 0.75f;
  p.run(1.0f);
  float ph = -1.0f;
  const bool aLeads = idHash(kA) < idHash(kB);
  PetLink& follower = aLeads ? p.b : p.a;
  PetLink& leader = aLeads ? p.a : p.b;
  TEST_ASSERT_FALSE(leader.danceLead(&ph));
  TEST_ASSERT_TRUE(follower.danceLead(&ph));
  TEST_ASSERT_FLOAT_WITHIN(0.05f, aLeads ? 0.25f : 0.75f, ph);
  // Not when only one dances.
  leader.me.dancing = false;
  p.run(0.5f);
  TEST_ASSERT_FALSE(follower.danceLead(&ph));
}

static void test_sheep_follow_whoever_counted_more() {
  Pair p;
  p.a.me.onSheep = p.b.me.onSheep = true;
  p.a.me.sheep = 7;
  p.a.me.sheepPhase = 0.5f;
  p.a.me.sheepSettle = 0.4f;
  p.b.me.sheep = 2;
  p.run(1.0f);
  uint16_t n = 0;
  float ph = 0.0f, settle = 0.0f;
  TEST_ASSERT_FALSE(p.a.sheepLead(&n, &ph, &settle));
  TEST_ASSERT_TRUE(p.b.sheepLead(&n, &ph, &settle));
  TEST_ASSERT_EQUAL(7, n);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.5f, ph);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.4f, settle);
  // Sheep work across the house: no need to be close.
  p.rssi = -88;
  p.run(1.0f);
  TEST_ASSERT_TRUE(p.b.sheepLead(&n, &ph, &settle));
  p.a.me.onSheep = false;
  p.run(0.5f);
  TEST_ASSERT_FALSE(p.b.sheepLead(&n, &ph, &settle));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_beacon_round_trip);
  RUN_TEST(test_friend_shows_only_when_close_and_on_pet);
  RUN_TEST(test_a_visit_flies_over_and_home_again);
  RUN_TEST(test_visit_ends_by_itself);
  RUN_TEST(test_losing_each_other_ends_the_visit);
  RUN_TEST(test_nobody_home);
  RUN_TEST(test_bump_sends_the_one_whose_turn_it_is_then_brings_it_home);
  RUN_TEST(test_a_bump_never_sends_both);
  RUN_TEST(test_bumps_far_apart_in_time_do_nothing);
  RUN_TEST(test_stickers_arrive_once_and_only_new_ones);
  RUN_TEST(test_play_together_both_ways_only_during_a_visit);
  RUN_TEST(test_other_families_are_ignored);
  RUN_TEST(test_goodnight_together);
  RUN_TEST(test_dance_follows_the_lower_id);
  RUN_TEST(test_sheep_follow_whoever_counted_more);
  return UNITY_END();
}
