#include <unity.h>

#include <cstring>

#include "fx/timers.h"

void setUp() {}
void tearDown() {}

static void test_timers_run_out_in_order() {
  fx::TimerList t;
  t.add("John", 3600);
  t.add("Molly", 3600);
  t.add("Justin", 1800);
  int order[fx::TimerList::kMax];
  t.order(order);
  TEST_ASSERT_EQUAL_STRING("Justin", t.timer(order[0]).name);
  TEST_ASSERT_EQUAL(0, t.update(1799.0f));
  TEST_ASSERT_EQUAL(1, t.update(2.0f));
  TEST_ASSERT_EQUAL_STRING("Justin", t.nextDone());
  TEST_ASSERT_NULL(t.nextDone());
  TEST_ASSERT_TRUE(t.timer(2).done);
  t.clearDone();
  TEST_ASSERT_EQUAL(2, t.count());
}

static void test_a_paused_timer_waits() {
  fx::TimerList t;
  t.add("A", 60);
  t.togglePause(0);
  t.update(100.0f);
  TEST_ASSERT_FALSE(t.timer(0).done);
  TEST_ASSERT_EQUAL_FLOAT(60.0f, t.timer(0).left);
}

static void test_the_list_holds_ten() {
  fx::TimerList t;
  for (int i = 0; i < 10; ++i) TEST_ASSERT_EQUAL(i, t.add("X", 60));
  TEST_ASSERT_EQUAL(-1, t.add("Y", 60));
  TEST_ASSERT_EQUAL(-1, fx::TimerList().add("Z", 0));
}

static void test_timers_keep_running_while_off() {
  fx::TimerList t;
  t.add("John", 3600);
  t.add("Molly", 600);
  t.togglePause(1);
  char text[256];
  t.save(text, sizeof(text), 1000000000);
  fx::TimerList back;
  back.load(text, 1000000000 + 600);  // ten minutes later
  TEST_ASSERT_EQUAL(2, back.count());
  TEST_ASSERT_FLOAT_WITHIN(1.0f, 3000.0f, back.timer(0).left);
  TEST_ASSERT_TRUE(back.timer(0).running);
  TEST_ASSERT_FLOAT_WITHIN(1.0f, 600.0f, back.timer(1).left);
  TEST_ASSERT_FALSE(back.timer(1).running);
}

static void test_durations_read_well() {
  char text[16];
  fx::formatDuration(4500, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("1:15:00", text);
  fx::formatDuration(9, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING("0:09", text);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_timers_run_out_in_order);
  RUN_TEST(test_a_paused_timer_waits);
  RUN_TEST(test_the_list_holds_ten);
  RUN_TEST(test_timers_keep_running_while_off);
  RUN_TEST(test_durations_read_well);
  return UNITY_END();
}
