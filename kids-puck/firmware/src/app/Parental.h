#pragma once

#include <cstddef>
#include <cstdint>

#include "fx/holiday.h"
#include "fx/parental.h"

struct PartyInfo;

// The Kids Puck's parental controls on the watch (update 4): the rules from
// the parents' phone page (fx/parental.h), today's play time, saved so a
// restart doesn't reset them, and the phone's "parent" commands. Party owns
// one; App asks it whether an app may open.
//
// Phone commands, each starting with the PIN ("parent 2468 daily 60"); with
// no PIN set yet, any PIN is taken and "pin" sets one:
//   pin 2468            a new PIN, 4 to 8 digits
//   daily 60            minutes of play a day; 0 for no limit
//   quiet 19:30 7:00    quiet hours (the screen lock times); "quiet off" for none
//   bedtime 19:30 7:00  the pet's bedtime and wake-up, and the sleepy look
//                       (update 13); "bedtime off" follows the quiet hours
//   restok 36,51        apps that still work while it rests
//   block 44,57         apps that never work; "block" alone for none
//   bonus 15            extra minutes today
//   lock                rest now, until "free"
//   free [30]           stop resting; in quiet hours, play for 30 minutes
//   reset               start today's count again
//   status              how it is set up (every command answers with this)
//   dusty               Dusty's status ("dusty ..." line); "dusty age 3"
//                       sets its age in days, "dusty fill" fills its needs,
//                       "dusty egg" starts again from an egg (update 5),
//                       "dusty name Sparkle" names it (update 13)
//   touchreset          undo the Touch check's correction (update 6)
//   battery             the battery test's results (update 19)
//   autooff 10|off      minutes still before it turns itself off (update 27)
//   name Bjorn          the child's name: on the clock, and the watch's
//                       Bluetooth name "Kids Puck Bjorn" (update 15)
//   bday add 12-24 Grandma   a birthday (update 23; up to 24); "bday del 2"
//                       removes the third, "bday clear" all; answers
//                       "parental bdays=Grandma 12-24|..."
//   count add 2027-01-06 school First day   a date to count down to (up to
//                       12; MM-DD for every year; the picture is one of
//                       fx::countPictureName's words); "count del 0",
//                       "count clear"; answers "parental counts=1:2027-...|..."
class Parental {
 public:
  void begin();
  // Once a frame: `app` is what is showing; `counts` whether that is play
  // time. Fills in PartyInfo's rest fields.
  void update(float dt, int app, bool counts, PartyInfo& info);
  // Whether `app` may open now.
  bool allows(int app) const;
  bool resting() const { return rest_ != fx::RestReason::None; }
  // A "parent ..." line from the phone (what follows "parent ").
  void obey(char* text, const PartyInfo& info);
  // A name the phone asked for (update 15), once, or nullptr. Party hands it
  // to App, which saves it.
  // Update 23: the birthdays and the grown-ups' countdown dates.
  // Update 27: minutes with nothing happening before it turns off (0 never).
  int autoOffMinutes() const { return autoOffMin_; }
  const char* birthdays() const { return birthdays_; }
  const char* countdowns() const { return dates_; }
  void setBirthdays(const char* list);
  const char* takeName() {
    if (!nameAsked_) return nullptr;
    nameAsked_ = false;
    return nameAsk_;
  }

 private:
  void saveRules();
  void saveDay();
  void sendStatus(const char* kidName);

  fx::ParentalRules rules_;
  fx::ParentalDay day_;
  fx::RestReason rest_ = fx::RestReason::None;
  float unsaved_ = 0.0f;  // play seconds not yet saved
  int minuteOfDay_ = 0;
  bool timeKnown_ = false;
  char nameAsk_[13] = "";
  char birthdays_[fx::kBirthdayListSize] = "";
  char dates_[fx::kCountdownListSize] = "";
  bool nameAsked_ = false;
  int autoOffMin_ = 10;
};
