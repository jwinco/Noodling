#include "app/TouchFix.h"

#include "platform/Platform.h"

namespace touchfix {
namespace {
constexpr char kKey[] = "touchCal";
// Update 18: the fix every watch starts with until its own Touch check is
// done (or after "Undo the touch fix"). Measured on the owner's watch with
// the Touch check: put its "t1,..." line here. None yet (no correction).
const fx::TouchCal kBaseline = {};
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
