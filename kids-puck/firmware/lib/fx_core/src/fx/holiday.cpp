#include "fx/holiday.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "fx/rampage.h"  // daysFromCivil
#include "fx/sky.h"      // weekdayOf

namespace fx {
namespace {

const HolidayInfo kInfo[kHolidayCount] = {
    {"New Year", "Happy New Year!", 0.13f},
    {"Valentine's Day", "Happy Valentine's!", 0.95f},
    {"St. Patrick's Day", "Happy St. Patrick's!", 0.33f},
    {"Easter", "Happy Easter!", 0.80f},
    {"Mother's Day", "Happy Mother's Day!", 0.90f},
    {"Father's Day", "Happy Father's Day!", 0.58f},
    {"Fourth of July", "Happy Fourth of July!", 0.0f},
    {"Halloween", "Happy Halloween!", 0.07f},
    {"Thanksgiving", "Happy Thanksgiving!", 0.09f},
    {"Christmas", "Merry Christmas!", 0.36f},
};

const char* const kPictures[kCountPictureCount] = {"star", "school", "plane", "present", "sun",
                                                    "tent", "house", "heart", "balloon", "snow"};

bool leap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int daysIn(int y, int m) {
  static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  return m == 2 && leap(y) ? 29 : d[(m - 1 + 12) % 12];
}

// The n-th (1 first) given weekday (0 Sunday) of a month.
int nthWeekday(int year, int month, int weekday, int n) {
  const int first = weekdayOf(year, month, 1);
  return 1 + (weekday - first + 7) % 7 + 7 * (n - 1);
}

bool validDate(int m, int d) { return m >= 1 && m <= 12 && d >= 1 && d <= daysIn(2000, m); }

void copyName(char* out, size_t size, const char* from, size_t length) {
  while (length > 0 && *from == ' ') ++from, --length;
  while (length > 0 && from[length - 1] == ' ') --length;
  std::snprintf(out, size, "%.*s", static_cast<int>(length), from);
}

// Calls fn(entry, length) for each entry of a '|' list.
template <typename F>
void forEach(const char* list, F fn) {
  const char* p = list;
  while (p != nullptr && *p != '\0') {
    while (*p == ' ' || *p == '|') ++p;
    if (*p == '\0') break;
    const char* end = std::strchr(p, '|');
    const size_t length = end != nullptr ? static_cast<size_t>(end - p) : std::strlen(p);
    fn(p, length);
    p = end;
  }
}

// A name for a list: no '|' or ':' (they split the list), trimmed, kept short.
void cleanName(char* out, const char* name) {
  size_t n = 0;
  for (const char* p = name; *p != '\0' && n < kCountNameMax; ++p) {
    const char c = *p;
    if (c == '|' || c == ':' || c < ' ' || c > '~') continue;
    if (n == 0 && c == ' ') continue;
    out[n++] = c;
  }
  while (n > 0 && out[n - 1] == ' ') --n;
  out[n] = '\0';
}

bool append(char* list, size_t size, const char* entry) {
  const size_t have = std::strlen(list), add = std::strlen(entry) + (have > 0 ? 1 : 0);
  if (have + add + 1 > size) return false;
  if (have > 0) std::strcat(list, "|");
  std::strcat(list, entry);
  return true;
}

}  // namespace

const HolidayInfo& holidayInfo(Holiday h) {
  const int i = static_cast<int>(h);
  return kInfo[i >= 0 && i < kHolidayCount ? i : 0];
}

void easterDate(int year, int* month, int* day) {
  // The anonymous Gregorian algorithm (Meeus/Jones/Butcher).
  const int a = year % 19, b = year / 100, c = year % 100, d = b / 4, e = b % 4;
  const int f = (b + 8) / 25, g = (b - f + 1) / 3, h = (19 * a + b - d - g + 15) % 30;
  const int i = c / 4, k = c % 4, l = (32 + 2 * e + 2 * i - h - k) % 7, m = (a + 11 * h + 22 * l) / 451;
  *month = (h + l - 7 * m + 114) / 31;
  *day = ((h + l - 7 * m + 114) % 31) + 1;
}

void holidayDate(Holiday h, int year, int* month, int* day) {
  int m = 1, d = 1;
  switch (h) {
    case Holiday::NewYear: m = 1, d = 1; break;
    case Holiday::Valentine: m = 2, d = 14; break;
    case Holiday::StPatrick: m = 3, d = 17; break;
    case Holiday::Easter: easterDate(year, &m, &d); break;
    case Holiday::MothersDay: m = 5, d = nthWeekday(year, 5, 0, 2); break;
    case Holiday::FathersDay: m = 6, d = nthWeekday(year, 6, 0, 3); break;
    case Holiday::July4: m = 7, d = 4; break;
    case Holiday::Halloween: m = 10, d = 31; break;
    case Holiday::Thanksgiving: m = 11, d = nthWeekday(year, 11, 4, 4); break;
    case Holiday::Christmas:
    default: m = 12, d = 25; break;
  }
  *month = m, *day = d;
}

int holidayOn(int year, int month, int day) {
  for (int i = 0; i < kHolidayCount; ++i) {
    int m = 0, d = 0;
    holidayDate(static_cast<Holiday>(i), year, &m, &d);
    if (m == month && d == day) return i;
  }
  return -1;
}

int sleepsToDate(int toYear, int toMonth, int toDay, int year, int month, int day) {
  return static_cast<int>(daysFromCivil(toYear, toMonth, toDay) - daysFromCivil(year, month, day));
}

int sleepsToHoliday(Holiday h, int year, int month, int day) {
  int m = 0, d = 0;
  holidayDate(h, year, &m, &d);
  int s = sleepsToDate(year, m, d, year, month, day);
  if (s < 0) {
    holidayDate(h, year + 1, &m, &d);
    s = sleepsToDate(year + 1, m, d, year, month, day);
  }
  return s;
}

int sleepsToYearly(int toMonth, int toDay, int year, int month, int day) {
  for (int y = year; y <= year + 1; ++y) {
    const int d = toMonth == 2 && toDay == 29 && !leap(y) ? 28 : toDay;
    const int s = sleepsToDate(y, toMonth, d, year, month, day);
    if (s >= 0) return s;
  }
  return 365;
}

const char* countPictureName(CountPicture p) {
  const int i = static_cast<int>(p);
  return kPictures[i >= 0 && i < kCountPictureCount ? i : 0];
}

int countPictureOf(const char* word) {
  for (int i = 0; i < kCountPictureCount; ++i) {
    if (std::strcmp(word, kPictures[i]) == 0) return i;
  }
  return -1;
}

int countdownList(const char* birthdays, const char* dates, int year, int month, int day, CountItem* out, int max) {
  int n = 0;
  // Kept in order as they come, so a short list holds the soonest.
  auto add = [&](const CountItem& item) {
    if (max <= 0) return;
    int at = n;
    while (at > 0 && out[at - 1].sleeps > item.sleeps) --at;
    if (at >= max) return;
    for (int i = (n < max ? n : max - 1); i > at; --i) out[i] = out[i - 1];
    out[at] = item;
    if (n < max) ++n;
  };
  for (int i = 0; i < kHolidayCount; ++i) {
    CountItem c;
    c.kind = CountItem::Kind::Holiday;
    c.what = static_cast<uint8_t>(i);
    c.sleeps = sleepsToHoliday(static_cast<Holiday>(i), year, month, day);
    std::snprintf(c.name, sizeof(c.name), "%s", kInfo[i].name);
    add(c);
  }
  forEach(birthdays, [&](const char* p, size_t length) {
    char entry[48];
    std::snprintf(entry, sizeof(entry), "%.*s", static_cast<int>(length), p);
    char* space = std::strrchr(entry, ' ');
    int m = 0, d = 0;
    if (space == nullptr || std::sscanf(space + 1, "%d-%d", &m, &d) != 2 || !validDate(m, d)) return;
    CountItem c;
    c.kind = CountItem::Kind::Birthday;
    c.sleeps = sleepsToYearly(m, d, year, month, day);
    copyName(c.name, sizeof(c.name), entry, static_cast<size_t>(space - entry));
    add(c);
  });
  forEach(dates, [&](const char* p, size_t length) {
    char entry[64];
    std::snprintf(entry, sizeof(entry), "%.*s", static_cast<int>(length), p);
    char* c1 = std::strchr(entry, ':');
    char* c2 = c1 != nullptr ? std::strchr(c1 + 1, ':') : nullptr;
    if (c2 == nullptr) return;
    *c2 = '\0';
    int y = 0, m = 0, d = 0, s = 0;
    if (std::sscanf(c1 + 1, "%d-%d-%d", &y, &m, &d) == 3 && validDate(m, d)) {
      s = sleepsToDate(y, m, d, year, month, day);
      if (s < 0) return;  // been and gone
    } else if (std::sscanf(c1 + 1, "%d-%d", &m, &d) == 2 && validDate(m, d)) {
      s = sleepsToYearly(m, d, year, month, day);
    } else {
      return;
    }
    CountItem c;
    c.kind = CountItem::Kind::Date;
    const int pic = std::atoi(entry);
    c.what = static_cast<uint8_t>(pic >= 0 && pic < kCountPictureCount ? pic : 0);
    c.sleeps = s;
    copyName(c.name, sizeof(c.name), c2 + 1, std::strlen(c2 + 1));
    add(c);
  });
  return n;
}

int listCount(const char* list) {
  int n = 0;
  forEach(list, [&](const char*, size_t) { ++n; });
  return n;
}

bool birthdayAdd(char* list, size_t size, const char* name, int month, int day) {
  char clean[kCountNameMax + 1];
  cleanName(clean, name);
  if (clean[0] == '\0' || !validDate(month, day) || listCount(list) >= kMaxBirthdays) return false;
  char entry[48];
  std::snprintf(entry, sizeof(entry), "%s %02d-%02d", clean, month, day);
  return append(list, size, entry);
}

bool countdownAdd(char* list, size_t size, const char* name, int year, int month, int day, int picture) {
  char clean[kCountNameMax + 1];
  cleanName(clean, name);
  if (clean[0] == '\0' || !validDate(month, day) || listCount(list) >= kMaxCountdowns) return false;
  if (picture < 0 || picture >= kCountPictureCount) picture = 0;
  char entry[64];
  if (year > 0) {
    std::snprintf(entry, sizeof(entry), "%d:%04d-%02d-%02d:%s", picture, year, month, day, clean);
  } else {
    std::snprintf(entry, sizeof(entry), "%d:%02d-%02d:%s", picture, month, day, clean);
  }
  return append(list, size, entry);
}

bool listRemove(char* list, int index) {
  if (index < 0) return false;
  char out[kBirthdayListSize > kCountdownListSize ? kBirthdayListSize : kCountdownListSize] = "";
  int i = 0;
  bool gone = false;
  forEach(list, [&](const char* p, size_t length) {
    if (i++ == index) {
      gone = true;
      return;
    }
    char entry[64];
    std::snprintf(entry, sizeof(entry), "%.*s", static_cast<int>(length), p);
    append(out, sizeof(out), entry);
  });
  if (gone) std::strcpy(list, out);
  return gone;
}

bool birthdaySoon(const char* birthdays, int year, int month, int day, int within, char* name, size_t size, int* sleeps) {
  int best = within + 1;
  forEach(birthdays, [&](const char* p, size_t length) {
    char entry[48];
    std::snprintf(entry, sizeof(entry), "%.*s", static_cast<int>(length), p);
    char* space = std::strrchr(entry, ' ');
    int m = 0, d = 0;
    if (space == nullptr || std::sscanf(space + 1, "%d-%d", &m, &d) != 2 || !validDate(m, d)) return;
    const int s = sleepsToYearly(m, d, year, month, day);
    if (s >= 1 && s < best) {
      best = s;
      copyName(name, size, entry, static_cast<size_t>(space - entry));
    }
  });
  if (best > within) return false;
  *sleeps = best;
  return true;
}

}  // namespace fx
