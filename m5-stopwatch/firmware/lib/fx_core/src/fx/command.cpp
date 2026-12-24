#include "fx/command.h"

#include <cctype>
#include <cstdlib>
#include <cstring>

namespace fx {

namespace {

char* trim(char* s) {
  while (*s == ' ' || *s == '\t') ++s;
  char* end = s + std::strlen(s);
  while (end > s && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r' || end[-1] == '\n')) *--end = '\0';
  return s;
}

bool readInteger(const char* s, long long* out) {
  char* end = nullptr;
  const long long v = std::strtoll(s, &end, 10);
  if (end == s) return false;
  *out = v;
  return true;
}

}  // namespace

Command parseCommand(char* line) {
  Command c;
  line = trim(line);
  // The command word, then the rest.
  char* rest = line;
  while (*rest != '\0' && *rest != ' ') {
    *rest = static_cast<char>(std::tolower(*rest));
    ++rest;
  }
  if (*rest != '\0') *rest++ = '\0';
  rest = trim(rest);
  const char* word = line;

  if (std::strcmp(word, "next") == 0) {
    c.type = CommandType::Next;
  } else if (std::strcmp(word, "prev") == 0) {
    c.type = CommandType::Previous;
  } else if (std::strcmp(word, "pattern") == 0) {
    if (readInteger(rest, &c.number) && c.number >= 0) c.type = CommandType::Pattern;
  } else if (std::strcmp(word, "bright") == 0) {
    if (readInteger(rest, &c.number) && c.number >= 0 && c.number <= 100) c.type = CommandType::Brightness;
  } else if (std::strcmp(word, "name") == 0 || std::strcmp(word, "crew") == 0) {
    if (*rest != '\0') {
      c.type = word[0] == 'n' ? CommandType::Name : CommandType::Crew;
      c.text = rest;
    }
  } else if (std::strcmp(word, "sync") == 0) {
    if (std::strcmp(rest, "on") == 0 || std::strcmp(rest, "off") == 0) {
      c.type = CommandType::Sync;
      c.number = rest[1] == 'n' ? 1 : 0;
    }
  } else if (std::strcmp(word, "call") == 0) {
    c.type = CommandType::Call;
  } else if (std::strcmp(word, "time") == 0) {
    char* end = nullptr;
    c.number = std::strtoll(rest, &end, 10);
    if (end != rest && c.number > 0) {
      c.type = CommandType::Time;
      readInteger(end, &c.number2);
    }
  } else if (std::strcmp(word, "sets") == 0) {
    c.type = CommandType::Sets;
    c.text = rest;
  } else if (std::strcmp(word, "flight") == 0) {
    c.type = CommandType::Flight;
    c.text = rest;
  } else if (std::strcmp(word, "wifi") == 0) {
    char* bar = std::strchr(rest, '|');
    if (bar != nullptr && bar != rest) {
      *bar = '\0';
      c.type = CommandType::Wifi;
      c.text = rest;
      c.text2 = bar + 1;
    }
  } else if (std::strcmp(word, "ears") == 0) {
    if (readInteger(rest, &c.number) && c.number >= 60 && c.number <= 180) c.type = CommandType::Ears;
  } else if (std::strcmp(word, "plane") == 0) {
    if (*rest != '\0') {
      c.type = CommandType::Plane;
      c.text = rest;
    }
  } else if (std::strcmp(word, "lost") == 0) {
    c.type = CommandType::Lost;
    c.text = rest;
  } else if (std::strcmp(word, "timer") == 0) {
    // The minutes are the last word; the name is everything before.
    char* space = std::strrchr(rest, ' ');
    if (space != nullptr && readInteger(space + 1, &c.number) && c.number > 0 && c.number <= 12 * 60) {
      *space = '\0';
      c.type = CommandType::Timer;
      c.text = trim(rest);
    }
  } else if (std::strcmp(word, "bdays") == 0) {
    c.type = CommandType::Birthdays;
    c.text = rest;
  } else if (std::strcmp(word, "meet") == 0) {
    if (*rest != '\0') {
      c.type = CommandType::Meet;
      c.text = rest;
    }
  } else if (std::strcmp(word, "where") == 0) {
    char* end = nullptr;
    const double lat = std::strtod(rest, &end);
    char* end2 = nullptr;
    const double lon = std::strtod(end, &end2);
    if (end != rest && end2 != end && lat >= -90 && lat <= 90 && lon >= -180 && lon <= 180) {
      c.type = CommandType::Where;
      c.number = static_cast<long long>(lat * 1e6);
      c.number2 = static_cast<long long>(lon * 1e6);
    }
  } else if (std::strcmp(word, "bounce") == 0) {
    c.type = CommandType::Bounce;
    c.text = rest;
  } else if (std::strcmp(word, "shout") == 0) {
    c.type = CommandType::Shout;
  } else if (std::strcmp(word, "swarm") == 0) {
    char* space = std::strchr(rest, ' ');
    if (space != nullptr) {
      *space = '\0';
      readInteger(space + 1, &c.number);
    }
    if (*rest != '\0') {
      c.type = CommandType::Swarm;
      c.text = rest;
    }
  } else if (std::strcmp(word, "lockcode") == 0) {
    c.type = CommandType::LockCode;
    c.text = rest;
  } else if (std::strcmp(word, "unlock") == 0) {
    c.type = CommandType::Unlock;
  } else if (std::strcmp(word, "touchreset") == 0) {
    c.type = CommandType::TouchReset;
  } else if (std::strcmp(word, "speed") == 0) {
    c.type = CommandType::Speed;
  } else if (std::strcmp(word, "log") == 0) {
    c.type = CommandType::Log;
    c.text = rest;
  } else if (std::strcmp(word, "autolock") == 0) {
    if (readInteger(rest, &c.number) && c.number >= 0 && c.number <= 24 * 60) c.type = CommandType::AutoLock;
  } else if (std::strcmp(word, "btname") == 0) {
    c.type = CommandType::BtName;
    c.text = rest;
  } else if (std::strcmp(word, "status") == 0) {
    c.type = CommandType::Status;
  }
  return c;
}

bool LineReader::add(const char* data, size_t size, size_t* used) {
  for (size_t i = 0; i < size; ++i) {
    const char ch = data[i];
    if (ch == '\n') {
      const bool whole = !overflow_;
      buffer_[length_] = '\0';
      if (whole) std::memcpy(line_, buffer_, length_ + 1);
      length_ = 0;
      overflow_ = false;
      if (whole) {
        *used = i + 1;
        return true;
      }
      continue;
    }
    if (length_ < kMaxLine) {
      buffer_[length_++] = ch;
    } else {
      overflow_ = true;
    }
  }
  *used = size;
  return false;
}

}  // namespace fx
