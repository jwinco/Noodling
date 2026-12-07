#pragma once

#include "fx/crew.h"
#include "fx/flight.h"
#include "fx/party.h"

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

  // Asks from the pattern back to the app, acted on after the frame.
  bool toggleSync = false;
  bool callCrew = false;
};
