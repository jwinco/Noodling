#include <unity.h>
#include <initializer_list>

#include "../../src/patterns/gpt/PucklingMotion.h"

using gpt::PucklingMotion;
using Stage = PucklingMotion::Stage;

void setUp() {}
void tearDown() {}

namespace {

int advance(PucklingMotion& pet, int frames, bool touched, bool music = false) {
  int milestones = 0;
  for (int frame = 0; frame < frames; ++frame) {
    if (pet.update(.02f, touched, {200.f, -30.f}, 0.f, music && frame % 25 == 0,
                   music ? .9f : 0.f, false)) ++milestones;
  }
  return milestones;
}

void invalidSavesStartWithEgg() {
  PucklingMotion pet;
  for (const int invalid : {-1, 0, 1, 0xff, 0x104, 0x203}) {
    pet.begin(invalid, 0);
    TEST_ASSERT_EQUAL_INT(static_cast<int>(Stage::Egg), static_cast<int>(pet.stage));
  }
}

void pettingAdvancesAndOnlyMilestonesSave() {
  PucklingMotion pet;
  pet.begin(0, 123);
  TEST_ASSERT_EQUAL_INT(0, advance(pet, 125, true));
  TEST_ASSERT_EQUAL_INT(1, advance(pet, 30, true));
  TEST_ASSERT_EQUAL_INT(static_cast<int>(Stage::Hatchling), static_cast<int>(pet.stage));
  TEST_ASSERT_EQUAL_INT(1, advance(pet, 1260, true));
  TEST_ASSERT_EQUAL_INT(static_cast<int>(Stage::Companion), static_cast<int>(pet.stage));
  TEST_ASSERT_EQUAL_INT(1, advance(pet, 5010, true));
  TEST_ASSERT_EQUAL_INT(static_cast<int>(Stage::Evolved), static_cast<int>(pet.stage));
  TEST_ASSERT_EQUAL_INT(0, advance(pet, 6000, true));

  PucklingMotion restored;
  restored.begin(pet.saveValue(), 456);
  TEST_ASSERT_EQUAL_INT(static_cast<int>(Stage::Evolved), static_cast<int>(restored.stage));
  TEST_ASSERT_EQUAL_FLOAT(0.f, restored.stageAge());
}

void silenceSleepsAndTouchWakes() {
  PucklingMotion pet;
  pet.begin(PucklingMotion::kSaveVersion + 2, 123);
  TEST_ASSERT_EQUAL_INT(0, advance(pet, 2000, false));
  TEST_ASSERT_TRUE(pet.doze > .95f);
  TEST_ASSERT_TRUE(pet.lids > .95f);
  TEST_ASSERT_EQUAL_INT(0, advance(pet, 50, true));
  TEST_ASSERT_TRUE(pet.doze < .05f);
  TEST_ASSERT_TRUE(pet.affection > .95f);
  TEST_ASSERT_TRUE(pet.gaze.x > 0.f);
}

void musicChangesPoseWithoutChangingTravel() {
  PucklingMotion quiet;
  PucklingMotion music;
  quiet.begin(PucklingMotion::kSaveVersion + 2, 123);
  music.begin(PucklingMotion::kSaveVersion + 2, 123);
  advance(quiet, 500, false);
  advance(music, 500, false, true);
  TEST_ASSERT_EQUAL_FLOAT(quiet.wander.p.x, music.wander.p.x);
  TEST_ASSERT_EQUAL_FLOAT(quiet.wander.p.y, music.wander.p.y);
  TEST_ASSERT_EQUAL_FLOAT(0.f, quiet.dance);
  TEST_ASSERT_TRUE(music.dance > .95f);
  TEST_ASSERT_TRUE(music.wander.p.length() <= 68.f);
}

}  // namespace

int main() {
  UNITY_BEGIN();
  RUN_TEST(invalidSavesStartWithEgg);
  RUN_TEST(pettingAdvancesAndOnlyMilestonesSave);
  RUN_TEST(silenceSleepsAndTouchWakes);
  RUN_TEST(musicChangesPoseWithoutChangingTravel);
  return UNITY_END();
}
