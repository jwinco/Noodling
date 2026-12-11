#include "fx/lock.h"

#include <cctype>
#include <cstring>

namespace fx {

bool parseLockCode(const char* text, char* out, size_t size) {
  char code[kLockCodeMax + 1];
  size_t n = 0;
  for (const char* p = text; *p != '\0'; ++p) {
    if (*p == ' ') continue;
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(*p)));
    if ((c != 'A' && c != 'B') || n >= kLockCodeMax) return false;
    code[n++] = c;
  }
  code[n] = '\0';
  if (n < kLockCodeMin || size <= n) return false;
  std::memcpy(out, code, n + 1);
  return true;
}

bool CodeEntry::press(char button, const char* code) {
  size_t n = std::strlen(presses_);
  if (n == kLockCodeMax) {
    std::memmove(presses_, presses_ + 1, n);
    --n;
  }
  presses_[n] = button;
  presses_[n + 1] = '\0';
  const size_t len = std::strlen(code);
  if (len == 0 || len > n + 1) return false;
  if (std::strcmp(presses_ + (n + 1 - len), code) != 0) return false;
  reset();
  return true;
}

size_t CodeEntry::count() const { return std::strlen(presses_); }

bool autoLockDue(float stillSeconds, float noPhoneSeconds, int minutes) {
  if (minutes <= 0) return false;
  const float after = minutes * 60.0f;
  return stillSeconds >= after && noPhoneSeconds >= after;
}

}  // namespace fx
