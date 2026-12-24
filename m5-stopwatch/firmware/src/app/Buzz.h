#pragma once

#include "fx/buzz.h"

// Buzzes for messages and alerts (Party Puck update 65, copied from the
// Kids Puck's update 10): buzz::play(fx::Buzz::Twice). App calls service()
// once a frame to turn the motor on and off. Settings, Sound and beat,
// "Buzz for alerts" turns them all off.
namespace buzz {

void play(fx::Buzz b);
void service();
void setOn(bool on);
bool on();

}  // namespace buzz
