#pragma once

// The Party Puck update this firmware is. Shown on the welcome screen and
// copied by CI onto the installer page, so the two can be compared at a
// glance. Bump it with every update (CHANGELOG.md).
#define PARTY_PUCK_UPDATE 69
#define PARTY_PUCK_UPDATE_TEXT "Update 69"

// Which build this is, shown with the update number (update 45 named them):
// Molly's edition, TAP, or the B14 friend build. Since update 48 TAP is
// branded TAP throughout: the home menu's title, what the watch calls
// itself (PUCK_WORD, on screen and in phone alerts), its Bluetooth name and
// its crew code, so TAP watches are a crew of their own.
#if defined(TOTEM_MOLLY)
#define PARTY_PUCK_EDITION "Molly's edition"
#define PARTY_PUCK_HOME_TITLE "Molly's Puck"
#elif defined(TOTEM_TAP)
#define PARTY_PUCK_EDITION "TAP"
#define PARTY_PUCK_HOME_TITLE "TAP"
#else
#define PARTY_PUCK_EDITION "B14 friend build"
#define PARTY_PUCK_HOME_TITLE "Party Puck"
#endif
#ifdef TOTEM_TAP
#define PUCK_WORD "watch"
#define PUCK_WORDS "watches"
#define PUCK_CAP "Watch"  // at the start of a title (update 68)
#define PUCK_UPPER "WATCH"
#define PUCK_BLUETOOTH_PREFIX "TAP "
#define PUCK_CREW_CODE "TAP"
#define PUCK_CUES_WORD "Seasonal"  // the Rampage cues, renamed for TAP (update 49)
#else
#define PUCK_WORD "Puck"
#define PUCK_WORDS "Pucks"
#define PUCK_CAP "Puck"
#define PUCK_UPPER "PUCK"
#define PUCK_BLUETOOTH_PREFIX "Puck "
#define PUCK_CREW_CODE "B14"
#define PUCK_CUES_WORD "Rampage"
#endif
