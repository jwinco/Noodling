#include "fx/learn.h"

#include <cstdio>

namespace fx {

namespace {

constexpr const char* kNumbers[] = {
    "zero",    "one",     "two",       "three",    "four",     "five",     "six",       "seven",
    "eight",   "nine",    "ten",       "eleven",   "twelve",   "thirteen", "fourteen",  "fifteen",
    "sixteen", "seventeen", "eighteen", "nineteen", "twenty",  "twenty-one", "twenty-two", "twenty-three",
    "twenty-four", "twenty-five", "twenty-six", "twenty-seven", "twenty-eight", "twenty-nine",
};

constexpr const char* kWords[] = {
    "cat",  "dog",  "sun",  "bee",  "hat",  "car",  "cup",  "egg",
    "fish", "star", "moon", "cake", "duck", "frog", "tree", "ball",
    "apple", "carrot", "cookie", "grapes", "cheese", "honey",
};
static_assert(sizeof(kWords) / sizeof(kWords[0]) == static_cast<size_t>(Picture::kCount), "a word for each picture");

// How many pictures each level uses: all those up to the end of its group.
constexpr int kLevelEnd[kWordLevels] = {8, 16, 22};

uint32_t step(uint32_t& s) {
  s = s * 1664525u + 1013904223u;
  return s >> 8;
}

int clampLevel(int level, int top) { return level < 1 ? 1 : (level > top ? top : level); }

}  // namespace

const char* numberWord(int n) {
  if (n < 0 || n > 29) return "";
  return kNumbers[n];
}

void timeInWords(int hour, int minute, char* out, size_t size) {
  hour = ((hour % 24) + 24) % 24;
  minute = ((minute % 60) + 60) % 60;
  const int h12 = hour % 12 == 0 ? 12 : hour % 12;
  const int next = h12 % 12 + 1;
  if (minute == 0) {
    std::snprintf(out, size, "%s o'clock", numberWord(h12));
  } else if (minute == 15) {
    std::snprintf(out, size, "quarter past %s", numberWord(h12));
  } else if (minute == 30) {
    std::snprintf(out, size, "half past %s", numberWord(h12));
  } else if (minute == 45) {
    std::snprintf(out, size, "quarter to %s", numberWord(next));
  } else if (minute < 30) {
    std::snprintf(out, size, "%s minute%s past %s", numberWord(minute), minute == 1 ? "" : "s", numberWord(h12));
  } else {
    const int to = 60 - minute;
    std::snprintf(out, size, "%s minute%s to %s", numberWord(to), to == 1 ? "" : "s", numberWord(next));
  }
}

const char* pictureWord(Picture p) {
  const int i = static_cast<int>(p);
  return i >= 0 && i < static_cast<int>(Picture::kCount) ? kWords[i] : "";
}

WordQuestion makeWordQuestion(int level, uint32_t seed, Picture avoid) {
  level = clampLevel(level, kWordLevels);
  const int end = kLevelEnd[level - 1];
  // Mostly this level's own words, sometimes the ones before.
  const int start = level == 1 ? 0 : kLevelEnd[level - 2];
  WordQuestion q;
  uint32_t s = seed ? seed : 1;
  int pic = 0;
  for (int tries = 0; tries < 20; ++tries) {
    pic = (step(s) % 4 == 0 || start == 0) ? static_cast<int>(step(s) % end) : start + static_cast<int>(step(s) % (end - start));
    if (pic != static_cast<int>(avoid)) break;
  }
  q.picture = static_cast<Picture>(pic);
  q.right = static_cast<int>(step(s) % 3);
  int used[3] = {pic, -1, -1};
  int n = 1;
  for (int i = 0; i < 3; ++i) {
    if (i == q.right) {
      q.choices[i] = q.picture;
      continue;
    }
    int w = 0;
    bool fresh = false;
    while (!fresh) {
      w = static_cast<int>(step(s) % end);
      fresh = true;
      for (int k = 0; k < n; ++k) fresh = fresh && used[k] != w;
    }
    used[n++] = w;
    q.choices[i] = static_cast<Picture>(w);
  }
  return q;
}

NumberQuestion makeNumberQuestion(int level, uint32_t seed) {
  level = clampLevel(level, kNumberLevels);
  NumberQuestion q;
  q.level = level;
  uint32_t s = seed ? seed : 1;
  switch (level) {
    case 1: q.op = '#', q.a = 1 + static_cast<int>(step(s) % 5), q.answer = q.a; break;
    case 2: q.op = '#', q.a = 1 + static_cast<int>(step(s) % 10), q.answer = q.a; break;
    case 3: {
      q.op = '+';
      q.answer = 2 + static_cast<int>(step(s) % 4);  // 2 to 5
      q.a = 1 + static_cast<int>(step(s) % (q.answer - 1));
      q.b = q.answer - q.a;
      break;
    }
    case 4: {
      q.op = '+';
      q.answer = 2 + static_cast<int>(step(s) % 9);  // 2 to 10
      q.a = 1 + static_cast<int>(step(s) % (q.answer - 1));
      q.b = q.answer - q.a;
      break;
    }
    default: {
      q.op = '-';
      q.a = 2 + static_cast<int>(step(s) % 9);  // 2 to 10
      q.b = 1 + static_cast<int>(step(s) % (q.a - 1));
      q.answer = q.a - q.b;
      break;
    }
  }
  // Two wrong answers near the right one, never below the smallest answer
  // the question could have.
  const int least = q.op == '-' ? 1 : (q.op == '+' ? 2 : 1);
  q.right = static_cast<int>(step(s) % 3);
  int used[3] = {q.answer, -100, -100};
  int n = 1;
  for (int i = 0; i < 3; ++i) {
    if (i == q.right) {
      q.choices[i] = q.answer;
      continue;
    }
    int w = 0;
    bool fresh = false;
    for (int tries = 0; !fresh; ++tries) {
      const int off = 1 + static_cast<int>(step(s) % (tries < 20 ? 3 : 10));
      w = q.answer + (step(s) % 2 ? off : -off);
      fresh = w >= least;
      for (int k = 0; k < n; ++k) fresh = fresh && used[k] != w;
    }
    used[n++] = w;
    q.choices[i] = w;
  }
  return q;
}

}  // namespace fx
