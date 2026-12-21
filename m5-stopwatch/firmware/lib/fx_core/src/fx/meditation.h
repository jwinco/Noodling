#pragma once

// Molly's Meditate (update 51): her record of sittings, the prompts shown
// while she sits, and the bell. No hardware or graphics, so it is tested.
//
// A sitting of at least kMinSittingSeconds counts. Days are local calendar
// days (fx::daysFromCivil), so the streak is how many days in a row ending
// today or yesterday had a sitting. With the time unknown (day < 0), a
// sitting still adds to the totals but leaves the streak alone.
#include <cstddef>
#include <cstdint>

namespace fx {

constexpr int kMinSittingSeconds = 30;
constexpr int kMeditationMaxMinutes = 60;

struct MeditationLog {
  int64_t lastDay = -1;   // the day of the newest sitting that knew the date
  int streak = 0;         // days in a row up to lastDay
  int best = 0;           // the longest streak
  int64_t totalSeconds = 0;
  int sittings = 0;
};

// Adds a sitting of `seconds` on `day` (or -1 when the date isn't known).
// Returns false, and changes nothing, if it was too short to count.
bool meditationRecord(MeditationLog& log, int64_t day, int seconds);

// The streak as of `today`: kept if the last sitting was today or
// yesterday, else 0. With the date unknown (today < 0), the saved streak.
int meditationStreak(const MeditationLog& log, int64_t today);

// Whole minutes sat, all time.
int meditationMinutes(const MeditationLog& log);

// The save line and back. A line that doesn't read leaves `log` empty.
void formatMeditationLog(const MeditationLog& log, char* out, size_t size);
bool parseMeditationLog(const char* text, MeditationLog& log);

// The lengths to choose from, 1 to 60 minutes: every minute up to 10, then
// every 5. `step` moves one along (wrapping round).
int meditationNextLength(int minutes, int step);

// The prompts shown, one at a time, while she sits.
int meditationPromptCount();
const char* meditationPrompt(int i);

// A singing bowl: a few slowly beating partials that ring and fade, drawn
// as signed 8-bit samples at kChirpRate. `seconds` long (at most what fits
// in `max`); `strike` 0 is the soft start bell, 1 the full end bell.
size_t renderBowl(int8_t* out, size_t max, float seconds, float strike);

}  // namespace fx
