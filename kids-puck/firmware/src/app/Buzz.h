#pragma once

#include "fx/buzz.h"

// The Kids Puck's gentle buzzes (update 10), for anything to start:
// buzz::play(fx::Buzz::Twice). App calls service() once a frame to turn the
// motor on and off. The Buzz switch in Settings, Features turns them all off.
namespace buzz {

void play(fx::Buzz b);
void service();
void setOn(bool on);
bool on();

}  // namespace buzz
