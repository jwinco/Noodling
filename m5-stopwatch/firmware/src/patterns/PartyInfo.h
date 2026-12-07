#pragma once

#include <cstdint>

#include "fx/bounce.h"
#include "fx/crew.h"
#include "fx/flight.h"
#include "fx/party.h"
#include "fx/timers.h"

// Water, drinks and gifts, counted on the Tally app.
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
  // The crew (fx/crew.h). The radio is on while sync is on or a pattern that
  // uses it is showing.
  const fx::Crew* crew = nullptr;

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
  bool crewAlerts = true;          // the crew radio stays on for messages (Settings)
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
  bool burnNight = false;
  bool july4 = false;
  bool batterySaver = true;        // dim when low (Settings)
  // Features that can be switched off (Settings, Features).
  bool swarmCues = true;           // play the crew's swarm cues
  bool helpButton = true;          // holding A and B asks for help
  bool lostScreen = true;          // show "If lost" after a fall and a minute still
  bool waterReminder = true;       // Tally's hourly nudge to drink water
  bool easterEggs = true;          // the clock's surprises, the secret code, hot dog rain, ...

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
};
