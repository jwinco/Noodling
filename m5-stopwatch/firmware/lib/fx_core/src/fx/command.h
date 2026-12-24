// Commands from the phone page. The page and the watch talk over Bluetooth in
// lines of text, one command to a line, which keeps them easy to read in a
// log and to type by hand in any Bluetooth terminal app:
//
//   next                    the next pattern
//   prev                    the previous one
//   pattern 12              pattern 12
//   bright 60               brightness, 0 to 100 percent
//   name Molly              the name the Name patterns show and the crew sees
//   crew B14                the crew code: watches with the same one are a crew
//   sync on | sync off      copy pattern changes with the crew
//   call                    call the crew: their watches show who is looking
//   time 1796000000 -420    the time now, seconds since 1970, and the minutes
//                           local time is ahead of UTC (Boise in winter: -420)
//   sets Fri 21:30 A @ B|Sat 1:00 C    the festival's set times, '|' between sets
//   flight WN 1234          the flight to follow into Boise; "flight" alone for any
//   wifi MyPhone|password   the network to look up flights through
//   ears 98                 the ear guard's calibration in dB (98 by default since update 56)
//   plane SWA1234 43.7 -116.4 9000 250 -1500 225 0
//                           a flight's position looked up by the phone, so the
//                           watch needs no Wi-Fi: call sign, latitude,
//                           longitude, feet, knots, feet a minute, heading,
//                           and 1 if on the ground (see fx::parsePlane)
//   lost Ann|208-555-0100|ann@x.com|Sparkle Camp 7:30 & E
//                           "if lost, return to": name, phone, email, camp
//   timer John 60           a countdown timer: a name (up to 10 letters) and minutes
//   bdays Molly 03-14|John 07-02   birthdays, month-day
//   meet Center Camp 2AM    a meet-up spot, sent to the crew
//   where 40.786 -119.206   where the watch is, for sunrise and sunset
//   bounce list             Bounce Sesh's history, a line a session
//   bounce note 0 1 so good the newest session (0) gets emoji 1 and a comment
//   shout                   this watch strobes, to be found
//   swarm pulse             a swarm cue for the whole crew (fx/swarm.h): pulse,
//                           wave, countdown, lighters, bees, or colour and a
//                           hue from 0 to 255 ("swarm colour 170"); the
//                           Santa Rampage's hohoho, snowstorm, sleigh,
//                           spell and a word number ("swarm spell 1" for
//                           RAMPAGE), rudolph and naughty with any number;
//                           the DJ booth's "swarm show 126" (every crew
//                           watch opens show 126) and "swarm dj 10" (a live
//                           command, fx::DjCommand)
//   lockcode ABBA           the lost lock's unlock code: 4 to 8 presses of A and
//                           B (fx/lock.h); "lockcode" alone clears it
//   unlock                  unlocks a locked watch
//   autolock 30             party mode: lock after this many minutes still
//                           with no phone; 0 for never
//   touchreset              undo the Settings Touch check's fix (update 56)
//   log / log clear         the watch log, or forget the saved crash (update 65)
//   speed                   the slowest moments since the start (update 67)
//   status                  ask the watch how it is set up
#pragma once

#include <cstddef>

namespace fx {

enum class CommandType {
  Unknown,
  Next,
  Previous,
  Pattern,
  Brightness,
  Name,
  Crew,
  Sync,
  Call,
  Time,
  Sets,
  Flight,
  Wifi,
  Ears,
  Plane,
  Lost,
  Timer,
  Birthdays,
  Meet,
  Where,
  Bounce,
  Shout,
  Status,
  Swarm,
  LockCode,
  Unlock,
  AutoLock,
  BtName,
  TouchReset,  // update 56
  Log,         // update 65
  Speed,       // update 67
};

struct Command {
  CommandType type = CommandType::Unknown;
  long long number = 0;   // Pattern, Brightness, Sync (1 on, 0 off), Time (seconds), Ears, Timer
                          // (minutes), Where (latitude in millionths of a degree), Swarm (the hue),
                          // AutoLock (minutes)
  long long number2 = 0;  // Time: minutes ahead of UTC; Where: longitude in millionths
  const char* text = "";  // what follows the word, for those that take words (BtName: "" for the default)
  const char* text2 = ""; // Wifi: the password
};

// Reads one command from `line`, which it may change (to split it into
// pieces) and which must outlive the command. Unknown or malformed commands
// come back as CommandType::Unknown.
Command parseCommand(char* line);

// Collects text arriving in pieces into whole lines.
class LineReader {
 public:
  static constexpr size_t kMaxLine = 2048;

  // Adds `size` bytes. Returns true when a line is complete; it is then in
  // line() until the next call. A line too long to hold is dropped whole.
  bool add(const char* data, size_t size, size_t* used);
  char* line() { return line_; }

 private:
  char buffer_[kMaxLine + 1] = "";
  char line_[kMaxLine + 1] = "";
  size_t length_ = 0;
  bool overflow_ = false;
};

}  // namespace fx
