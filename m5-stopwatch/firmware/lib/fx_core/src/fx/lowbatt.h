#pragma once

// Copied from the Kids Puck's update 43 (kids-puck/firmware/lib/fx_core/
// src/fx/lowbatt.h) into the Party Puck's update 70, unchanged below.

// Update 43 (the owner, 30 December 2026: "I want battery protection for
// kid pucks"). The puck's clock chip has no backup battery of its own,
// only a tiny capacitor (M5Unified's RTC code: "board_M5StopWatch: VBAT:
// 10 uF capacitor"), so when the battery runs completely flat the clock
// stops and the time is lost. So the puck turns itself off while a little
// charge is left: asleep, the clock chip keeps running on it.
//
// The reading must stay at or under the mark for a while (a single low
// reading, or the dip while the speaker plays, doesn't count), then a
// short warning, then off. Plugging it in at any point stops it.

namespace fx {

constexpr int kLowBattPct = 3;          // turn off at or under this
constexpr float kLowBattHold = 20.0f;   // seconds the reading must stay that low
constexpr float kLowBattWarn = 10.0f;   // seconds of the "charge me" picture

enum class LowBattState { Fine, Warning, TurnOff };

class LowBattery {
 public:
  // percent: the battery reading, -1 if unknown. charging: plugged in.
  // enabled: the grown-ups' switch.
  LowBattState update(float dt, int percent, bool charging, bool enabled) {
    if (!enabled || charging || percent < 0 || percent > kLowBattPct) {
      low_ = 0.0f;
      return state_ = LowBattState::Fine;
    }
    low_ += dt;
    if (low_ >= kLowBattHold + kLowBattWarn) return state_ = LowBattState::TurnOff;
    if (low_ >= kLowBattHold) return state_ = LowBattState::Warning;
    return state_ = LowBattState::Fine;
  }
  // How far through the warning, 0 to 1 (0 when not warning).
  float warning() const {
    if (state_ != LowBattState::Warning) return 0.0f;
    const float p = (low_ - kLowBattHold) / kLowBattWarn;
    return p < 0.0f ? 0.0f : p > 1.0f ? 1.0f : p;
  }
  void reset() { low_ = 0.0f, state_ = LowBattState::Fine; }

 private:
  float low_ = 0.0f;
  LowBattState state_ = LowBattState::Fine;
};

}  // namespace fx
