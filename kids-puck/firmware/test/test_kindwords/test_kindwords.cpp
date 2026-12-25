#include <unity.h>

#include <cstring>

#include "fx/adpcm.h"
#include "fx/kindwords.h"

using namespace fx;

void setUp() {}
void tearDown() {}

void test_every_line_has_words_and_a_picture() {
  for (int i = 0; i < kKindLineCount; ++i) {
    const KindLine& l = kindLine(i);
    TEST_ASSERT_NOT_NULL(l.text);
    TEST_ASSERT_TRUE(std::strlen(l.text) > 3);
    TEST_ASSERT_TRUE(static_cast<int>(l.picture) < static_cast<int>(KindPicture::kCount));
    // At most three rows on the screen, none too long for the big letters.
    int rows = 1, run = 0;
    for (const char* p = l.text; *p; ++p) {
      if (*p == '|') {
        ++rows, run = 0;
      } else {
        TEST_ASSERT_TRUE_MESSAGE(++run <= 22, l.text);
      }
    }
    TEST_ASSERT_TRUE_MESSAGE(rows <= 3, l.text);
  }
}

void test_names_choose_lines() {
  TEST_ASSERT_EQUAL(static_cast<int>(KindWho::Artemis), static_cast<int>(kindWhoFor("artemis")));
  TEST_ASSERT_EQUAL(static_cast<int>(KindWho::Bjorn), static_cast<int>(kindWhoFor("Bjorn")));
  TEST_ASSERT_EQUAL(static_cast<int>(KindWho::Everyone), static_cast<int>(kindWhoFor("")));
  TEST_ASSERT_EQUAL(static_cast<int>(KindWho::Everyone), static_cast<int>(kindWhoFor(nullptr)));
  TEST_ASSERT_EQUAL(static_cast<int>(KindWho::Everyone), static_cast<int>(kindWhoFor("Sam")));
}

void count_deck(KindWho who, int* artemis, int* bjorn, int* size) {
  KindDeck d;
  d.start(who, 99);
  *size = d.size();
  *artemis = *bjorn = 0;
  bool seen[kKindLineCount] = {};
  int c = d.current();
  for (int i = 0; i < d.size(); ++i) {
    TEST_ASSERT_FALSE(seen[c]);  // each once per round
    seen[c] = true;
    if (kindLine(c).who == KindWho::Artemis) ++*artemis;
    if (kindLine(c).who == KindWho::Bjorn) ++*bjorn;
    if (i + 1 < d.size()) c = d.next();
  }
}

void test_each_child_gets_their_own_lines() {
  int a, b, n;
  count_deck(KindWho::Artemis, &a, &b, &n);
  TEST_ASSERT_EQUAL(4, a);
  TEST_ASSERT_EQUAL(0, b);
  TEST_ASSERT_EQUAL(69, n);  // 65 for everyone (update 42) and 4 of their own
  count_deck(KindWho::Bjorn, &a, &b, &n);
  TEST_ASSERT_EQUAL(0, a);
  TEST_ASSERT_EQUAL(4, b);
  count_deck(KindWho::Everyone, &a, &b, &n);
  TEST_ASSERT_EQUAL(kKindLineCount, n);
}

void test_never_the_same_twice_running() {
  for (uint32_t seed = 1; seed < 40; ++seed) {
    KindDeck d;
    d.start(KindWho::Bjorn, seed);
    int last = d.current();
    for (int i = 0; i < 200; ++i) {
      const int c = d.next();
      TEST_ASSERT_NOT_EQUAL(last, c);
      last = c;
    }
  }
}

void test_previous_goes_back() {
  KindDeck d;
  d.start(KindWho::Everyone, 5);
  const int first = d.current();
  TEST_ASSERT_EQUAL(first, d.previous());
  d.next();
  TEST_ASSERT_EQUAL(first, d.previous());
}

void test_adpcm_round_trip_is_close() {
  static int16_t in[4000], out[4000];
  static uint8_t packed[2000];
  for (int i = 0; i < 4000; ++i) {
    in[i] = static_cast<int16_t>(9000.0 * __builtin_sin(i * 0.05) + 3000.0 * __builtin_sin(i * 0.31));
  }
  TEST_ASSERT_EQUAL(2000, static_cast<int>(adpcmEncode(in, 4000, packed)));
  adpcmDecode(packed, 4000, out);
  double err = 0, sig = 0;
  for (int i = 200; i < 4000; ++i) {
    err += (in[i] - out[i]) * static_cast<double>(in[i] - out[i]);
    sig += in[i] * static_cast<double>(in[i]);
  }
  TEST_ASSERT_TRUE(err < sig * 0.01);  // better than 20 dB
}

void test_adpcm_odd_length() {
  int16_t in[3] = {1000, -1000, 500}, out[3];
  uint8_t packed[2] = {0, 0};
  TEST_ASSERT_EQUAL(2, static_cast<int>(adpcmEncode(in, 3, packed)));
  TEST_ASSERT_EQUAL(3, static_cast<int>(adpcmDecode(packed, 3, out)));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_every_line_has_words_and_a_picture);
  RUN_TEST(test_names_choose_lines);
  RUN_TEST(test_each_child_gets_their_own_lines);
  RUN_TEST(test_never_the_same_twice_running);
  RUN_TEST(test_previous_goes_back);
  RUN_TEST(test_adpcm_round_trip_is_close);
  RUN_TEST(test_adpcm_odd_length);
  return UNITY_END();
}
