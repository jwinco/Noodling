#pragma once

#include "fx/touchfix.h"

// The watch's touch correction (Party Puck update 56, from the Kids Puck): fx::TouchCal, loaded
// once and saved as "touchCal". App applies it to every touch; the Touch
// check (TouchCheckPattern, 132) sets it.
namespace touchfix {

const fx::TouchCal& current();
void set(const fx::TouchCal& cal);  // and saves it
void reset();                       // back to the built-in fix, saved
// Update 61: the built-in fix every watch starts with (from the Kids Puck),
// and whether this watch has saved its own (which already includes it).
const fx::TouchCal& baseline();
bool ownFix();

}  // namespace touchfix
