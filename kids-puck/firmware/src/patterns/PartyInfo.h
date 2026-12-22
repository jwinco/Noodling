#pragma once

#include <cstdint>

#include "fx/bounce.h"
#include "fx/crew.h"
#include "fx/flight.h"
#include "fx/parental.h"
#include "fx/petlink.h"
#include "fx/party.h"
#include "fx/rampage.h"
#include "fx/timers.h"

// Water, drinks and gifts, counted on the Tally app.
namespace fx {
class PetLink;
}

struct Tally {
  int water = 0, drinks = 0, given = 0, got = 0;
};

// A message from the crew, kept for the Messages app.
struct InboxNote {
  char name[fx::kCrewNameLength + 1] = "";
  char text[fx::kMeetLength + 8] = "";
  float age = 0.0f;  // seconds since it came
};

// What the app knows for a night out, handed to every pattern each frame
// (FrameInfo::party). The app keeps all of it going whatever is showing: the
// crew list while the crew radio is on, the ear dose while the microphone is
// on, the dance points always.
// It is also where the system settings and status live (battery, Bluetooth,
// Wi-Fi, silent, theme), which the clock, the menus and Settings show.
struct PartyInfo {
  // Pet visits with the other kid's watch (Kids Puck update 8): the pet
  // screen reads it and asks it for visits, stickers and care.
  fx::PetLink* pets = nullptr;
  // Kids Puck parental controls (update 4, app/Parental.h): why the watch is
  // resting (fx::RestReason as a number, 0 not resting), play minutes left
  // today (-1 no limit), when quiet hours end (minutes after midnight, -1
  // not in them), and the rules.
  uint8_t rest = 0;
  int playLeft = -1;
  int wakeAt = -1;
  // Update 13: bedtime (the pet's own bedtime, or the quiet hours): the pet
  // sleeps and the clock and rest screen look sleepy.
  bool bedtime = false;
  // Update 15: the child's name ("" until one is set), for the phone's status.
  char kidName[13] = "";
  // Update 27: this watch's own code (the last of its radio address, as
  // "3F7A"), on the clock and in its Bluetooth name until a name is set.
  char puckCode[5] = "";
  const fx::ParentalRules* parental = nullptr;

  // The crew (fx/crew.h). The radio is on while sync is on or a pattern that
  // uses it is showing.
  const fx::Crew* crew = nullptr;
  // Everyone in the crew seen tonight, kept when they wander off (fx/rampage.h).
  const fx::Roster* roster = nullptr;

  // The ears and the dancing.
  const fx::EarGuard* ears = nullptr;
  bool earAlerts = false;  // calibrated on the phone page, so it warns
  const fx::DanceMeter* dance = nullptr;

  // The time, local, once known: from the clock chip or the phone page.
  bool timeKnown = false;
  int minuteOfWeek = 0;  // Sunday 00:00 is 0
  int hour = 0, minute = 0;

  // The festival's set times, as loaded from the phone page.
  const fx::SetTimes* sets = nullptr;

  // The flight tracker, while a pattern that uses the internet is showing.
  bool wifiSetUp = false;          // a network has been given on the phone page
  bool wifiConnected = false;
  const char* flight = "";         // the call sign followed; empty for any plane landing
  bool flightSeen = false;         // a position has come in
  float sinceFlightSeen = 0.0f;    // seconds
  fx::Aircraft plane;
  fx::Arrival arrival;
  bool landed = false;
  bool justLanded = false;         // true for the one frame the landing is seen

  bool viaPhone = false;           // positions are coming from the phone page, not Wi-Fi

  // The watch itself, for the clock face, the menus and Settings.
  int battery = -1;                // percent, -1 if unknown
  bool charging = false;
  bool phoneOn = true;             // Bluetooth on, so the phone page can connect
  bool phoneConnected = false;
  bool wifiAllowed = true;         // Boise Arrivals may use Wi-Fi
  bool silent = false;             // no pop-up alerts over the patterns
  bool lightTheme = false;         // menus and clock in light colours
  bool clock24 = false;            // 24-hour clock
  fx::LocalTime local;             // the date and time, when timeKnown
  int64_t localSeconds = 0;        // the same, as seconds since 1970

  // Lost and found.
  bool fallAlert = true;           // the fall alert is on (Settings)
  bool crewAlerts = false;         // the crew radio stays on for messages (Settings; off since update 19)
  bool lostMode = false;           // it fell and has lain still: show who to return it to
  float strobe = 0.0f;             // seconds left of strobing to be found
  const char* lostName = "";       // "If lost, return to", from the phone page
  const char* lostPhone = "";
  const char* lostEmail = "";
  const char* lostCamp = "";       // also shown on the clock

  // Help and messages.
  bool helpOn = false;             // this watch's owner has asked for help
  static constexpr int kInbox = 6;
  InboxNote inbox[kInbox];         // newest first
  int inboxCount = 0;
  const char* meet = "";           // the latest meet-up spot heard, or sent

  // Apps' own state, kept by the app so it outlasts switching away.
  fx::TimerList* timers = nullptr;
  fx::BounceLog* bounces = nullptr;
  Tally* tally = nullptr;
  int funLevel = 0;                // 0 (not set) to 11

  // The sky and the calendar, once the time is known.
  bool sunKnown = false;
  bool sunRiseNext = false;        // the next sun event is sunrise (else sunset)
  int sunMinutes = 0;              // minutes until it
  int sunAt = 0;                   // when, minutes after midnight
  float moon = 0.0f;               // fx::moonPhase()
  const char* birthday = "";       // whose birthday it is today, or ""
  // Update 23: holidays and countdowns (fx/holiday.h).
  int holiday = -2;                // today's fx::Holiday, -1 none, -2 not worked out yet
  const char* birthdaySoon = "";   // whose birthday is next within a week, or ""
  int soonSleeps = 0;              // sleeps until it
  const char* birthdays = "";      // the list ("Grandma 12-24|...")
  const char* countdowns = "";     // the grown-ups' dates ("1:2027-01-06:School|...")
  bool burnNight = false;
  bool july4 = false;
  bool batterySaver = true;        // dim when low (Settings)
  int backdrop = 0;                // behind the clock and menus: os::kBackdrops (update 13)
  int palette = 0;                 // os::kPalettes (update 13)
  bool fastCharge = false;         // Features, Fast charge (update 13): allowed
  bool fastCharging = false;       // charging at 425 mA right now (screen dimmed to keep it cool)
  // Features that can be switched off (Settings, Features).
  bool swarmCues = true;           // play the crew's swarm cues
  bool helpButton = true;          // holding A and B asks for help
  bool lostScreen = true;          // show "If lost" after a fall and a minute still
  bool waterReminder = true;       // Tally's hourly nudge to drink water
  bool easterEggs = true;          // the clock's surprises, the secret code, hot dog rain, ...
  bool followLeader = true;        // copy the crew leader's pattern
  bool flashlightKey = true;       // holding A on the Clock opens the Flashlight
  bool lostLock = true;            // lost mode locks the watch, once a code is set
  bool autoLock = false;           // party mode: lock when left still with no phone
  bool rampageCues = true;         // play the Santa Rampage cues (Ho Ho Ho, Snowstorm, ...)
  bool mistletoe = true;           // the Mistletoe app may drop mistletoe on two close Pucks
  bool spicyDares = true;          // Naughty Dares deals the spicy deck too
  bool newYearPopUp = true;        // the New Year countdown and cheer over every screen

  // New Year's Eve (fx/newyear.h), once the time is known.
  int newYearYear = 0;             // the year coming, or just come
  int newYearCount = -1;           // 10 to 0 in the last ten seconds (with the pop-up on), else -1
  float newYearFrac = 0.0f;        // seconds into the clock's current second
  float newYearCheer = 0.0f;       // seconds left of the midnight pop-up
  float newYearSince = 0.0f;       // seconds since it started

  // The lost lock (fx/lock.h).
  bool locked = false;             // only the owner's code or phone unlocks it
  bool lockCodeSet = false;        // a code has been chosen on the phone page
  int lockPresses = 0;             // presses so far, for dots on the screen
  float lockHint = 0.0f;           // seconds to keep showing "enter your code"
  bool lostByFall = true;          // lost mode came from a fall, not party mode
  int autoLockMinutes = 30;

  // The swarm's shared state (the rest is in `crew`: members' phases, tempos,
  // moods, the leader and the hot potato).
  float fireflyPhase = 0.0f;       // this watch's firefly clock, 0 to 1
  bool fireflyBlink = false;       // it blinked this frame
  int leader = -1;                 // the crew member leading, or -1
  bool leading = false;            // this watch leads
  bool following = false;          // this watch is following the leader now
  int mood = 0;                    // this watch's mood colour: 0 none, else 1 + hue * 254

  // A swarm cue playing now (fx/swarm.h), from this watch or the crew.
  int cue = 0;                     // fx::Cue; 0 for none
  int cueHue = 0;                  // Colour: 0 to 255
  float cueAge = 0.0f;             // seconds since it started
  int cueRank = 0, cueSize = 1;    // this watch's place in the crew's order, and how many
  const char* cueFrom = "";        // who started it
  // Asks from the pattern back to the app, acted on after the frame.
  bool toggleSync = false;
  bool callCrew = false;
  bool toggleHelp = false;
  int shoutMember = -1;            // strobe this crew member's watch
  int noteMember = -2;             // send noteIndex to this member, -1 for all
  int noteIndex = 0;
  bool timersChanged = false;
  bool tallyChanged = false;
  bool bounceAdded = false;        // a new session was added to the history
  int bounceSaved = -1;            // a session's emoji changed: its index, newest 0
  bool funChanged = false;
  int sendCue = 0;                 // start this swarm cue (fx::Cue) for the whole crew
  int sendCueHue = 0;
  bool toggleLead = false;         // start or stop leading
  bool followAgain = false;        // follow the leader again after leaving by hand
  bool startPotato = false;        // start a hot potato game, holding it
  bool throwPotato = false;        // throw the potato on
  bool moodChanged = false;        // `mood` was picked: send and save it
  int bpm = 0;                     // the tempo to tell the crew; set each frame by Heartbeat
};
