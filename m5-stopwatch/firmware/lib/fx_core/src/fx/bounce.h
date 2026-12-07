// Bounce Sesh: counting rhythmic thrusts or bounces from the motion sensor,
// rating a session, and keeping a history of them. No hardware or graphics
// dependencies, so it unit-tests on the host.
#pragma once

#include <cstddef>
#include <cstdint>

#include "fx/vec3.h"

namespace fx {

// Counts back-and-forth movements. It finds the main direction the watch is
// moving along (whichever way it is worn), and counts one each time the
// movement swings out past a threshold one way and then the other. The
// threshold follows how big the movements are, so small, quick ones and big,
// slow ones both count, while turning over or adjusting position does not.
class BounceCounter {
 public:
  static constexpr float kPauseAfter = 2.5f;  // seconds without a bounce

  void reset();
  void update(float dt, const Vec3& pull);

  int count() const { return count_; }
  float seconds() const { return seconds_; }      // since starting
  float pace() const;                             // bounces a minute, over the last 10 s
  float topPace() const { return topPace_; }
  float averagePace() const;                      // over the time spent moving
  float intensity() const;                        // 0 to 10, how hard
  float liveIntensity() const;                    // 0 to 10, the last few bounces
  float rhythm() const;                           // 0 to 10, how steady
  float longestRun() const { return longest_; }   // seconds without a pause
  bool paused() const { return sinceLast_ > kPauseAfter; }
  // True on the update that counted a bounce.
  bool bounced() const { return bounced_; }

 private:
  Vec3 steady_ = {0.0f, 1.0f, 0.0f};
  Vec3 axis_ = {0.0f, 1.0f, 0.0f};
  bool started_ = false;
  float size_ = 0.15f;    // recent swing, in g
  int side_ = 0;          // which way it last swung past the threshold
  float swingPeak_ = 0.0f;

  int count_ = 0;
  bool bounced_ = false;
  float seconds_ = 0.0f;
  float moving_ = 0.0f;    // seconds not paused
  float sinceLast_ = 1e9f;
  float run_ = 0.0f, longest_ = 0.0f;
  float topPace_ = 0.0f;
  float strength_ = 0.0f;  // sum of swings
  float live_ = 0.0f;
  // Gaps between bounces, for the rhythm (Welford's running variance).
  int gaps_ = 0;
  float gapMean_ = 0.0f, gapM2_ = 0.0f;
  // When the last bounces came, for the pace.
  static constexpr int kRecent = 64;
  float recent_[kRecent] = {};
  int recentCount_ = 0, recentAt_ = 0;
};

// One finished session.
struct BounceSession {
  int64_t start = 0;       // seconds since 1970, local time; 0 if the clock was not set
  int seconds = 0;
  int count = 0;
  int averagePace = 0;     // a minute
  int topPace = 0;
  int intensity = 0;       // 0 to 10
  int rhythm = 0;          // 0 to 10
  int longestRun = 0;      // seconds
  int rating = 0;          // 0 to 10
  int emoji = -1;          // kBounceEmojiCount of them; -1 for none
  char comment[41] = "";
};

constexpr int kBounceEmojiCount = 8;
// The emoji's name, for the phone page: heart, fire, star, laugh, wow, sweat,
// crown, hundred.
const char* bounceEmojiName(int emoji);

// The session so far, with its rating.
BounceSession finishSession(const BounceCounter& counter, int64_t start);
int rateSession(int seconds, int intensity, int rhythm, int averagePace);
const char* ratingWord(int rating);

// Writes a session as one line of text, and reads it back.
// Fields, by commas: start, seconds, count, average pace, top pace,
// intensity, rhythm, longest run, rating, emoji, then the comment.
size_t encodeSession(const BounceSession& s, char* out, size_t size);
bool decodeSession(const char* text, BounceSession* out);

// The history: the newest sessions, oldest dropped first.
class BounceLog {
 public:
  static constexpr int kMax = 40;

  void add(const BounceSession& s);
  void clear() { count_ = 0; }
  int count() const { return count_; }
  // Newest first: session(0) is the latest.
  const BounceSession& session(int i) const;
  BounceSession& session(int i);

  // Totals over the history.
  int totalSeconds() const;
  int totalCount() const;
  int bestRating() const;
  int bestCount() const;
  int longestSeconds() const;

 private:
  BounceSession sessions_[kMax];  // oldest first
  int count_ = 0;
};

}  // namespace fx
