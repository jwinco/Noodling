#include <unity.h>

#include <cstring>

#include "fx/learn.h"

void setUp() {}
void tearDown() {}

static void says(int h, int m, const char* want) {
  char text[48];
  fx::timeInWords(h, m, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING(want, text);
}

void test_the_time_in_words() {
  says(7, 0, "seven o'clock");
  says(0, 0, "twelve o'clock");
  says(19, 15, "quarter past seven");
  says(7, 30, "half past seven");
  says(7, 45, "quarter to eight");
  says(12, 45, "quarter to one");
  says(23, 50, "ten minutes to twelve");
  says(3, 1, "one minute past three");
  says(3, 59, "one minute to four");
  says(9, 22, "twenty-two minutes past nine");
}

void test_word_questions_are_fair() {
  for (int level = 1; level <= fx::kWordLevels; ++level) {
    fx::Picture last = fx::Picture::Cat;
    for (uint32_t seed = 1; seed < 400; ++seed) {
      const fx::WordQuestion q = fx::makeWordQuestion(level, seed * 7919u, last);
      TEST_ASSERT_TRUE(q.right >= 0 && q.right < 3);
      TEST_ASSERT_EQUAL(static_cast<int>(q.picture), static_cast<int>(q.choices[q.right]));
      TEST_ASSERT_TRUE(q.choices[0] != q.choices[1] && q.choices[1] != q.choices[2] && q.choices[0] != q.choices[2]);
      TEST_ASSERT_TRUE(q.picture != last);
      if (level == 1) TEST_ASSERT_EQUAL(3, static_cast<int>(std::strlen(fx::pictureWord(q.picture))));
      for (auto c : q.choices) TEST_ASSERT_TRUE(fx::pictureWord(c)[0] != '\0');
      last = q.picture;
    }
  }
}

void test_number_questions_are_right_and_fair() {
  for (int level = 1; level <= fx::kNumberLevels; ++level) {
    for (uint32_t seed = 1; seed < 400; ++seed) {
      const fx::NumberQuestion q = fx::makeNumberQuestion(level, seed * 104729u);
      if (q.op == '#') {
        TEST_ASSERT_EQUAL(q.a, q.answer);
        TEST_ASSERT_TRUE(q.a >= 1 && q.a <= (level == 1 ? 5 : 10));
      } else if (q.op == '+') {
        TEST_ASSERT_EQUAL(q.a + q.b, q.answer);
        TEST_ASSERT_TRUE(q.a >= 1 && q.b >= 1 && q.answer <= (level == 3 ? 5 : 10));
      } else {
        TEST_ASSERT_EQUAL(q.a - q.b, q.answer);
        TEST_ASSERT_TRUE(q.b >= 1 && q.answer >= 1 && q.a <= 10);
      }
      TEST_ASSERT_EQUAL(q.answer, q.choices[q.right]);
      TEST_ASSERT_TRUE(q.choices[0] != q.choices[1] && q.choices[1] != q.choices[2] && q.choices[0] != q.choices[2]);
      for (int c : q.choices) TEST_ASSERT_TRUE(c >= 1);
    }
  }
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_the_time_in_words);
  RUN_TEST(test_word_questions_are_fair);
  RUN_TEST(test_number_questions_are_right_and_fair);
  return UNITY_END();
}
