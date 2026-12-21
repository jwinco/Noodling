#include "fx/parental.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace fx {

namespace {
constexpr int kClockApp = 36;
constexpr int kFlashlightApp = 51;
constexpr int kDayMinutes = 24 * 60;

void hex(const uint8_t* bits, char* out) {
  static const char kHex[] = "0123456789abcdef";
  for (int i = 0; i < kParentalApps / 8; ++i) {
    out[i * 2] = kHex[bits[i] >> 4];
    out[i * 2 + 1] = kHex[bits[i] & 15];
  }
  out[kParentalApps / 4] = '\0';
}

bool unhex(const char* text, uint8_t* bits) {
  auto digit = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
  };
  for (int i = 0; i < kParentalApps / 8; ++i) {
    const int a = digit(text[i * 2]), b = a < 0 ? -1 : digit(text[i * 2 + 1]);
    if (a < 0 || b < 0) return false;
    bits[i] = static_cast<uint8_t>(a << 4 | b);
  }
  return true;
}
}  // namespace

void parentalDefaults(ParentalRules& r) {
  r = ParentalRules();
  parentalSetBit(r.restOk, kClockApp, true);
  parentalSetBit(r.restOk, kFlashlightApp, true);
}

bool parentalBit(const uint8_t* bits, int app) {
  if (app < 0 || app >= kParentalApps) return false;
  return (bits[app >> 3] >> (app & 7)) & 1;
}

void parentalSetBit(uint8_t* bits, int app, bool on) {
  if (app < 0 || app >= kParentalApps) return;
  if (on) {
    bits[app >> 3] |= static_cast<uint8_t>(1 << (app & 7));
  } else {
    bits[app >> 3] &= static_cast<uint8_t>(~(1 << (app & 7)));
  }
}

void parentalNewDay(ParentalDay& d, int day) {
  if (day < 0 || day == d.day) return;
  d.day = day;
  d.usedSeconds = 0.0f;
  d.bonusMinutes = 0;
  d.freeFrom = d.freeUntil = -1;
}

void parentalFree(ParentalDay& d, int minuteOfDay, int minutes) {
  if (minutes <= 0) {
    d.freeFrom = d.freeUntil = -1;
    return;
  }
  if (minutes >= kDayMinutes) minutes = kDayMinutes - 1;
  d.freeFrom = minuteOfDay;
  d.freeUntil = (minuteOfDay + minutes) % kDayMinutes;
}

void parentalCount(ParentalDay& d, float seconds) {
  if (seconds > 0.0f && seconds < 3600.0f) d.usedSeconds += seconds;
}

bool parentalInQuiet(int from, int to, int minute) {
  if (from < 0 || to < 0 || from == to) return false;
  if (from < to) return minute >= from && minute < to;
  return minute >= from || minute < to;  // runs past midnight
}

RestReason parentalRest(const ParentalRules& r, const ParentalDay& d, bool timeKnown, int minuteOfDay) {
  if (d.parentLock) return RestReason::Parent;
  if (timeKnown && parentalInQuiet(r.quietFrom, r.quietTo, minuteOfDay)) {
    // Set free from the phone until a given minute: still free?
    const bool freed = d.freeFrom >= 0 && parentalInQuiet(d.freeFrom, d.freeUntil, minuteOfDay);
    if (!freed) return RestReason::Quiet;
  }
  if (r.dailyMinutes > 0 && parentalMinutesLeft(r, d) <= 0) return RestReason::TimeUp;
  return RestReason::None;
}

bool parentalAllows(const ParentalRules& r, RestReason why, int app) {
  if (app < 0 || app >= kParentalApps) return false;
  if (parentalBit(r.blocked, app)) return false;
  if (why == RestReason::None) return true;
  return parentalBit(r.restOk, app);
}

int parentalMinutesLeft(const ParentalRules& r, const ParentalDay& d) {
  if (r.dailyMinutes <= 0) return -1;
  const float left = (r.dailyMinutes + d.bonusMinutes) * 60.0f - d.usedSeconds;
  if (left <= 0.0f) return 0;
  return static_cast<int>((left + 59.0f) / 60.0f);
}

bool parentalPinOk(const ParentalRules& r, const char* pin) {
  if (r.pin[0] == '\0') return true;
  return pin != nullptr && std::strcmp(r.pin, pin) == 0;
}

bool parentalParseClock(const char* text, int* minutes) {
  if (text == nullptr) return false;
  int h = 0, m = 0;
  char extra = 0;
  if (std::sscanf(text, "%d:%d%c", &h, &m, &extra) != 2) return false;
  if (h < 0 || h > 23 || m < 0 || m > 59) return false;
  *minutes = h * 60 + m;
  return true;
}

bool parentalParseApps(const char* text, uint8_t* bits) {
  uint8_t out[kParentalApps / 8] = {};
  const char* p = text ? text : "";
  while (*p) {
    while (*p == ' ' || *p == ',') ++p;
    if (!*p) break;
    if (!std::isdigit(static_cast<unsigned char>(*p))) return false;
    char* end = nullptr;
    const long n = std::strtol(p, &end, 10);
    if (n < 0 || n >= kParentalApps) return false;
    parentalSetBit(out, static_cast<int>(n), true);
    p = end;
    if (*p && *p != ',' && *p != ' ') return false;
  }
  std::memcpy(bits, out, sizeof(out));
  return true;
}

void parentalFormatApps(const uint8_t* bits, char* out, size_t size) {
  if (size == 0) return;
  out[0] = '\0';
  size_t n = 0;
  for (int i = 0; i < kParentalApps; ++i) {
    if (!parentalBit(bits, i)) continue;
    const int w = std::snprintf(out + n, size - n, n ? ",%d" : "%d", i);
    if (w < 0 || static_cast<size_t>(w) >= size - n) break;
    n += static_cast<size_t>(w);
  }
}

bool parentalBedtime(const ParentalRules& r, bool timeKnown, int minuteOfDay) {
  if (!timeKnown) return false;
  if (r.bedFrom >= 0 && r.bedTo >= 0) return parentalInQuiet(r.bedFrom, r.bedTo, minuteOfDay);
  if (r.quietFrom >= 0 && r.quietTo >= 0) return parentalInQuiet(r.quietFrom, r.quietTo, minuteOfDay);
  return false;
}

void parentalEncodeRules(const ParentalRules& r, char* out, size_t size) {
  char a[kParentalApps / 4 + 1], b[kParentalApps / 4 + 1];
  hex(r.restOk, a);
  hex(r.blocked, b);
  std::snprintf(out, size, "p2,%d,%d,%d,%d,%d,%s,%s,%s", r.dailyMinutes, r.quietFrom, r.quietTo, r.bedFrom, r.bedTo, a,
                b, r.pin);
}

bool parentalDecodeRules(const char* text, ParentalRules& r) {
  if (text == nullptr) return false;
  const bool v2 = std::strncmp(text, "p2,", 3) == 0;  // update 13 adds the pet's bedtime
  if (!v2 && std::strncmp(text, "p1,", 3) != 0) return false;
  ParentalRules n;
  char a[kParentalApps / 4 + 1] = "", b[kParentalApps / 4 + 1] = "", pin[kParentalPinMax + 1] = "";
  int got = 0, need = 5, withPin = 6;
  if (v2) {
    got = std::sscanf(text + 3, "%d,%d,%d,%d,%d,%32[0-9a-f],%32[0-9a-f],%8s", &n.dailyMinutes, &n.quietFrom, &n.quietTo,
                      &n.bedFrom, &n.bedTo, a, b, pin);
    need = 7, withPin = 8;
  } else {
    got = std::sscanf(text + 3, "%d,%d,%d,%32[0-9a-f],%32[0-9a-f],%8s", &n.dailyMinutes, &n.quietFrom, &n.quietTo, a, b,
                      pin);
  }
  if (got < need || !unhex(a, n.restOk) || !unhex(b, n.blocked)) return false;
  if (n.bedFrom < -1 || n.bedFrom >= kDayMinutes || n.bedTo < -1 || n.bedTo >= kDayMinutes || n.bedFrom < 0 ||
      n.bedTo < 0) {
    n.bedFrom = n.bedTo = -1;
  }
  if (n.dailyMinutes < 0 || n.dailyMinutes > kDayMinutes) n.dailyMinutes = 0;
  if (n.quietFrom < -1 || n.quietFrom >= kDayMinutes || n.quietTo < -1 || n.quietTo >= kDayMinutes) {
    n.quietFrom = n.quietTo = -1;
  }
  if (got == withPin) std::snprintf(n.pin, sizeof(n.pin), "%s", pin);
  r = n;
  return true;
}

void parentalEncodeDay(const ParentalDay& d, char* out, size_t size) {
  std::snprintf(out, size, "d1,%d,%.0f,%d,%d,%d,%d", d.day, d.usedSeconds, d.bonusMinutes, d.parentLock ? 1 : 0,
                d.freeFrom, d.freeUntil);
}

bool parentalDecodeDay(const char* text, ParentalDay& d) {
  if (text == nullptr) return false;
  ParentalDay n;
  float used = 0;
  int lock = 0;
  if (std::sscanf(text, "d1,%d,%f,%d,%d,%d,%d", &n.day, &used, &n.bonusMinutes, &lock, &n.freeFrom, &n.freeUntil) != 6) {
    return false;
  }
  n.usedSeconds = used > 0.0f ? used : 0.0f;
  n.parentLock = lock != 0;
  d = n;
  return true;
}

}  // namespace fx
