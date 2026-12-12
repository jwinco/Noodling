#include "fx/btname.h"

#include <cstdio>
#include <cstring>

namespace fx {

void cleanBluetoothName(const char* text, char* out, size_t size) {
  if (size == 0) return;
  size_t n = 0;
  const size_t limit = size - 1 < kMaxBluetoothName ? size - 1 : kMaxBluetoothName;
  bool space = false;
  for (const char* p = text ? text : ""; *p != '\0' && n < limit; ++p) {
    const unsigned char ch = static_cast<unsigned char>(*p);
    if (ch == ' ' || ch == '\t') {
      space = n > 0;
      continue;
    }
    if (ch < 0x21 || ch > 0x7e) continue;
    if (space) {
      if (n + 1 >= limit) break;
      out[n++] = ' ';
      space = false;
    }
    out[n++] = static_cast<char>(ch);
  }
  out[n] = '\0';
}

void bluetoothName(const char* prefix, const char* chosen, const char* typed, const char* defaultName,
                   const uint8_t id[6], char* out, size_t size) {
  if (size == 0) return;
  char part[kMaxBluetoothName + 1];
  cleanBluetoothName(chosen, part, sizeof(part));
  if (part[0] == '\0' && typed != nullptr && (defaultName == nullptr || std::strcmp(typed, defaultName) != 0)) {
    cleanBluetoothName(typed, part, sizeof(part));
  }
  if (part[0] == '\0') std::snprintf(part, sizeof(part), "%02X%02X", id[4], id[5]);
  std::snprintf(out, size, "%s%s", prefix ? prefix : "", part);
}

}  // namespace fx
