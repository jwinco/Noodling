#pragma once

#include <cstddef>
#include <cstdint>

// The Kids Puck's learning (update 4), with no drawing: the time in words
// for the clock, and the questions for the Picture Words and Numbers games.
namespace fx {

// "seven o'clock", "three oh five", "nine ten", "four forty-five": the
// time as people say it (update 23). `hour` 0 to 23.
void timeInWords(int hour, int minute, char* out, size_t size);
// "one" to "twenty-nine".
const char* numberWord(int n);

// The pictures the games show. Each has a word.
enum class Picture : uint8_t {
  Cat, Dog, Sun, Bee, Hat, Car, Cup, Egg,          // three letters
  Fish, Star, Moon, Cake, Duck, Frog, Tree, Ball,  // four letters
  Apple, Carrot, Cookie, Grapes, Cheese, Honey,    // longer
  kCount
};
const char* pictureWord(Picture p);

// Picture Words: a picture and three words, one of them its word. Level 1
// is three-letter words, 2 four-letter ones, 3 longer ones (each level also
// uses the words before it). `avoid` is the last picture, not shown twice
// running.
constexpr int kWordLevels = 3;
struct WordQuestion {
  Picture picture = Picture::Cat;
  Picture choices[3] = {Picture::Cat, Picture::Dog, Picture::Sun};
  int right = 0;  // which choice is the picture's word
};
WordQuestion makeWordQuestion(int level, uint32_t seed, Picture avoid);

// Numbers: count the things (levels 1 and 2: up to 5, up to 10), add them
// (3 and 4: to 5, to 10), or take some away (5: from up to 10).
constexpr int kNumberLevels = 5;
struct NumberQuestion {
  int level = 1;
  int a = 0, b = 0;   // counting: a things; adding a + b; taking away a - b
  char op = '#';      // '#' count, '+' add, '-' take away
  int answer = 0;
  int choices[3] = {0, 0, 0};
  int right = 0;      // which choice is the answer
};
NumberQuestion makeNumberQuestion(int level, uint32_t seed);

}  // namespace fx
