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
