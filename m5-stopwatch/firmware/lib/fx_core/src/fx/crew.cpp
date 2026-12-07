#include "fx/crew.h"

#include <cstring>

namespace fx {

namespace {

constexpr uint8_t kMagic0 = 'S';
constexpr uint8_t kMagic1 = 'W';
constexpr uint8_t kVersion = 1;

void put16(uint8_t*& p, uint16_t v) {
  *p++ = static_cast<uint8_t>(v);
  *p++ = static_cast<uint8_t>(v >> 8);
}

void put32(uint8_t*& p, uint32_t v) {
  for (int i = 0; i < 4; ++i) *p++ = static_cast<uint8_t>(v >> (8 * i));
}

uint16_t get16(const uint8_t*& p) {
  const uint16_t v = static_cast<uint16_t>(p[0] | (p[1] << 8));
  p += 2;
  return v;
}

uint32_t get32(const uint8_t*& p) {
  uint32_t v = 0;
  for (int i = 0; i < 4; ++i) v |= static_cast<uint32_t>(p[i]) << (8 * i);
  p += 4;
  return v;
}

}  // namespace

uint32_t crewHash(const char* code) {
  // FNV-1a, folding letters to upper case.
  uint32_t h = 2166136261u;
  for (const char* c = code; *c != '\0'; ++c) {
    char ch = *c;
    if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
    h ^= static_cast<uint8_t>(ch);
    h *= 16777619u;
  }
  return h;
}

size_t encodeCrew(const CrewMessage& m, uint8_t* out, size_t size) {
  if (size < kCrewMessageSize) return 0;
  uint8_t* p = out;
  *p++ = kMagic0;
  *p++ = kMagic1;
  *p++ = kVersion;
  put32(p, m.crew);
  std::memset(p, 0, kCrewNameLength);
  std::memcpy(p, m.name, strnlen(m.name, kCrewNameLength));
  p += kCrewNameLength;
  put16(p, m.pattern);
  put32(p, m.change);
  *p++ = m.sync ? 1 : 0;
  put32(p, m.calls);
  return static_cast<size_t>(p - out);
}

bool decodeCrew(const uint8_t* data, size_t size, CrewMessage* m) {
  if (size < kCrewMessageSize || data[0] != kMagic0 || data[1] != kMagic1 || data[2] != kVersion) return false;
  const uint8_t* p = data + 3;
  m->crew = get32(p);
  for (size_t i = 0; i < kCrewNameLength; ++i) {
    const char c = static_cast<char>(p[i]);
    m->name[i] = (c >= 32 && c < 127) ? c : '\0';
    if (c == '\0') break;
  }
  m->name[kCrewNameLength] = '\0';
  p += kCrewNameLength;
  m->pattern = get16(p);
  m->change = get32(p);
  m->sync = (*p++ & 1) != 0;
  m->calls = get32(p);
  return true;
}

Closeness closenessOf(float rssi) {
  if (rssi > -55.0f) return Closeness::RightHere;
  if (rssi > -70.0f) return Closeness::Close;
  if (rssi > -85.0f) return Closeness::Nearby;
  return Closeness::Far;
}

const char* closenessName(Closeness c) {
  switch (c) {
    case Closeness::RightHere: return "right here";
    case Closeness::Close: return "close";
    case Closeness::Nearby: return "nearby";
    case Closeness::Far: return "far";
  }
  return "";
}

void Crew::reset(const uint8_t ownId[6], const char* crewCode, uint16_t pattern) {
  std::memcpy(ownId_, ownId, 6);
  crew_ = crewHash(crewCode);
  pattern_ = pattern;
  change_ = 0;
  std::memcpy(changeBy_, ownId, 6);
  follow_ = false;
  count_ = 0;
  caller_ = -1;
}

void Crew::update(float dt) {
  for (int i = 0; i < count_;) {
    members_[i].sinceHeard += dt;
    if (members_[i].sinceHeard > kForgetAfter) {
      members_[i] = members_[count_ - 1];
      --count_;
      if (caller_ == i) caller_ = -1;
      if (caller_ == count_) caller_ = i;
    } else {
      ++i;
    }
  }
}

bool Crew::newer(uint32_t change, const uint8_t id[6]) const {
  if (change != change_) return change > change_;
  return std::memcmp(id, changeBy_, 6) > 0;
}

bool Crew::hear(const uint8_t id[6], int rssi, const CrewMessage& m) {
  if (m.crew != crew_ || std::memcmp(id, ownId_, 6) == 0) return false;

  int i = 0;
  while (i < count_ && std::memcmp(members_[i].id, id, 6) != 0) ++i;
  if (i == count_) {
    if (count_ == kMaxMembers) return true;  // a full list keeps those it has
    members_[i] = CrewMember();
    std::memcpy(members_[i].id, id, 6);
    members_[i].rssi = static_cast<float>(rssi);
    members_[i].calls = m.calls;  // calls made before we met are old news
    ++count_;
  }
  CrewMember& member = members_[i];
  std::memcpy(member.name, m.name, sizeof(member.name));
  member.rssi += (static_cast<float>(rssi) - member.rssi) * 0.3f;
  member.sinceHeard = 0.0f;
  if (m.calls != member.calls) {
    member.calls = m.calls;
    caller_ = i;
  }

  if (sync_ && m.sync && newer(m.change, id)) {
    change_ = m.change;
    std::memcpy(changeBy_, id, 6);
    if (m.pattern != pattern_) {
      pattern_ = m.pattern;
      follow_ = true;
    }
  }
  return true;
}

void Crew::changedPattern(uint16_t pattern) {
  pattern_ = pattern;
  ++change_;
  std::memcpy(changeBy_, ownId_, 6);
  follow_ = false;
}

bool Crew::followPattern(uint16_t* pattern) {
  if (!follow_) return false;
  follow_ = false;
  *pattern = pattern_;
  return true;
}

const char* Crew::newCall() {
  if (caller_ < 0) return nullptr;
  const char* name = members_[caller_].name;
  caller_ = -1;
  return name;
}

CrewMessage Crew::message(const char* name) const {
  CrewMessage m;
  m.crew = crew_;
  std::strncpy(m.name, name, kCrewNameLength);
  m.name[kCrewNameLength] = '\0';
  m.pattern = pattern_;
  m.change = change_;
  m.sync = sync_;
  m.calls = calls_;
  return m;
}

}  // namespace fx
