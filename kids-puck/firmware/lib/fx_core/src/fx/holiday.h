#pragma once

// Kids Puck update 23 (the owner: "things for each holiday ... a countdown
// app ... birthday reminders"). The big holidays a child knows, their dates
// in any year, and the countdown list: holidays, birthdays and the dates a
// grown-up adds (school, a trip), counted in sleeps.

#include <cstddef>
#include <cstdint>

namespace fx {

enum class Holiday : uint8_t {
  NewYear,       // 1 January
  Valentine,     // 14 February
  StPatrick,     // 17 March
  Easter,        // Western Easter Sunday
  MothersDay,    // second Sunday in May (US)
  FathersDay,    // third Sunday in June (US)
  July4,         // 4 July
  Halloween,     // 31 October
  Thanksgiving,  // fourth Thursday in November (US)
  Christmas,     // 25 December
  Count
};
constexpr int kHolidayCount = static_cast<int>(Holiday::Count);

struct HolidayInfo {
  const char* name;      // "Halloween"
  const char* greeting;  // "Happy Halloween!"
  float hue;             // its colour, 0 to 1
};
const HolidayInfo& holidayInfo(Holiday h);

// Its date in `year`.
void holidayDate(Holiday h, int year, int* month, int* day);
void easterDate(int year, int* month, int* day);
// The holiday on that date, or -1.
int holidayOn(int year, int month, int day);
// Sleeps from that date to the holiday's next date (0 on the day).
int sleepsToHoliday(Holiday h, int year, int month, int day);
// Sleeps from that date to the next `toMonth`-`toDay` (0 on the day). 29
// February counts as 28 February in other years.
int sleepsToYearly(int toMonth, int toDay, int year, int month, int day);
// Sleeps from that date to a given day (negative once it is past).
int sleepsToDate(int toYear, int toMonth, int toDay, int year, int month, int day);

// --- Birthdays: "Grandma 03-14|Bjorn 07-02", up to kMaxBirthdays. -------
constexpr int kMaxBirthdays = 24;
constexpr int kMaxCountdowns = 12;
constexpr size_t kBirthdayListSize = 600;
constexpr size_t kCountdownListSize = 480;
constexpr size_t kCountNameMax = 20;

// --- Grown-ups' dates: "1:2027-01-06:School|3:08-15:Beach", entries split
// by '|': a picture number (CountPicture), the date (YYYY-MM-DD once, or
// MM-DD every year), then the name, which may have spaces.
enum class CountPicture : uint8_t { Star, School, Plane, Present, Sun, Tent, House, Heart, Balloon, Snow, Count };
constexpr int kCountPictureCount = static_cast<int>(CountPicture::Count);
const char* countPictureName(CountPicture p);  // "star", "school", ...
int countPictureOf(const char* word);           // -1 if not known

// One line of the Countdown app.
struct CountItem {
  enum class Kind : uint8_t { Holiday, Birthday, Date };
  Kind kind = Kind::Holiday;
  uint8_t what = 0;              // Holiday number or CountPicture
  int sleeps = 0;                // 0 is today
  char name[kCountNameMax + 1] = "";
};

// Every holiday, birthday and grown-up's date still to come, soonest first
// (one-off dates that are past are left out). Returns how many, at most
// `max`.
int countdownList(const char* birthdays, const char* dates, int year, int month, int day, CountItem* out, int max);

// List editing, for the phone. Each returns false (and changes nothing) if
// the entry doesn't make sense or the list is full.
bool birthdayAdd(char* list, size_t size, const char* name, int month, int day);
bool countdownAdd(char* list, size_t size, const char* name, int year, int month, int day, int picture);
// Removes entry `index` (0 first) of a '|' list.
bool listRemove(char* list, int index);
int listCount(const char* list);

// Birthdays within `within` sleeps (1 or more; today's is the clock's own
// greeting): the soonest one's name and sleeps. False if none.
bool birthdaySoon(const char* birthdays, int year, int month, int day, int within, char* name, size_t size, int* sleeps);

}  // namespace fx
