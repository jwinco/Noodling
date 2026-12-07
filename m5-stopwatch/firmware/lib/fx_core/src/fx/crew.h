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
#pragma once

#include <cstddef>
#include <cstdint>

namespace fx {

constexpr size_t kCrewNameLength = 12;  // as the name screen allows
constexpr size_t kCrewCodeLength = 12;
constexpr char kDefaultCrewCode[] = "B14";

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
};

// The size of an encoded message, which fits easily in one radio packet.
constexpr size_t kCrewMessageSize = 2 + 1 + 4 + kCrewNameLength + 2 + 4 + 1 + 4;

// Writes `message` into `out`. Returns the bytes written, or 0 if `size` is too
// small.
size_t encodeCrew(const CrewMessage& message, uint8_t* out, size_t size);

// Reads a message written by encodeCrew(). Returns false for anything else:
// other ESP-NOW traffic, a newer version, or a damaged packet.
bool decodeCrew(const uint8_t* data, size_t size, CrewMessage* message);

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

  // The pattern a newer change in the crew asks for, once, if sync is on.
  // Returns false when there is nothing new to follow.
  bool followPattern(uint16_t* pattern);

  // This watch calls the crew.
  void call() { ++calls_; }

  // The name of a member who has called since the last time this was asked,
  // or nullptr.
  const char* newCall();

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
  uint32_t change_ = 0;
  uint8_t changeBy_[6] = {};  // whose change it was, to break ties
  bool follow_ = false;
  uint32_t calls_ = 0;
  CrewMember members_[kMaxMembers];
  int count_ = 0;
  int caller_ = -1;
};

}  // namespace fx
