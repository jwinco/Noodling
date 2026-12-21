#pragma once

#include "fx/touchfix.h"

// The watch's touch correction (Kids Puck update 6): fx::TouchCal, loaded
// once and saved as "touchCal". App applies it to every touch; the Touch
// check (TouchCheckPattern, 97) sets it.
namespace touchfix {

const fx::TouchCal& current();
void set(const fx::TouchCal& cal);  // and saves it
void reset();                       // forget this watch's own fix: back to the baseline
// Update 18: the built-in fix every watch starts with, and whether this
// watch has its own (from its Touch check).
const fx::TouchCal& baseline();
bool ownFix();

}  // namespace touchfix
