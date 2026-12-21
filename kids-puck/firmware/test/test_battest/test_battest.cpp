#include <unity.h>

#include <cstring>

#include "fx/battest.h"

using namespace fx;

void setUp() {}
void tearDown() {}

// Runs one whole stage with a battery falling `mvPerHour` from `mv0`, with a
// wobble on every reading, and the percent falling `pctPerHour` from `pct0`.
static void runStage(BatteryTest& t, float mvPerHour, float pctPerHour, float mv0 = 4000, float pct0 = 80) {
  const int stage = t.stage();
  float s = 0;
  int k = 0;
  while (t.stage() == stage) {
    s += 0.05f;
    const int wobble = (k++ % 3 - 1) * 6;
    const int mv = static_cast<int>(mv0 - mvPerHour * s / 3600.0f) + wobble;
    const int pct = static_cast<int>(pct0 - pctPerHour * s / 3600.0f);
    t.update(0.05f, mv, pct, false);
  }
}

void test_rates_by_stage() {
  BatteryTest t;
  t.start();
  TEST_ASSERT_TRUE(t.running());
  runStage(t, 120, 15);
  runStage(t, 60, 7.5f);
  runStage(t, 240, 30);
  runStage(t, 180, 22);
  runStage(t, 90, 11);
  TEST_ASSERT_TRUE(t.finished());
  TEST_ASSERT_EQUAL(5, t.doneCount());
  TEST_ASSERT_FLOAT_WITHIN(4.0f, 120.0f, t.result(0).mvPerHour);
  TEST_ASSERT_FLOAT_WITHIN(4.0f, 60.0f, t.result(1).mvPerHour);
  TEST_ASSERT_FLOAT_WITHIN(4.0f, 240.0f, t.result(2).mvPerHour);
  TEST_ASSERT_FLOAT_WITHIN(1.5f, 30.0f, t.result(2).pctPerHour);
  TEST_ASSERT_FLOAT_WITHIN(0.3f, 18.0f, t.result(0).minutes);
  // About 100/30 hours on a charge doing only the bright screen.
  TEST_ASSERT_FLOAT_WITHIN(0.3f, 3.33f, t.result(2).hoursPerCharge());
}

// Plugging in starts the stage again; nothing is counted while charging.
void test_charging_restarts_the_stage() {
  BatteryTest t;
  t.start();
  for (int i = 0; i < 600; ++i) t.update(1.0f, 4000, 80, false);
  TEST_ASSERT_EQUAL(0, t.stage());
  TEST_ASSERT_FLOAT_WITHIN(1.0f, 600.0f, t.stageSeconds());
  t.update(1.0f, 4100, 81, true);
  TEST_ASSERT_TRUE(t.waitingToUnplug());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, t.stageSeconds());
  for (int i = 0; i < 100; ++i) t.update(1.0f, 4100, 81, true);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, t.stageSeconds());
  t.update(1.0f, 4100, 81, false);
  TEST_ASSERT_FALSE(t.waitingToUnplug());
  TEST_ASSERT_EQUAL(0, t.stage());
}

void test_save_line_round_trip() {
  BatteryTest t;
  t.start();
  runStage(t, 120, 15);
  runStage(t, 60, 7.5f);
  char line[200];
  t.format(line, sizeof(line));
  TEST_ASSERT_EQUAL(0, std::strncmp(line, "bt1;0:", 6));
  BatteryTest u;
  TEST_ASSERT_TRUE(u.parse(line));
  TEST_ASSERT_EQUAL(2, u.doneCount());
  TEST_ASSERT_FALSE(u.running());
  TEST_ASSERT_FLOAT_WITHIN(0.06f, t.result(0).mvPerHour, u.result(0).mvPerHour);
  TEST_ASSERT_FLOAT_WITHIN(0.06f, t.result(1).pctPerHour, u.result(1).pctPerHour);
  TEST_ASSERT_EQUAL(t.result(1).startMv, u.result(1).startMv);
  TEST_ASSERT_FALSE(u.parse("nonsense"));
  TEST_ASSERT_TRUE(u.parse("bt1"));
  TEST_ASSERT_EQUAL(0, u.doneCount());
}

void test_stage_parts() {
  TEST_ASSERT_TRUE(battStageRadio(0));
  TEST_ASSERT_FALSE(battStageRadio(1));
  TEST_ASSERT_TRUE(battStageBright(2));
  TEST_ASSERT_TRUE(battStagePet(3));
  TEST_ASSERT_FALSE(battStageRadio(4));
  TEST_ASSERT_EQUAL_STRING("", battStageName(9));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_rates_by_stage);
  RUN_TEST(test_charging_restarts_the_stage);
  RUN_TEST(test_save_line_round_trip);
  RUN_TEST(test_stage_parts);
  return UNITY_END();
}
