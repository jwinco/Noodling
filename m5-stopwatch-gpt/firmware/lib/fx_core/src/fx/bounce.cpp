#include "fx/bounce.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace fx {

namespace {

constexpr float kMinGap = 0.15f;  // seconds: no more than 400 a minute

float clamp10(float v) { return v < 0.0f ? 0.0f : (v > 10.0f ? 10.0f : v); }

// How hard a swing was, 0 to 10: a tenth of a g is gentle, a g is wild.
float strengthOf(float swing) { return clamp10((swing - 0.05f) / 0.95f * 10.0f); }

}  // namespace

void BounceCounter::reset() { *this = BounceCounter(); }

void BounceCounter::update(float dt, const Vec3& pull) {
  bounced_ = false;
  if (!(dt > 0.0f)) return;
  if (!started_) {
    steady_ = pull;
    started_ = true;
  }
  seconds_ += dt;
  sinceLast_ += dt;
  if (!paused()) moving_ += dt;

  // The movement is the pull less its slow average (gravity, and how the
  // watch is tilted).
  steady_ += (pull - steady_) * (1.0f - std::exp(-dt / 0.7f));
  const Vec3 move = pull - steady_;
  // The main direction of movement, whichever way round: an average of the
  // movement, each flipped to point the same way as the average so far.
  const float along = dot(move, axis_);
  axis_ = normalize(axis_ + move * ((along >= 0.0f ? 1.0f : -1.0f) * (1.0f - std::exp(-dt / 0.8f))));
  const float signal = dot(move, axis_);

  // Out past the threshold one way, then the other, is one bounce.
  const float threshold = std::fmax(0.06f, size_ * 0.35f);
  swingPeak_ = std::fmax(swingPeak_, std::fabs(signal));
  if (signal > threshold && side_ <= 0) {
    if (side_ < 0) {
      if (sinceLast_ >= kMinGap) {
        // A bounce.
        const float gap = sinceLast_;
        if (gap < kPauseAfter && count_ > 0) {
          ++gaps_;
          const float d = gap - gapMean_;
          gapMean_ += d / gaps_;
          gapM2_ += d * (gap - gapMean_);
          run_ += gap;
          if (run_ > longest_) longest_ = run_;
        } else {
          run_ = 0.0f;
        }
        ++count_;
        bounced_ = true;
        sinceLast_ = 0.0f;
        strength_ += strengthOf(swingPeak_);
        live_ += (strengthOf(swingPeak_) - live_) * 0.3f;
        size_ += (swingPeak_ - size_) * 0.3f;
        recent_[recentAt_] = seconds_;
        recentAt_ = (recentAt_ + 1) % kRecent;
        if (recentCount_ < kRecent) ++recentCount_;
        const float p = pace();
        if (p > topPace_) topPace_ = p;
      }
      swingPeak_ = 0.0f;
    }
    side_ = 1;
  } else if (signal < -threshold && side_ >= 0) {
    side_ = -1;
  }
  if (sinceLast_ > kPauseAfter) {
    run_ = 0.0f;
    live_ *= std::exp(-dt / 1.0f);
  }
}

float BounceCounter::pace() const {
  // Bounces in the last 10 seconds, as a rate a minute.
  int n = 0;
  float first = seconds_;
  for (int i = 0; i < recentCount_; ++i) {
    if (recent_[i] > seconds_ - 10.0f) {
      ++n;
      if (recent_[i] < first) first = recent_[i];
    }
  }
  if (n < 3) return 0.0f;
  const float span = std::fmax(seconds_ - first, 2.0f);
  return (n - 1) * 60.0f / span;
}

float BounceCounter::averagePace() const { return moving_ > 1.0f ? count_ * 60.0f / moving_ : 0.0f; }

float BounceCounter::intensity() const { return count_ > 0 ? strength_ / count_ : 0.0f; }

float BounceCounter::liveIntensity() const { return live_; }

float BounceCounter::rhythm() const {
  if (gaps_ < 4 || gapMean_ <= 0.0f) return 0.0f;
  const float spread = std::sqrt(gapM2_ / gaps_) / gapMean_;  // 0 for a metronome
  return clamp10(10.0f * (1.0f - spread * 2.0f));
}

int rateSession(int seconds, int intensity, int rhythm, int averagePace) {
  const float minutes = seconds / 60.0f;
  const float length = std::fmin(minutes / 15.0f, 1.0f);
  const float pace = std::fmin(averagePace / 120.0f, 1.0f);
  const float score = 3.0f * length + 0.3f * intensity + 0.2f * rhythm + 2.0f * pace;
  return static_cast<int>(std::lround(clamp10(score)));
}

const char* ratingWord(int rating) {
  if (rating >= 10) return "LEGENDARY";
  if (rating >= 8) return "On fire";
  if (rating >= 6) return "Hot";
  if (rating >= 4) return "Solid";
  if (rating >= 2) return "Warm-up";
  return "Just stretching";
}

const char* bounceEmojiName(int emoji) {
  static const char* const kNames[kBounceEmojiCount] = {"heart", "fire", "star", "laugh",
                                                        "wow",   "sweat", "crown", "hundred"};
  return emoji >= 0 && emoji < kBounceEmojiCount ? kNames[emoji] : "";
}

BounceSession finishSession(const BounceCounter& c, int64_t start) {
  BounceSession s;
  s.start = start;
  s.seconds = static_cast<int>(c.seconds());
  s.count = c.count();
  s.averagePace = static_cast<int>(std::lround(c.averagePace()));
  s.topPace = static_cast<int>(std::lround(c.topPace()));
  s.intensity = static_cast<int>(std::lround(c.intensity()));
  s.rhythm = static_cast<int>(std::lround(c.rhythm()));
  s.longestRun = static_cast<int>(c.longestRun());
  s.rating = rateSession(s.seconds, s.intensity, s.rhythm, s.averagePace);
  return s;
}

size_t encodeSession(const BounceSession& s, char* out, size_t size) {
  // Commas in the comment would break the fields; they become semicolons.
  char comment[sizeof(s.comment)];
  std::snprintf(comment, sizeof(comment), "%s", s.comment);
  for (char* c = comment; *c != '\0'; ++c) {
    if (*c == ',' || *c == '|' || *c == '\n') *c = ';';
  }
  const int n = std::snprintf(out, size, "%lld,%d,%d,%d,%d,%d,%d,%d,%d,%d,%s", static_cast<long long>(s.start),
                              s.seconds, s.count, s.averagePace, s.topPace, s.intensity, s.rhythm, s.longestRun,
                              s.rating, s.emoji, comment);
  return n > 0 && static_cast<size_t>(n) < size ? static_cast<size_t>(n) : 0;
}

bool decodeSession(const char* text, BounceSession* out) {
  BounceSession s;
  long long start = 0;
  int used = 0;
  if (std::sscanf(text, "%lld,%d,%d,%d,%d,%d,%d,%d,%d,%d,%n", &start, &s.seconds, &s.count, &s.averagePace,
                  &s.topPace, &s.intensity, &s.rhythm, &s.longestRun, &s.rating, &s.emoji, &used) < 10 ||
      used == 0) {
    return false;
  }
  s.start = start;
  std::snprintf(s.comment, sizeof(s.comment), "%s", text + used);
  if (s.emoji < -1 || s.emoji >= kBounceEmojiCount) s.emoji = -1;
  *out = s;
  return true;
}

void BounceLog::add(const BounceSession& s) {
  if (count_ == kMax) {
    for (int i = 1; i < kMax; ++i) sessions_[i - 1] = sessions_[i];
    --count_;
  }
  sessions_[count_++] = s;
}

const BounceSession& BounceLog::session(int i) const { return sessions_[count_ - 1 - i]; }
BounceSession& BounceLog::session(int i) { return sessions_[count_ - 1 - i]; }

int BounceLog::totalSeconds() const {
  int t = 0;
  for (int i = 0; i < count_; ++i) t += sessions_[i].seconds;
  return t;
}

int BounceLog::totalCount() const {
  int t = 0;
  for (int i = 0; i < count_; ++i) t += sessions_[i].count;
  return t;
}

int BounceLog::bestRating() const {
  int b = 0;
  for (int i = 0; i < count_; ++i) b = sessions_[i].rating > b ? sessions_[i].rating : b;
  return b;
}

int BounceLog::bestCount() const {
  int b = 0;
  for (int i = 0; i < count_; ++i) b = sessions_[i].count > b ? sessions_[i].count : b;
  return b;
}

int BounceLog::longestSeconds() const {
  int b = 0;
  for (int i = 0; i < count_; ++i) b = sessions_[i].seconds > b ? sessions_[i].seconds : b;
  return b;
}

}  // namespace fx
