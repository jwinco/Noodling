#include "app/TouchFix.h"

#include "platform/Platform.h"

namespace touchfix {
namespace {
constexpr char kKey[] = "touchCal";
fx::TouchCal cal;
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

void reset() { set(fx::TouchCal()); }

}  // namespace touchfix
