#pragma once

#include "app/Version.h"
#include "patterns/Pattern.h"

// Party Puck updates 65 and 67: copied from the Kids Puck (never shared).
// Settings, System checks, Watch log (Kids Puck update 29; the owner: "a
// background log running to watch for crashes", "something you can pull up
// on the watch to debug as you go"). Two pages, a tap swaps them:
//   Now: the trail of what the watch has done since it started, newest
//        first (platform::trail), refreshed as it goes.
//   Last crash: what was saved at the start after a crash or freeze
//        ("crashLog": version, reason, the crash area's task and calls, and
//        the trail that led there).
//   Speed (update 31): the slowest moments since the start (fx/slow.h,
//        the phone page's Speed check), a line each.
// Drag up and down to scroll. Hold A to go back, as everywhere. The phone
// page shows and downloads the same (the `log` and `speed` commands). In no menu; a tool,
// so not beat-reactive.
class WatchLogPattern : public Pattern {
 public:
  const char* name() const override { return PUCK_CAP " log"; }
  bool isCalm() const override { return true; }  // update 69: 30 frames a second
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  // The saved crash log ("" if none), and saving one at start.
  static constexpr const char* kCrashKey = "crashLog";
  // Update 31: which page the next open shows (Settings, System checks has
  // a row for each): 0 now, 1 last crash, 2 speed.
  static void openOn(int page) { startPage_ = page; }
  static constexpr int kPages = 3;

 private:
  void load();

  static constexpr int kTextSize = 2400;
  static constexpr int kMaxRows = 160;
  char text_[kTextSize] = "";
  // Rows: pieces of text_, cut to fit the screen's width.
  const char* rowAt_[kMaxRows] = {};
  int rowLen_[kMaxRows] = {};
  int rows_ = 0;
  static inline int startPage_ = 0;
  int page_ = 0;           // 0 now, 1 last crash, 2 speed
  float scroll_ = 0.0f;    // rows scrolled
  float refresh_ = 0.0f;   // seconds to the next refresh of "now"
  bool wasDown_ = false;
  float downY_ = 0.0f, downScroll_ = 0.0f;
  bool dragged_ = false;
};
