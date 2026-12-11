#pragma once

// The Party Puck update this firmware is. Shown on the welcome screen and
// copied by CI onto the installer page, so the two can be compared at a
// glance. Bump it with every update (CHANGELOG.md).
#define PARTY_PUCK_UPDATE 44
#define PARTY_PUCK_UPDATE_TEXT "Update 44"

// Molly's own edition (TOTEM_MOLLY) says so under the update number.
#ifdef TOTEM_MOLLY
#define PARTY_PUCK_EDITION "Molly's edition"
#else
#define PARTY_PUCK_EDITION ""
#endif
