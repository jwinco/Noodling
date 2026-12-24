#pragma once

#include "patterns/Pattern.h"

// Party Puck update 65: copied from the Kids Puck (never shared).
// Settings, System checks, Watch log (Kids Puck update 29; the owner: "a
// background log running to watch for crashes", "something you can pull up
// on the watch to debug as you go"). Two pages, a tap swaps them:
//   Now: the trail of what the watch has done since it started, newest
//        first (platform::trail), refreshed as it goes.
//   Last crash: what was saved at the start after a crash or freeze
//        ("crashLog": version, reason, the crash area's task and calls, and
//        the trail that led there).
// Drag up and down to scroll. Hold A to go back, as everywhere. The phone
// page shows and downloads the same (the `log` command). In no menu; a tool,
// so not beat-reactive.
class WatchLogPattern : public Pattern {
 public:
  const char* name() const override { return "Watch log"; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  // The saved crash log ("" if none), and saving one at start.
  static constexpr const char* kCrashKey = "crashLog";

 private:
  void load();

  static constexpr int kTextSize = 2400;
  static constexpr int kMaxRows = 160;
  char text_[kTextSize] = "";
  // Rows: pieces of text_, cut to fit the screen's width.
  const char* rowAt_[kMaxRows] = {};
  int rowLen_[kMaxRows] = {};
  int rows_ = 0;
  int page_ = 0;           // 0 now, 1 last crash
  float scroll_ = 0.0f;    // rows scrolled
  float refresh_ = 0.0f;   // seconds to the next refresh of "now"
  bool wasDown_ = false;
  float downY_ = 0.0f, downScroll_ = 0.0f;
  bool dragged_ = false;
};
