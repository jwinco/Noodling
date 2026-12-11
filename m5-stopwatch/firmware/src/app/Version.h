#pragma once

// The Party Puck update this firmware is. Shown on the welcome screen and
// copied by CI onto the installer page, so the two can be compared at a
// glance. Bump it with every update (CHANGELOG.md).
#define PARTY_PUCK_UPDATE 46
#define PARTY_PUCK_UPDATE_TEXT "Update 46"

// Which build this is, shown with the update number (update 45 named them):
// Molly's edition, the TAP friend build, or the B14 friend build.
#if defined(TOTEM_MOLLY)
#define PARTY_PUCK_EDITION "Molly's edition"
#elif defined(TOTEM_TAP)
#define PARTY_PUCK_EDITION "TAP friend build"
#else
#define PARTY_PUCK_EDITION "B14 friend build"
#endif
