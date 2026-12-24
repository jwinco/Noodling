#include "app/Buzz.h"

#include "platform/Platform.h"

namespace buzz {

namespace {
// Party Puck update 65 (copied from the Kids Puck, never shared): strong
// enough to feel at a loud party, about 85%. The Kids Puck uses 150 (60%).
// Untested on a real watch; lower it if it startles.
constexpr uint8_t kStrength = 220;
fx::BuzzPlayer player;
bool buzzOn = true;
bool motorOn = false;

float now() { return static_cast<float>(platform::millis()) / 1000.0f; }
}  // namespace

void play(fx::Buzz b) {
  if (!buzzOn) return;
  player.start(b, now());
}

void service() {
  const bool want = buzzOn && player.on(now());
  if (want != motorOn) {
    motorOn = want;
    platform::vibrate(want ? kStrength : 0);
  }
}

void setOn(bool turnOn) {
  buzzOn = turnOn;
  if (!turnOn) {
    player.stop();
    service();
  }
}

bool on() { return buzzOn; }

}  // namespace buzz
