// The crew: watches near each other running this firmware with the same crew
// code. Each one sends a short message about once a second, straight to the
// others by radio (ESP-NOW on the watch, no Wi-Fi network needed), and keeps
// a list of who it has heard lately and how strong their signal was.
//
// With sync on, a pattern change on any watch in the crew is copied by the
// others that have sync on too. Each change carries a number one higher than
// any change seen before it, so the newest change always wins, and two
// watches changing at the same moment settle on the one with the higher id.
//
// A watch can also call the crew: the others show who is calling, so friends
// who have lost each other can look for the flashing totem.
//
// Every message also carries what the watch has to say to the others, each
// as a count that goes up once per new thing, so a message missed on the
// radio is made up by the next one (they come about once a second):
//  - falls:  its fall alert went off (it may have dropped off its owner)
//  - shouts: it asks one watch (`shoutTo`) to strobe, to be found
//  - notes:  a ready-made message (kCrewNotes) to one watch or to all
//  - meets:  a meet-up spot, typed on the phone page
//  - cues:   a swarm cue (fx/swarm.h) for every crew watch to do at once,
//            with how long ago it started so late hearers join in step
//  - leads:  it started leading (follow the leader)
// and the swarm's state: its firefly phase, its tempo, its mood colour,
// whether it is leading, and the newest hot potato it knows of.
// and as plain state: `help` while its owner has asked for help, `lost`
// while it lies still after a fall, and its fun level.
#pragma once

#include <cstddef>
#include <cstdint>

#include "fx/swarm.h"

namespace fx {

constexpr size_t kCrewNameLength = 12;  // as the name screen allows
constexpr size_t kCrewCodeLength = 12;
constexpr char kDefaultCrewCode[] = "KIDS";  // update 12: not the grown-ups' "B14"
constexpr size_t kMeetLength = 24;

// The ready-made messages, sent by number.
constexpr int kCrewNoteCount = 10;
const char* crewNote(int index);

// A short, fixed number for a watch's radio address, used to send something
// to just that watch.
uint32_t idHash(const uint8_t id[6]);

// The hash of a crew code, ignoring upper and lower case. Watches with the
// same code are in the same crew.
uint32_t crewHash(const char* code);

// One watch's message to the crew.
struct CrewMessage {
  uint32_t crew = 0;                     // crewHash() of its crew code
  char name[kCrewNameLength + 1] = "";   // its owner's name
  uint16_t pattern = 0;                  // the pattern it is showing
  uint32_t change = 0;                   // the number of its last pattern change
  bool sync = false;                     // it copies, and offers, pattern changes
  uint32_t calls = 0;                    // how many times it has called the crew
  bool help = false;                     // its owner has asked for help
  bool lost = false;                     // it fell and has lain still since
  uint8_t fun = 0;                       // its fun level, 0 (not set) to 11
  uint16_t falls = 0;
  uint32_t shoutTo = 0;                  // idHash() of the watch asked to strobe
  uint16_t shouts = 0;
  uint32_t noteTo = 0;                   // idHash() of the watch it is for, 0 for all
  uint8_t note = 0;                      // crewNote() number
  uint16_t notes = 0;
  char meet[kMeetLength + 1] = "";
  uint16_t meets = 0;
  uint8_t cue = 0;                       // fx::Cue
  uint8_t cueArg = 0;                    // Colour: the hue, 0 to 255
  uint16_t cues = 0;
  uint16_t cueAgeMs = 0;                 // how long ago the cue started
  uint8_t phase = 0;                     // its firefly clock, 0 to 255 for 0 to 1
  uint8_t bpm = 0;                       // its tempo while it shows Heartbeat, else 0
  uint8_t mood = 0;                      // its mood colour: 0 none, else 1 + hue * 254
  bool leading = false;                  // others follow its pattern
  uint16_t leads = 0;
  Potato potato;
};

// The size of an encoded message, which fits easily in one radio packet.
constexpr size_t kCrewMessageSize =
    2 + 1 + 4 + kCrewNameLength + 2 + 4 + 1 + 4 + 1 + 1 + 2 + 4 + 2 + 4 + 1 + 2 + kMeetLength + 2 + 1 + 1 + 2 + 2 + 1 + 1 + 1 + 2 + 2 + 2 + 4 + 2;

// Writes `message` into `out`. Returns the bytes written, or 0 if `size` is too
// small.
size_t encodeCrew(const CrewMessage& message, uint8_t* out, size_t size);

// Reads a message written by encodeCrew(). Returns false for anything else:
// other ESP-NOW traffic, a newer version, or a damaged packet.
bool decodeCrew(const uint8_t* data, size_t size, CrewMessage* message);

// The biggest radio packet the watch keeps. Every buffer a crew message passes
// through must hold this much. Until Kids Puck update 8 (Party Puck update
// 40) the watch's receive buffer held 64 bytes while the message had grown
// to 94, so every watch threw away every message it heard.
constexpr size_t kCrewPacketMax = 128;
static_assert(kCrewMessageSize <= kCrewPacketMax, "a crew message must fit the receive buffers");

// How close a crew member's watch is, from its signal strength. Walls, bodies
// and pockets weaken the signal too, so this is rough, and the radio says
// nothing about which way they are.
enum class Closeness { RightHere, Close, Nearby, Far };
Closeness closenessOf(float rssi);
const char* closenessName(Closeness closeness);

struct CrewMember {
  uint8_t id[6] = {};                   // its radio address
  char name[kCrewNameLength + 1] = "";
  float rssi = -100.0f;                 // signal strength in dBm, smoothed
  float sinceHeard = 0.0f;              // seconds
  uint32_t calls = 0;                   // its call count when last heard
  bool help = false;
  bool lost = false;
  uint8_t fun = 0;
  uint16_t falls = 0, shouts = 0, notes = 0, meets = 0, cues = 0;  // as last heard
  uint16_t pattern = 0;                 // the pattern it is showing
  float phase = 0.0f;                   // its firefly clock, as last heard
  int bpm = 0;
  int mood = 0;                         // 0 none, else 1 + hue * 254
  bool leading = false;
  uint16_t leads = 0;
  char meet[kMeetLength + 1] = "";
};

// Something a crew member's watch said, for this one to show.
struct CrewEvent {
  enum class Kind { Fell, Shout, Note, Meet, Help, HelpOver, Cue };
  Kind kind = Kind::Fell;
  char name[kCrewNameLength + 1] = "";   // who
  char text[kMeetLength + 1] = "";       // Note: the message; Meet: the spot
  uint8_t cue = 0, cueArg = 0;           // Cue: which (fx::Cue), and its hue
  float cueAge = 0.0f;                   // Cue: seconds since it started
};

class Crew {
 public:
  static constexpr int kMaxMembers = 12;
  // Members not heard from for this long are dropped from the list.
  static constexpr float kForgetAfter = 30.0f;

  // Starts afresh: this watch's id and crew code, and the pattern showing.
  void reset(const uint8_t ownId[6], const char* crewCode, uint16_t pattern);

  // Moves time on, ageing the members and dropping the ones gone quiet.
  void update(float dt);

  // A message heard by radio from the watch `id`. Returns true if it was
  // from this crew. After it, followPattern() says whether to copy a change.
  bool hear(const uint8_t id[6], int rssi, const CrewMessage& message);

  // This watch's pattern was changed by its own buttons (or the phone).
  void changedPattern(uint16_t pattern);
  // The pattern this watch shows now, however it got there (following the
  // leader, a cue): what the others are told it shows.
  void setShowing(uint16_t pattern) { showing_ = pattern; }

  // The pattern a newer change in the crew asks for, once, if sync is on.
  // Returns false when there is nothing new to follow.
  bool followPattern(uint16_t* pattern);

  // This watch calls the crew.
  void call() { ++calls_; }

  // The name of a member who has called since the last time this was asked,
  // or nullptr.
  const char* newCall();

  // The next thing a crew member said, oldest first. Returns false when there
  // is none. A shout counts only when aimed at this watch, and a note only
  // when sent to it or to all.
  bool nextEvent(CrewEvent* event);

  // What this watch says.
  void fell() { ++falls_; }
  void shout(int member);                    // strobes that member's watch
  void sendNote(int member, int note);       // member -1 for all
  void setMeet(const char* spot);
  void startCue(uint8_t cue, uint8_t arg);   // a swarm cue for the whole crew

  // This watch's place in the crew's fixed order (0 first), and how many
  // watches that order has, this one included. A wave goes round in it.
  int rank() const;
  int size() const { return count_ + 1; }
  // How many crew members are showing `pattern`.
  int showing(uint16_t pattern) const;

  // The swarm's state this watch sends.
  void setPhase(float phase) { phase_ = phase; }
  void setBpm(int bpm) { bpm_ = static_cast<uint8_t>(bpm < 0 ? 0 : (bpm > 255 ? 255 : bpm)); }
  void setMood(int mood) { mood_ = static_cast<uint8_t>(mood < 0 ? 0 : (mood > 255 ? 255 : mood)); }
  void setLeading(bool on);
  bool leading() const { return leading_; }
  // The member leading, or -1.
  int leader() const;

  // Hot potato. `seed` picks the hidden time and whom it is thrown to.
  const Potato& potato() const { return potato_; }
  bool holding() const { return potato_.playing() && potato_.holder == ownHash_; }
  void startPotato(uint32_t seed);
  bool throwPotato(uint32_t seed);  // false if not holding it, or nobody to throw to
  // Who holds it: "You", a member's name, or "" if no one known.
  const char* potatoHolder() const;
  void setHelp(bool on) { help_ = on; }
  void setLost(bool on) { lost_ = on; }
  void setFun(int level) { fun_ = static_cast<uint8_t>(level < 0 ? 0 : (level > 11 ? 11 : level)); }
  bool help() const { return help_; }

  void setSync(bool on) { sync_ = on; }
  bool sync() const { return sync_; }
  uint32_t crew() const { return crew_; }

  // The message to send to the others, with this watch's name.
  CrewMessage message(const char* name) const;

  int count() const { return count_; }
  const CrewMember& member(int i) const { return members_[i]; }

 private:
  bool newer(uint32_t change, const uint8_t id[6]) const;

  uint8_t ownId_[6] = {};
  uint32_t crew_ = 0;
  bool sync_ = false;
  uint16_t pattern_ = 0;
  uint16_t showing_ = 0;
  uint32_t change_ = 0;
  uint8_t changeBy_[6] = {};  // whose change it was, to break ties
  bool follow_ = false;
  uint32_t calls_ = 0;
  CrewMember members_[kMaxMembers];
  int count_ = 0;
  int caller_ = -1;

  void pushEvent(CrewEvent::Kind kind, const CrewMember& from, const char* text);
  static constexpr int kMaxEvents = 8;
  CrewEvent events_[kMaxEvents];
  int eventCount_ = 0;

  uint32_t ownHash_ = 0;
  bool help_ = false, lost_ = false;
  uint8_t fun_ = 0;
  uint16_t falls_ = 0, shouts_ = 0, notes_ = 0, meets_ = 0;
  uint32_t shoutTo_ = 0, noteTo_ = 0;
  uint8_t note_ = 0;
  char meet_[kMeetLength + 1] = "";
  float phase_ = 0.0f;
  uint8_t bpm_ = 0, mood_ = 0;
  bool leading_ = false;
  uint16_t leads_ = 0;
  Potato potato_;
  float potatoLeft_ = 0.0f;  // seconds, while playing
  uint8_t cue_ = 0, cueArg_ = 0;
  uint16_t cues_ = 0;
  float cueAge_ = 0.0f;
};

}  // namespace fx
