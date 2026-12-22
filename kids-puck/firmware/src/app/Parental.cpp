#include "fx/autooff.h"
#include "app/Parental.h"
#include "fx/slow.h"

#include "fx/name.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "app/TouchFix.h"
#include "app/Version.h"
#include "patterns/BatteryTestPattern.h"
#include "patterns/DustyPattern.h"
#include "patterns/PartyInfo.h"
#include "patterns/registry.h"
#include "platform/Platform.h"
#include "patterns/WatchLogPattern.h"

namespace {
constexpr char kRulesKey[] = "parRules";
constexpr char kDayKey[] = "parDay";
constexpr float kSaveEvery = 120.0f;  // seconds of play between saves

const char* reasonName(fx::RestReason r) {
  switch (r) {
    case fx::RestReason::TimeUp: return "timeup";
    case fx::RestReason::Quiet: return "quiet";
    case fx::RestReason::Parent: return "locked";
    case fx::RestReason::None: break;
  }
  return "none";
}

// The next word of `*p`, ended with a zero; *p moves past it.
char* word(char** p) {
  while (**p == ' ') ++*p;
  char* w = *p;
  while (**p && **p != ' ') ++*p;
  if (**p) *(*p)++ = '\0';
  return w;
}
}  // namespace

namespace {
constexpr char kBirthdaysKey[] = "bdays";  // the Party Puck's key, so old lists stay
constexpr char kDatesKey[] = "counts";
}  // namespace

void Parental::setBirthdays(const char* list) {
  std::snprintf(birthdays_, sizeof(birthdays_), "%s", list);
  platform::saveText(kBirthdaysKey, birthdays_);
}

void Parental::begin() {
  platform::loadText(kBirthdaysKey, birthdays_, sizeof(birthdays_));
  platform::loadText(kDatesKey, dates_, sizeof(dates_));
  fx::parentalDefaults(rules_);
  autoOffMin_ = platform::loadSetting("autoOff", fx::kAutoOffDefaultMin);
  char text[160];
  if (platform::loadText(kRulesKey, text, sizeof(text))) fx::parentalDecodeRules(text, rules_);
  if (platform::loadText(kDayKey, text, sizeof(text))) fx::parentalDecodeDay(text, day_);
}

void Parental::saveRules() {
  char text[160];
  fx::parentalEncodeRules(rules_, text, sizeof(text));
  platform::saveText(kRulesKey, text);
}

void Parental::saveDay() {
  char text[80];
  fx::parentalEncodeDay(day_, text, sizeof(text));
  platform::saveText(kDayKey, text);
  unsaved_ = 0.0f;
}

void Parental::update(float dt, int app, bool counts, PartyInfo& info) {
  timeKnown_ = info.timeKnown;
  minuteOfDay_ = info.hour * 60 + info.minute;
  if (info.timeKnown) {
    const int today = static_cast<int>(info.localSeconds / 86400);
    if (today != day_.day) {
      fx::parentalNewDay(day_, today);
      saveDay();
    }
  }
  // Play time: not the Clock, the rest screen, or what still works while
  // resting (the Flashlight).
  if (counts && app != static_cast<int>(kClockApp) && app != static_cast<int>(kRestApp) && !fx::parentalBit(rules_.restOk, app) &&
      rules_.dailyMinutes > 0) {
    fx::parentalCount(day_, dt);
    unsaved_ += dt;
  }
  const fx::RestReason was = rest_;
  rest_ = fx::parentalRest(rules_, day_, timeKnown_, minuteOfDay_);
  if (unsaved_ > kSaveEvery || (rest_ != was && unsaved_ > 0.0f)) saveDay();
  info.rest = static_cast<uint8_t>(rest_);
  info.playLeft = fx::parentalMinutesLeft(rules_, day_);
  info.wakeAt = rest_ == fx::RestReason::Quiet ? rules_.quietTo : -1;
  info.bedtime = fx::parentalBedtime(rules_, timeKnown_, minuteOfDay_);
  info.parental = &rules_;
}

bool Parental::allows(int app) const {
  if (app == static_cast<int>(kClockApp) || app == static_cast<int>(kRestApp)) return true;
  return fx::parentalAllows(rules_, rest_, app);
}

void Parental::obey(char* text, const PartyInfo& info) {
  char* p = text;
  const char* pin = word(&p);
  if (!fx::parentalPinOk(rules_, pin)) {
    platform::phoneWrite("parental error=Wrong PIN");
    return;
  }
  const char* what = word(&p);
  bool rulesChanged = false, dayChanged = false;
  const char* error = nullptr;
  if (std::strcmp(what, "pin") == 0) {
    const char* fresh = word(&p);
    const size_t n = std::strlen(fresh);
    bool digits = n >= 4 && n <= static_cast<size_t>(fx::kParentalPinMax);
    for (size_t i = 0; i < n; ++i) digits = digits && fresh[i] >= '0' && fresh[i] <= '9';
    if (digits) {
      std::snprintf(rules_.pin, sizeof(rules_.pin), "%s", fresh);
      rulesChanged = true;
    } else {
      error = "The PIN must be 4 to 8 digits";
    }
  } else if (std::strcmp(what, "daily") == 0) {
    const int m = std::atoi(word(&p));
    if (m >= 0 && m <= 24 * 60) {
      rules_.dailyMinutes = m;
      rulesChanged = true;
    } else {
      error = "Minutes from 0 to 1440";
    }
  } else if (std::strcmp(what, "quiet") == 0) {
    const char* from = word(&p);
    const char* to = word(&p);
    int a = 0, b = 0;
    if (std::strcmp(from, "off") == 0) {
      rules_.quietFrom = rules_.quietTo = -1;
      rulesChanged = true;
    } else if (fx::parentalParseClock(from, &a) && fx::parentalParseClock(to, &b) && a != b) {
      rules_.quietFrom = a, rules_.quietTo = b;
      rulesChanged = true;
    } else {
      error = "Quiet hours look like 19:30 7:00";
    }
  } else if (std::strcmp(what, "bedtime") == 0) {  // update 13: the pet's bedtime
    const char* from = word(&p);
    const char* to = word(&p);
    int a = 0, b = 0;
    if (std::strcmp(from, "off") == 0) {
      rules_.bedFrom = rules_.bedTo = -1;
      rulesChanged = true;
    } else if (fx::parentalParseClock(from, &a) && fx::parentalParseClock(to, &b) && a != b) {
      rules_.bedFrom = a, rules_.bedTo = b;
      rulesChanged = true;
    } else {
      error = "Bedtime looks like 19:30 7:00";
    }
  } else if (std::strcmp(what, "restok") == 0 || std::strcmp(what, "block") == 0) {
    uint8_t* bits = what[0] == 'r' ? rules_.restOk : rules_.blocked;
    if (fx::parentalParseApps(p, bits)) {
      rulesChanged = true;
    } else {
      error = "App numbers, separated by commas";
    }
  } else if (std::strcmp(what, "bonus") == 0) {
    const int m = std::atoi(word(&p));
    if (m > 0 && m <= 600) {
      day_.bonusMinutes += m;
      dayChanged = true;
    } else {
      error = "Bonus minutes from 1 to 600";
    }
  } else if (std::strcmp(what, "lock") == 0) {
    day_.parentLock = true;
    dayChanged = true;
  } else if (std::strcmp(what, "free") == 0) {
    day_.parentLock = false;
    const int m = std::atoi(word(&p));
    if (m > 0 && timeKnown_) fx::parentalFree(day_, minuteOfDay_, m);
    dayChanged = true;
  } else if (std::strcmp(what, "reset") == 0) {
    day_.usedSeconds = 0.0f;
    day_.bonusMinutes = 0;
    dayChanged = true;
  } else if (std::strcmp(what, "name") == 0) {  // update 15: "name Bjorn"
    while (*p == ' ') ++p;
    if (fx::cleanName(p, nameAsk_)) {
      nameAsked_ = true;
      // The status below should already say the new name.
      PartyInfo shown = info;
      std::snprintf(shown.kidName, sizeof(shown.kidName), "%s", nameAsk_);
      rest_ = fx::parentalRest(rules_, day_, timeKnown_, minuteOfDay_);
      sendStatus(shown.kidName);
      return;
    }
    error = "A name of 1 to 12 letters";
  } else if (std::strcmp(what, "bday") == 0 || std::strcmp(what, "count") == 0) {
    // Update 23: birthdays and countdown dates.
    const bool bday = what[0] == 'b';
    char* list = bday ? birthdays_ : dates_;
    const size_t size = bday ? sizeof(birthdays_) : sizeof(dates_);
    const char* sub = word(&p);
    bool changed = false;
    if (std::strcmp(sub, "add") == 0) {
      const char* date = word(&p);
      int y = 0, m = 0, d = 0;
      const int got = std::sscanf(date, "%d-%d-%d", &y, &m, &d);
      if (got == 2) d = m, m = y, y = 0;
      int pic = 0;
      if (!bday) {
        pic = fx::countPictureOf(word(&p));
        if (pic < 0) pic = 0;
      }
      while (*p == ' ') ++p;
      const bool ok = (got == 2 || (got == 3 && !bday)) &&
                      (bday ? fx::birthdayAdd(list, size, p, m, d) : fx::countdownAdd(list, size, p, y, m, d, pic));
      if (ok) {
        changed = true;
      } else {
        error = bday ? "Birthday: a name and a date (up to 24)" : "Countdown: a name and a date (up to 12)";
      }
    } else if (std::strcmp(sub, "del") == 0) {
      changed = fx::listRemove(list, std::atoi(word(&p)));
    } else if (std::strcmp(sub, "clear") == 0) {
      list[0] = '\0';
      changed = true;
    }
    if (changed) platform::saveText(bday ? kBirthdaysKey : kDatesKey, list);
    if (error == nullptr) {
      char line[fx::kBirthdayListSize + 24];
      std::snprintf(line, sizeof(line), "parental %s=%s", bday ? "bdays" : "counts", list);
      platform::phoneWrite(line);
      return;
    }
  } else if (std::strcmp(what, "touchreset") == 0) {
    // Update 6: undo the Touch check's correction from the phone.
    touchfix::reset();
    platform::phoneWrite("parental touch=reset");
  } else if (std::strcmp(what, "touch") == 0) {
    // Update 18: read this watch's touch fix, to build it into every watch.
    char line[96], code[64];
    fx::touchCalEncode(touchfix::current(), code, sizeof(code));
    std::snprintf(line, sizeof(line), "parental touch=%s|own=%d", code, touchfix::ownFix() ? 1 : 0);
    platform::phoneWrite(line);
  } else if (std::strcmp(what, "speed") == 0) {
    // Update 26: the slowest moments since start (fx/slow.h), to find the lag.
    char line[240], stats[200];
    fx::slowLine(stats, sizeof(stats));
    std::snprintf(line, sizeof(line), "parental speed=%s", stats);
    platform::phoneWrite(line);
  } else if (std::strcmp(what, "log") == 0) {
    // Update 29: the watch log for the phone page (Show, Download): the
    // crash saved at the last start after a crash or freeze, then the
    // trail of this run. "log clear" forgets the saved crash.
    if (std::strcmp(word(&p), "clear") == 0) {
      platform::saveText(WatchLogPattern::kCrashKey, "");
      platform::phoneWrite("parental crashlog=");
    } else {
      constexpr size_t kLine = 2600, kText = 2400;
      static char* line = static_cast<char*>(platform::allocLarge(kLine, 1));  // PSRAM, kept
      static char* text = static_cast<char*>(platform::allocLarge(kText, 1));
      if (line != nullptr && text != nullptr) {
        if (!platform::loadText(WatchLogPattern::kCrashKey, text, kText)) text[0] = '\0';
        std::snprintf(line, kLine, "parental crashlog=%s", text);
        platform::phoneWrite(line);
        platform::trailNow(text, kText);
        std::snprintf(line, kLine, "parental trail=%s|ver=%s|up=%u", text, PARTY_PUCK_UPDATE_TEXT,
                      static_cast<unsigned>(platform::millis() / 1000));
        platform::phoneWrite(line);
      }
    }
  } else if (std::strcmp(what, "autooff") == 0) {
    // Update 27: turn off after this many minutes with nothing happening.
    const char* m = word(&p);
    const int n = std::strcmp(m, "off") == 0 ? 0 : std::atoi(m);
    if ((n == 0 && std::strcmp(m, "off") != 0 && std::strcmp(m, "0") != 0) || n < 0 || n > 120) {
      error = "Minutes, 1 to 120, or off";
    } else {
      autoOffMin_ = n;
      platform::saveSetting("autoOff", n);
    }
  } else if (std::strcmp(what, "battery") == 0) {
    // Update 19: the battery test's results (Settings, Battery).
    char line[240], saved[200];
    BatteryTestPattern::savedLine(saved, sizeof(saved));
    std::snprintf(line, sizeof(line), "parental battery=%s", saved);
    platform::phoneWrite(line);
  } else if (std::strcmp(what, "dusty") == 0) {
    // Update 5: Dusty's grown-ups controls, moved here from the watch.
    const char* sub = word(&p);
    if (std::strcmp(sub, "age") == 0) {
      const char* days = word(&p);
      char* end = nullptr;
      const float d = static_cast<float>(std::strtod(days, &end));
      if (days[0] != '\0' && *end == '\0' && d >= 0.0f && d <= 365.0f) {
        DustyPattern::setAgeDays(d);
      } else {
        error = "Age in days, 0 to 365";
      }
    } else if (std::strcmp(sub, "fill") == 0) {
      DustyPattern::fillUp();
    } else if (std::strcmp(sub, "egg") == 0) {
      DustyPattern::newEgg();
    } else if (std::strcmp(sub, "name") == 0) {  // update 13: "dusty name Sparkle"
      while (*p == ' ') ++p;
      DustyPattern::setPetName(p);
    } else if (std::strcmp(sub, "kind") == 0) {  // update 16: "dusty kind paws", "lady" (update 20), "timber" (update 21), "woodies" (update 22) or "dusty"
      const char* k = word(&p);
      if (std::strcmp(k, "paws") == 0) {
        DustyPattern::setCreature(1);
      } else if (std::strcmp(k, "lady") == 0) {  // update 20: Bjorn's cat
        DustyPattern::setCreature(2);
      } else if (std::strcmp(k, "timber") == 0) {  // update 21: the family's dog
        DustyPattern::setCreature(3);
      } else if (std::strcmp(k, "woodies") == 0) {  // update 22: the family's black cat
        DustyPattern::setCreature(4);
      } else if (std::strcmp(k, "dusty") == 0) {
        DustyPattern::setCreature(0);
      } else {
        error = "Pet kind: woodies, timber, lady, paws or dusty";
      }
    } else if (sub[0] != '\0') {
      error = "Unknown Dusty command";
    }
    if (error) {
      char line[80];
      std::snprintf(line, sizeof(line), "parental error=%s", error);
      platform::phoneWrite(line);
    }
    char line[240];
    DustyPattern::phoneStatus(line, sizeof(line));
    platform::phoneWrite(line);
    return;
  } else if (what[0] != '\0' && std::strcmp(what, "status") != 0) {
    error = "Unknown parent command";
  }
  if (rulesChanged) saveRules();
  if (dayChanged) saveDay();
  rest_ = fx::parentalRest(rules_, day_, timeKnown_, minuteOfDay_);
  if (error) {
    char line[80];
    std::snprintf(line, sizeof(line), "parental error=%s", error);
    platform::phoneWrite(line);
  }
  sendStatus(info.kidName);
}

void Parental::sendStatus(const char* kidName) {
  char restOk[120], blocked[120], line[400];
  fx::parentalFormatApps(rules_.restOk, restOk, sizeof(restOk));
  fx::parentalFormatApps(rules_.blocked, blocked, sizeof(blocked));
  char quiet[16] = "off";
  if (rules_.quietFrom >= 0) {
    std::snprintf(quiet, sizeof(quiet), "%d:%02d-%d:%02d", rules_.quietFrom / 60, rules_.quietFrom % 60,
                  rules_.quietTo / 60, rules_.quietTo % 60);
  }
  char bed[16] = "off";
  if (rules_.bedFrom >= 0) {
    std::snprintf(bed, sizeof(bed), "%d:%02d-%d:%02d", rules_.bedFrom / 60, rules_.bedFrom % 60, rules_.bedTo / 60,
                  rules_.bedTo % 60);
  }
  std::snprintf(line, sizeof(line),
                "parental pin=%d|daily=%d|used=%d|bonus=%d|left=%d|quiet=%s|bed=%s|restok=%s|block=%s|rest=%s|clock=%d|name=%s|ver=%d|autooff=%d",
                rules_.pin[0] ? 1 : 0, rules_.dailyMinutes, static_cast<int>(day_.usedSeconds / 60.0f),
                day_.bonusMinutes, fx::parentalMinutesLeft(rules_, day_), quiet, bed, restOk, blocked,
                reasonName(rest_), timeKnown_ ? 1 : 0, kidName, PARTY_PUCK_UPDATE, autoOffMin_);  // ver: update 20
  platform::phoneWrite(line);
  // The apps, group by group, for the page's lists.
  for (const Category& c : allCategories()) {
    int n = std::snprintf(line, sizeof(line), "kidapps %s", c.name);
    for (size_t app : c.apps) {
      n += std::snprintf(line + n, sizeof(line) - n, "|%u:%s", static_cast<unsigned>(app), allPatterns()[app]->name());
      if (n > static_cast<int>(sizeof(line)) - 40) break;
    }
    platform::phoneWrite(line);
  }
}
