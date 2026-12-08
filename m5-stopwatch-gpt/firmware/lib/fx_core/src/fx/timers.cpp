#include "fx/timers.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace fx {

int TimerList::add(const char* name, int seconds) {
  if (count_ == kMax || seconds <= 0) return -1;
  Timer& t = timers_[count_];
  t = Timer();
  std::snprintf(t.name, sizeof(t.name), "%s", name);
  for (char* c = t.name; *c != '\0'; ++c) {
    if (*c == ',' || *c == '|') *c = ' ';
  }
  t.total = seconds;
  t.left = static_cast<float>(seconds);
  t.running = true;
  changed_ = true;
  return count_++;
}

void TimerList::remove(int i) {
  if (i < 0 || i >= count_) return;
  for (int k = i + 1; k < count_; ++k) timers_[k - 1] = timers_[k];
  --count_;
  doneCount_ = 0;
  changed_ = true;
}

void TimerList::togglePause(int i) {
  if (i < 0 || i >= count_ || timers_[i].done) return;
  timers_[i].running = !timers_[i].running;
  changed_ = true;
}

void TimerList::clearDone() {
  for (int i = count_ - 1; i >= 0; --i) {
    if (timers_[i].done) remove(i);
  }
}

int TimerList::update(float dt) {
  int finished = 0;
  for (int i = 0; i < count_; ++i) {
    Timer& t = timers_[i];
    if (!t.running || t.done) continue;
    t.left -= dt;
    if (t.left <= 0.0f) {
      t.left = 0.0f;
      t.running = false;
      t.done = true;
      changed_ = true;
      if (doneCount_ < kMax) doneQueue_[doneCount_++] = i;
      ++finished;
    }
  }
  return finished;
}

const char* TimerList::nextDone() {
  if (doneCount_ == 0) return nullptr;
  const int i = doneQueue_[0];
  for (int k = 1; k < doneCount_; ++k) doneQueue_[k - 1] = doneQueue_[k];
  --doneCount_;
  return i < count_ ? timers_[i].name : nullptr;
}

void TimerList::order(int* out) const {
  for (int i = 0; i < count_; ++i) out[i] = i;
  // A few timers: insertion sort.
  auto key = [this](int i) { return timers_[i].done ? -1.0f : timers_[i].left; };
  for (int i = 1; i < count_; ++i) {
    const int v = out[i];
    int k = i - 1;
    while (k >= 0 && key(out[k]) > key(v)) {
      out[k + 1] = out[k];
      --k;
    }
    out[k + 1] = v;
  }
}

size_t TimerList::save(char* out, size_t size, int64_t now) const {
  size_t n = 0;
  if (size > 0) out[0] = '\0';
  for (int i = 0; i < count_; ++i) {
    const Timer& t = timers_[i];
    char state = t.done ? 'd' : (t.running ? 'r' : 'p');
    long long value = static_cast<long long>(std::ceil(t.left));
    if (state == 'r' && now > 0) value = now + value;
    const int w = std::snprintf(out + n, size - n, "%s%s,%d,%c,%lld", i > 0 ? "|" : "", t.name, t.total, state, value);
    if (w < 0 || n + static_cast<size_t>(w) >= size) break;
    n += static_cast<size_t>(w);
  }
  return n;
}

void TimerList::load(const char* text, int64_t now) {
  count_ = 0;
  doneCount_ = 0;
  const char* p = text;
  while (p != nullptr && *p != '\0' && count_ < kMax) {
    char name[kTimerNameLength + 1] = "";
    int total = 0;
    char state = 0;
    long long value = 0;
    if (std::sscanf(p, "%10[^,],%d,%c,%lld", name, &total, &state, &value) == 4 && total > 0) {
      Timer& t = timers_[count_++];
      t = Timer();
      std::snprintf(t.name, sizeof(t.name), "%s", name);
      t.total = total;
      if (state == 'd') {
        t.done = true;
      } else {
        t.running = state == 'r';
        // A running timer saved with its end time, read back with the time
        // known, picks up where it should be; otherwise it stays as saved.
        float left = static_cast<float>(value);
        if (t.running && value > 100000000LL) left = now > 0 ? static_cast<float>(value - now) : 0.0f;
        t.left = left > static_cast<float>(total) ? static_cast<float>(total) : left;
        if (t.left <= 0.0f && t.running) {
          t.left = 1.0f;  // finishes on the next update, with its alert
        }
      }
    }
    p = std::strchr(p, '|');
    if (p != nullptr) ++p;
  }
  changed_ = false;
}

void formatDuration(int seconds, char* out, size_t size) {
  if (seconds < 0) seconds = 0;
  const int h = seconds / 3600, m = (seconds / 60) % 60, s = seconds % 60;
  if (h > 0) {
    std::snprintf(out, size, "%d:%02d:%02d", h, m, s);
  } else {
    std::snprintf(out, size, "%d:%02d", m, s);
  }
}

}  // namespace fx
