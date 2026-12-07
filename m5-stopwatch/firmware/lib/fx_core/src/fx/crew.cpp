#include "fx/crew.h"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace fx {

namespace {

constexpr uint8_t kMagic0 = 'S';
constexpr uint8_t kMagic1 = 'W';
constexpr uint8_t kVersion = 4;

constexpr const char* kNotes[kCrewNoteCount] = {
    "Where are you?", "I'm OK",       "You OK?",     "Meet at camp", "On my way",
    "Need water",     "Leaving soon", "Come dance!", "Love you",     "Bathroom run",
};

void putText(uint8_t*& p, const char* text, size_t size) {
  std::memset(p, 0, size);
  std::memcpy(p, text, strnlen(text, size));
  p += size;
}

void getText(const uint8_t*& p, char* out, size_t size) {
  for (size_t i = 0; i < size; ++i) {
    const char c = static_cast<char>(p[i]);
    out[i] = (c >= 32 && c < 127) ? c : '\0';
    if (c == '\0') break;
  }
  out[size] = '\0';
  p += size;
}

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

const char* crewNote(int index) {
  return index >= 0 && index < kCrewNoteCount ? kNotes[index] : "";
}

uint32_t idHash(const uint8_t id[6]) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < 6; ++i) {
    h ^= id[i];
    h *= 16777619u;
  }
  return h == 0 ? 1 : h;  // 0 means "everyone"
}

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
  putText(p, m.name, kCrewNameLength);
  put16(p, m.pattern);
  put32(p, m.change);
  *p++ = m.sync ? 1 : 0;
  put32(p, m.calls);
  *p++ = static_cast<uint8_t>((m.help ? 1 : 0) | (m.lost ? 2 : 0) | (m.leading ? 4 : 0));
  *p++ = m.fun;
  put16(p, m.falls);
  put32(p, m.shoutTo);
  put16(p, m.shouts);
  put32(p, m.noteTo);
  *p++ = m.note;
  put16(p, m.notes);
  putText(p, m.meet, kMeetLength);
  put16(p, m.meets);
  *p++ = m.cue;
  *p++ = m.cueArg;
  put16(p, m.cues);
  put16(p, m.cueAgeMs);
  *p++ = m.phase;
  *p++ = m.bpm;
  *p++ = m.mood;
  put16(p, m.leads);
  put16(p, m.potato.game);
  put16(p, m.potato.pass);
  put32(p, m.potato.holder);
  put16(p, m.potato.leftDs);
  return static_cast<size_t>(p - out);
}

bool decodeCrew(const uint8_t* data, size_t size, CrewMessage* m) {
  if (size < kCrewMessageSize || data[0] != kMagic0 || data[1] != kMagic1 || data[2] != kVersion) return false;
  const uint8_t* p = data + 3;
  m->crew = get32(p);
  getText(p, m->name, kCrewNameLength);
  m->pattern = get16(p);
  m->change = get32(p);
  m->sync = (*p++ & 1) != 0;
  m->calls = get32(p);
  const uint8_t flags = *p++;
  m->help = (flags & 1) != 0;
  m->lost = (flags & 2) != 0;
  m->leading = (flags & 4) != 0;
  m->fun = *p++;
  m->falls = get16(p);
  m->shoutTo = get32(p);
  m->shouts = get16(p);
  m->noteTo = get32(p);
  m->note = *p++;
  m->notes = get16(p);
  getText(p, m->meet, kMeetLength);
  m->meets = get16(p);
  m->cue = *p++;
  m->cueArg = *p++;
  m->cues = get16(p);
  m->cueAgeMs = get16(p);
  m->phase = *p++;
  m->bpm = *p++;
  m->mood = *p++;
  m->leads = get16(p);
  m->potato.game = get16(p);
  m->potato.pass = get16(p);
  m->potato.holder = get32(p);
  m->potato.leftDs = get16(p);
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
  ownHash_ = idHash(ownId);
  eventCount_ = 0;
  pattern_ = pattern;
  showing_ = pattern;
  change_ = 0;
  std::memcpy(changeBy_, ownId, 6);
  follow_ = false;
  count_ = 0;
  caller_ = -1;
}

void Crew::update(float dt) {
  if (cueAge_ < 60.0f) cueAge_ += dt;
  if (potato_.playing()) {
    potatoLeft_ -= dt;
    if (potatoLeft_ < 0.0f) potatoLeft_ = 0.0f;
    potato_.leftDs = static_cast<uint16_t>(std::ceil(potatoLeft_ * 10.0f));
  }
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
    // Calls, falls, shouts, notes and meet-ups from before we met are old
    // news; help still asked for is not.
    members_[i].calls = m.calls;
    members_[i].falls = m.falls;
    members_[i].shouts = m.shouts;
    members_[i].notes = m.notes;
    members_[i].meets = m.meets;
    members_[i].cues = m.cues;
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
  member.fun = m.fun;
  member.pattern = m.pattern;
  member.phase = m.phase / 255.0f;
  member.bpm = m.bpm;
  member.mood = m.mood;
  member.leading = m.leading;
  member.leads = m.leads;
  if (m.potato.game != 0 && potato_.olderThan(m.potato)) {
    potato_ = m.potato;
    potatoLeft_ = potato_.leftDs * 0.1f;
  }
  member.lost = m.lost;
  if (m.falls != member.falls) {
    member.falls = m.falls;
    pushEvent(CrewEvent::Kind::Fell, member, "");
  }
  if (m.shouts != member.shouts) {
    member.shouts = m.shouts;
    if (m.shoutTo == ownHash_) pushEvent(CrewEvent::Kind::Shout, member, "");
  }
  if (m.notes != member.notes) {
    member.notes = m.notes;
    if (m.noteTo == 0 || m.noteTo == ownHash_) pushEvent(CrewEvent::Kind::Note, member, crewNote(m.note));
  }
  if (m.meets != member.meets) {
    member.meets = m.meets;
    std::memcpy(member.meet, m.meet, sizeof(member.meet));
    pushEvent(CrewEvent::Kind::Meet, member, m.meet);
  }
  if (m.cues != member.cues) {
    member.cues = m.cues;
    // A cue heard long after it started is over by now.
    if (m.cueAgeMs < 10000) {
      pushEvent(CrewEvent::Kind::Cue, member, "");
      CrewEvent& e = events_[eventCount_ - 1];
      e.cue = m.cue;
      e.cueArg = m.cueArg;
      e.cueAge = m.cueAgeMs * 0.001f;
    }
  }
  if (m.help != member.help) {
    member.help = m.help;
    pushEvent(m.help ? CrewEvent::Kind::Help : CrewEvent::Kind::HelpOver, member, "");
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
  showing_ = pattern;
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

void Crew::pushEvent(CrewEvent::Kind kind, const CrewMember& from, const char* text) {
  if (eventCount_ == kMaxEvents) {  // the oldest goes
    for (int i = 1; i < kMaxEvents; ++i) events_[i - 1] = events_[i];
    --eventCount_;
  }
  CrewEvent& e = events_[eventCount_++];
  e.kind = kind;
  std::memcpy(e.name, from.name, sizeof(e.name));
  std::snprintf(e.text, sizeof(e.text), "%s", text);
  e.cue = e.cueArg = 0;
  e.cueAge = 0.0f;
}

bool Crew::nextEvent(CrewEvent* event) {
  if (eventCount_ == 0) return false;
  *event = events_[0];
  for (int i = 1; i < eventCount_; ++i) events_[i - 1] = events_[i];
  --eventCount_;
  return true;
}

void Crew::shout(int member) {
  if (member < 0 || member >= count_) return;
  shoutTo_ = idHash(members_[member].id);
  ++shouts_;
}

void Crew::sendNote(int member, int note) {
  if (note < 0 || note >= kCrewNoteCount) return;
  noteTo_ = (member >= 0 && member < count_) ? idHash(members_[member].id) : 0;
  note_ = static_cast<uint8_t>(note);
  ++notes_;
}

void Crew::setMeet(const char* spot) {
  std::snprintf(meet_, sizeof(meet_), "%s", spot);
  ++meets_;
}

void Crew::startCue(uint8_t cue, uint8_t arg) {
  cue_ = cue;
  cueArg_ = arg;
  cueAge_ = 0.0f;
  ++cues_;
}

int Crew::rank() const {
  int r = 0;
  for (int i = 0; i < count_; ++i) {
    if (idHash(members_[i].id) < ownHash_) ++r;
  }
  return r;
}

int Crew::showing(uint16_t pattern) const {
  int n = 0;
  for (int i = 0; i < count_; ++i) {
    if (members_[i].pattern == pattern) ++n;
  }
  return n;
}

void Crew::setLeading(bool on) {
  if (on && !leading_) ++leads_;
  leading_ = on;
}

int Crew::leader() const {
  for (int i = 0; i < count_; ++i) {
    if (members_[i].leading) return i;
  }
  return -1;
}

void Crew::startPotato(uint32_t seed) {
  potato_.game = static_cast<uint16_t>(potato_.game + 1);
  potato_.pass = 0;
  potato_.holder = ownHash_;
  potatoLeft_ = 15.0f + static_cast<float>(seed % 250) * 0.1f;  // 15 to 40 seconds, unknown to all
  potato_.leftDs = static_cast<uint16_t>(potatoLeft_ * 10.0f);
}

bool Crew::throwPotato(uint32_t seed) {
  if (!holding() || count_ == 0) return false;
  potato_.holder = idHash(members_[seed % static_cast<uint32_t>(count_)].id);
  potato_.pass = static_cast<uint16_t>(potato_.pass + 1);
  return true;
}

const char* Crew::potatoHolder() const {
  if (potato_.game == 0) return "";
  if (potato_.holder == ownHash_) return "You";
  for (int i = 0; i < count_; ++i) {
    if (idHash(members_[i].id) == potato_.holder) return members_[i].name;
  }
  return "";
}

CrewMessage Crew::message(const char* name) const {
  CrewMessage m;
  m.crew = crew_;
  std::strncpy(m.name, name, kCrewNameLength);
  m.name[kCrewNameLength] = '\0';
  m.pattern = showing_;
  m.change = change_;
  m.sync = sync_;
  m.calls = calls_;
  m.help = help_;
  m.lost = lost_;
  m.fun = fun_;
  m.falls = falls_;
  m.shoutTo = shoutTo_;
  m.shouts = shouts_;
  m.noteTo = noteTo_;
  m.note = note_;
  m.notes = notes_;
  std::memcpy(m.meet, meet_, sizeof(m.meet));
  m.meets = meets_;
  m.cue = cue_;
  m.cueArg = cueArg_;
  m.cues = cues_;
  m.cueAgeMs = static_cast<uint16_t>(cueAge_ > 60.0f ? 60000.0f : cueAge_ * 1000.0f);
  m.phase = static_cast<uint8_t>(phase_ * 255.0f);
  m.bpm = bpm_;
  m.mood = mood_;
  m.leading = leading_;
  m.leads = leads_;
  m.potato = potato_;
  return m;
}

}  // namespace fx
