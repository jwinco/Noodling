#include "fx/party.h"

#include <cctype>
#include <cmath>
#include <cstring>

namespace fx {

// ------------------------------------------------------------- ear guard ---

void EarGuard::update(float dt, float rms) {
  const float dbfs = rms > 1e-6f ? 20.0f * std::log10(rms) : -120.0f;
  const float now = dbfs + calibration_;
  level_ += (now - level_) * (1.0f - std::exp(-dt / 1.0f));
  if (level_ >= 80.0f) {
    // 8 hours at 85 dB is a full dose; each 3 dB more halves the time.
    const float allowed = 8.0f * 3600.0f / std::pow(2.0f, (level_ - 85.0f) / 3.0f);
    dose_ += dt / allowed;
  }
  if (level_ >= 100.0f) loud_ += dt;
}

float EarGuard::minutesLeft() const {
  if (level_ < 80.0f) return 9999.0f;
  const float allowed = 8.0f * 60.0f / std::pow(2.0f, (level_ - 85.0f) / 3.0f);
  const float left = (1.0f - dose_) * allowed;
  return left > 0.0f ? left : 0.0f;
}

// ----------------------------------------------------------- dance meter ---

void DanceMeter::update(float dt, const Vec3& g) {
  if (dt <= 0.0f) return;
  if (!started_) {
    last_ = g;
    started_ = true;
    return;
  }
  // How much the pull changed since the last reading, per second: bouncing,
  // swaying and spinning all show up in it, and standing still gives none.
  const float dx = g.x - last_.x, dy = g.y - last_.y, dz = g.z - last_.z;
  last_ = g;
  const float change = std::sqrt(dx * dx + dy * dy + dz * dz) / dt;  // g per second
  // About 6 g/s is lively dancing; 0.3 g/s is the sensor's own jitter.
  float target = (change - 0.3f) / 6.0f;
  target = target < 0.0f ? 0.0f : (target > 1.0f ? 1.0f : target);
  const float seconds = target > intensity_ ? 0.3f : 1.5f;  // up quickly, down slowly
  intensity_ += (target - intensity_) * (1.0f - std::exp(-dt / seconds));
  held_ += (intensity_ - held_) * (1.0f - std::exp(-dt / 5.0f));
  if (held_ > best_) best_ = held_;
  points_ += intensity_ * intensity_ * dt * 10.0f;  // harder dancing scores more than its share
}

const char* DanceMeter::mood() const {
  if (intensity_ < 0.08f) return "chilling";
  if (intensity_ < 0.3f) return "grooving";
  if (intensity_ < 0.6f) return "dancing";
  if (intensity_ < 0.85f) return "going off";
  return "LEGEND";
}

// ------------------------------------------------------------- set times ---

namespace {

const char* const kDays[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

const char* skipSpaces(const char* p, const char* end) {
  while (p < end && (*p == ' ' || *p == '\t')) ++p;
  return p;
}

// Copies [from, to) into `out` without the spaces at either end.
void copyTrimmed(const char* from, const char* to, char* out, size_t size) {
  while (from < to && (*from == ' ' || *from == '\t')) ++from;
  while (to > from && (to[-1] == ' ' || to[-1] == '\t' || to[-1] == '\r')) --to;
  size_t n = static_cast<size_t>(to - from);
  if (n > size - 1) n = size - 1;
  std::memcpy(out, from, n);
  out[n] = '\0';
}

bool parseLine(const char* p, const char* end, Set* set) {
  p = skipSpaces(p, end);
  if (end - p < 3) return false;
  int day = -1;
  for (int d = 0; d < 7; ++d) {
    if (std::toupper(p[0]) == kDays[d][0] && std::toupper(p[1]) == kDays[d][1] &&
        std::toupper(p[2]) == kDays[d][2]) {
      day = d;
    }
  }
  if (day < 0) return false;
  while (p < end && std::isalpha(static_cast<unsigned char>(*p))) ++p;  // "Fri" or "Friday"
  p = skipSpaces(p, end);
  int hour = 0, minute = 0, digits = 0;
  while (p < end && std::isdigit(static_cast<unsigned char>(*p))) hour = hour * 10 + (*p++ - '0'), ++digits;
  if (digits == 0 || digits > 2 || p >= end || *p != ':') return false;
  ++p;
  digits = 0;
  while (p < end && std::isdigit(static_cast<unsigned char>(*p))) minute = minute * 10 + (*p++ - '0'), ++digits;
  if (digits != 2 || hour > 23 || minute > 59) return false;
  const char* at = p;
  while (at < end && *at != '@') ++at;
  copyTrimmed(p, at, set->artist, sizeof(set->artist));
  if (set->artist[0] == '\0') return false;
  if (at < end) {
    copyTrimmed(at + 1, end, set->stage, sizeof(set->stage));
  } else {
    set->stage[0] = '\0';
  }
  set->start = (day * 24 + hour) * 60 + minute;
  return true;
}

}  // namespace

int SetTimes::parse(const char* text) {
  count_ = 0;
  const char* p = text;
  while (*p != '\0' && count_ < kMaxSets) {
    const char* end = p;
    while (*end != '\0' && *end != '\n' && *end != '|') ++end;
    Set set;
    if (parseLine(p, end, &set)) sets_[count_++] = set;
    p = *end == '\0' ? end : end + 1;
  }
  // In order of start, so the rest can walk through them.
  for (int i = 1; i < count_; ++i) {
    for (int j = i; j > 0 && sets_[j].start < sets_[j - 1].start; --j) {
      const Set t = sets_[j];
      sets_[j] = sets_[j - 1];
      sets_[j - 1] = t;
    }
  }
  return count_;
}

int SetTimes::onNow(int now, const Set** out, int max, int longest) const {
  int n = 0;
  for (int i = 0; i < count_ && n < max; ++i) {
    const int ago = minutesUntil(sets_[i].start, now);  // how long since it started
    if (ago > longest) continue;
    // Over once the next set on its stage has started.
    bool over = false;
    for (int j = 0; j < count_; ++j) {
      if (j == i || std::strcmp(sets_[j].stage, sets_[i].stage) != 0) continue;
      const int since = minutesUntil(sets_[j].start, now);
      if (since < ago) over = true;
    }
    if (!over) out[n++] = &sets_[i];
  }
  return n;
}

int SetTimes::upNext(int now, const Set** out, int max) const {
  // The soonest first, going round the end of the week.
  int n = 0;
  bool used[kMaxSets] = {};
  while (n < max) {
    int best = -1, bestIn = kMinutesPerWeek + 1;
    for (int i = 0; i < count_; ++i) {
      const int in = minutesUntil(now, sets_[i].start);
      if (!used[i] && in > 0 && in < bestIn) best = i, bestIn = in;
    }
    if (best < 0) break;
    used[best] = true;
    out[n++] = &sets_[best];
  }
  return n;
}

int minuteOfWeek(int64_t localSeconds) {
  int64_t days = localSeconds / 86400;
  int64_t rest = localSeconds % 86400;
  if (rest < 0) rest += 86400, --days;
  const int weekday = static_cast<int>(((days % 7) + 7 + 4) % 7);  // 1 Jan 1970 was a Thursday
  return weekday * 24 * 60 + static_cast<int>(rest / 60);
}

LocalTime localTimeOf(int64_t seconds) {
  LocalTime t;
  int64_t days = seconds / 86400;
  int64_t rest = seconds % 86400;
  if (rest < 0) rest += 86400, --days;
  t.hour = static_cast<int>(rest / 3600);
  t.minute = static_cast<int>(rest / 60 % 60);
  t.second = static_cast<int>(rest % 60);
  t.weekday = static_cast<int>(((days % 7) + 7 + 4) % 7);
  // Days to a civil date (Howard Hinnant's algorithm).
  const int64_t z = days + 719468;
  const int64_t era = (z >= 0 ? z : z - 146096) / 146097;
  const int64_t doe = z - era * 146097;
  const int64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  const int64_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const int64_t mp = (5 * doy + 2) / 153;
  t.day = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
  t.month = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
  t.year = static_cast<int>(yoe + era * 400 + (t.month <= 2 ? 1 : 0));
  return t;
}

const char* weekdayName(int weekday) {
  static const char* const kNames[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
  return kNames[((weekday % 7) + 7) % 7];
}

const char* monthName(int month) {
  static const char* const kNames[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                       "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  return kNames[((month - 1) % 12 + 12) % 12];
}

int minutesUntil(int now, int then) {
  int d = (then - now) % SetTimes::kMinutesPerWeek;
  if (d < 0) d += SetTimes::kMinutesPerWeek;
  return d;
}

}  // namespace fx
