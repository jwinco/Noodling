#pragma once

#include "fx/touchfix.h"

// The watch's touch correction (Kids Puck update 6): fx::TouchCal, loaded
// once and saved as "touchCal". App applies it to every touch; the Touch
// check (TouchCheckPattern, 97) sets it.
namespace touchfix {

const fx::TouchCal& current();
void set(const fx::TouchCal& cal);  // and saves it
void reset();                       // back to no correction, saved

}  // namespace touchfix
