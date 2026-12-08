// The lost lock. Once the watch is in lost mode it can lock on the If Lost
// screen, so a finder can read who to return it to but can't use it. The
// owner unlocks it with a code of A and B presses they chose on the phone
// page, or from the phone page itself.
//
// In party mode it also locks by itself when it has lain still with no phone
// connected for a while, for a watch put down and forgotten.
#pragma once

#include <cstddef>

namespace fx {

constexpr size_t kLockCodeMin = 4;
constexpr size_t kLockCodeMax = 8;

// Reads a code from the phone page: 4 to 8 presses of A and B ("ABBA",
// "a b b a" and "abba" all work). Writes it in capitals to `out`. Returns
// false for anything else.
bool parseLockCode(const char* text, char* out, size_t size);

// Watches button presses on the locked screen and says when the last ones
// spell the code.
class CodeEntry {
 public:
  void reset() { presses_[0] = '\0'; }
  // A press of 'A' or 'B'. Returns true when the presses so far end with
  // `code` (an empty code never matches).
  bool press(char button, const char* code);
  // How many presses are held, for dots on the screen (up to kLockCodeMax).
  size_t count() const;

 private:
  char presses_[kLockCodeMax + 1] = "";
};

// Party mode: whether a watch that has lain still for `stillSeconds`, with
// no phone connected for `noPhoneSeconds`, should lock, given the minutes
// the owner chose (0 for never).
bool autoLockDue(float stillSeconds, float noPhoneSeconds, int minutes);

}  // namespace fx
