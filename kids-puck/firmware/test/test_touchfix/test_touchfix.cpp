#include <unity.h>

#include <cstring>

#include "fx/touchfix.h"

using namespace fx;

void setUp() {}
void tearDown() {}

// The five dots of the Touch check on a 466 screen.
static const float kWantX[5] = {233, 233, 396, 233, 70};
static const float kWantY[5] = {233, 70, 233, 396, 233};

static void test_no_correction_when_taps_land_right() {
  TouchCal c;
  TEST_ASSERT_TRUE(touchCalFit(kWantX, kWantY, kWantX, kWantY, 5, 466, 120.0f, &c));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.0f, c.sx);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, c.oy);
}

// Taps reading short of the bottom (the chip squeezes y towards the top):
// the fit stretches them back.
static void test_squeezed_bottom_is_stretched_back() {
  float gotY[5];
  for (int i = 0; i < 5; ++i) gotY[i] = kWantY[i] * 0.88f;  // the bottom dot reads 348, not 396
  TouchCal c;
  TEST_ASSERT_TRUE(touchCalFit(kWantX, gotY, kWantX, kWantY, 5, 466, 120.0f, &c));
  int x = 233, y = static_cast<int>(396 * 0.88f);
  touchCalApply(c, 466, &x, &y);
  TEST_ASSERT_INT_WITHIN(2, 396, y);
  TEST_ASSERT_INT_WITHIN(1, 233, x);
}

static void test_shifted_taps_are_moved_back() {
  float gotX[5], gotY[5];
  for (int i = 0; i < 5; ++i) gotX[i] = kWantX[i] + 6, gotY[i] = kWantY[i] - 25;
  TouchCal c;
  TEST_ASSERT_TRUE(touchCalFit(gotX, gotY, kWantX, kWantY, 5, 466, 120.0f, &c));
  int x = 239, y = 371;
  touchCalApply(c, 466, &x, &y);
  TEST_ASSERT_INT_WITHIN(1, 233, x);
  TEST_ASSERT_INT_WITHIN(1, 396, y);
}

// A dot tapped somewhere else entirely is a mistake, not a touch that's off.
static void test_wild_taps_are_refused() {
  float gotY[5];
  std::memcpy(gotY, kWantY, sizeof(gotY));
  gotY[3] = 80;  // the bottom dot tapped at the top
  TouchCal c;
  c.sx = 0.5f;  // stays untouched
  TEST_ASSERT_FALSE(touchCalFit(kWantX, gotY, kWantX, kWantY, 5, 466, 120.0f, &c));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.5f, c.sx);
  // Every tap in the same place: nothing to fit.
  const float same[5] = {233, 233, 233, 233, 233};
  TEST_ASSERT_FALSE(touchCalFit(same, same, kWantX, kWantY, 5, 466, 120.0f, &c));
}

static void test_corrections_chain_and_save() {
  TouchCal a, b;
  a.sy = 1.1f, a.oy = -10.0f;
  b.sy = 0.9f, b.oy = 5.0f;
  const TouchCal ab = touchCalThen(a, b);
  int x = 100, y = 300;
  touchCalApply(ab, 466, &x, &y);
  TEST_ASSERT_INT_WITHIN(1, static_cast<int>(0.9f * (1.1f * 300 - 10) + 5), y);
  char line[64];
  touchCalEncode(ab, line, sizeof(line));
  TouchCal back;
  TEST_ASSERT_TRUE(touchCalDecode(line, &back));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, ab.sy, back.sy);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, ab.oy, back.oy);
  TEST_ASSERT_FALSE(touchCalDecode("rubbish", &back));
  TEST_ASSERT_FALSE(touchCalDecode("t1,9,0,1,0", &back));
}

// The chip losing the finger for a frame near the edge is still one press.
static void test_a_flicker_is_one_press() {
  TouchSmoother s;
  s.update(0.016f, true, 200, 400);
  TEST_ASSERT_TRUE(s.down());
  s.update(0.016f, false, 0, 0);
  TEST_ASSERT_TRUE(s.down());  // still the same press
  s.update(0.016f, true, 203, 398);
  TEST_ASSERT_TRUE(s.down());
  for (int i = 0; i < 4; ++i) s.update(0.025f, false, 0, 0);
  TEST_ASSERT_FALSE(s.down());  // really let go
}

// A wobble keeps the landing point; a real move follows the finger.
static void test_wobble_stays_move_follows() {
  TouchSmoother s;
  s.update(0.016f, true, 200, 400);
  s.update(0.016f, true, 208, 392);
  TEST_ASSERT_EQUAL(200, s.x());
  TEST_ASSERT_EQUAL(400, s.y());
  s.update(0.016f, true, 240, 380);
  TEST_ASSERT_EQUAL(240, s.x());
  TEST_ASSERT_EQUAL(380, s.y());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_no_correction_when_taps_land_right);
  RUN_TEST(test_squeezed_bottom_is_stretched_back);
  RUN_TEST(test_shifted_taps_are_moved_back);
  RUN_TEST(test_wild_taps_are_refused);
  RUN_TEST(test_corrections_chain_and_save);
  RUN_TEST(test_a_flicker_is_one_press);
  RUN_TEST(test_wobble_stays_move_follows);
  return UNITY_END();
}
