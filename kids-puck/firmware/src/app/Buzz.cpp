#include "app/Buzz.h"

#include "platform/Platform.h"

namespace buzz {

namespace {
// Gentle: about 60% strength. Untested on a real watch; raise it if the
// buzzes can't be felt, lower it if they startle.
constexpr uint8_t kStrength = 150;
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
