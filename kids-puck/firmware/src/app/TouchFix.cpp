#include "app/TouchFix.h"

#include "platform/Platform.h"

namespace touchfix {
namespace {
constexpr char kKey[] = "touchCal";
// Update 18: the fix every watch starts with until its own Touch check is
// done (or after "Undo the touch fix"). Measured on the owner's watch with
// the Touch check: put its "t1,..." line here.
// Update 25: the average of the owner's two watches' Touch checks of 22
// December 2026, puck 1 "t1,0.8376,29.03,0.8709,12.65" and puck 2
// "t1,0.8590,25.90,0.8862,13.14".
// Only on the watch: the simulator's mouse lands where it points.
#ifdef ARDUINO
const fx::TouchCal kBaseline = {0.8483f, 27.47f, 0.8786f, 12.90f};
#else
const fx::TouchCal kBaseline = {};
#endif
fx::TouchCal cal = kBaseline;
bool loaded = false;

void load() {
  if (loaded) return;
  loaded = true;
  char text[64];
  if (platform::loadText(kKey, text, sizeof(text))) fx::touchCalDecode(text, &cal);
}
}  // namespace

const fx::TouchCal& current() {
  load();
  return cal;
}

void set(const fx::TouchCal& c) {
  loaded = true;
  cal = c;
  char text[64];
  fx::touchCalEncode(cal, text, sizeof(text));
  platform::saveText(kKey, text);
}

const fx::TouchCal& baseline() { return kBaseline; }

bool ownFix() {
  load();
  char text[64];
  fx::TouchCal own;
  return platform::loadText(kKey, text, sizeof(text)) && fx::touchCalDecode(text, &own);
}

void reset() {
  // Forget this watch's own fix: back to the built-in one.
  loaded = true;
  cal = kBaseline;
  platform::saveText(kKey, "");
}

}  // namespace touchfix
