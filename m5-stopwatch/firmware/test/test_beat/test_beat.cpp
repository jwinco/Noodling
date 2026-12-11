#include <unity.h>

#include <cmath>

#include "fx/audio.h"
#include "fx/beat.h"

namespace {

constexpr float kDt = 1.0f / 30.0f;  // a slow watch frame rate

// A bass level in dB, `seconds` into a track with a kick every `interval`
// seconds: it jumps to `kickDb` and dies away to `restDb`. A weaker bass note
// can sit between the kicks.
struct Track {
  float interval = 0.5f;
  float kickDb = -20.0f;
  float restDb = -40.0f;
  float noteDb = -120.0f;  // an off-beat bass note, at half the interval
  float levelAt(float seconds) const {
    const float sinceKick = std::fmod(seconds, interval);
    const float kick = restDb + (kickDb - restDb) * std::exp(-sinceKick / 0.08f);
    const float sinceNote = std::fmod(seconds + interval * 0.5f, interval);
    const float note = restDb + (noteDb - restDb) * std::exp(-sinceNote / 0.08f);
    return kick > note ? kick : note;
  }
};

// Plays `seconds` of the track and returns how many beats were found.
int play(fx::BeatTracker& tracker, const Track& track, float seconds, float startAt = 0.0f) {
  int beats = 0;
  const int frames = static_cast<int>(std::lround(seconds / kDt));
  for (int i = 0; i < frames; ++i) {
    const float t = startAt + i * kDt;
    tracker.update(kDt, track.levelAt(t), -30.0f, -40.0f);
    if (tracker.beat()) ++beats;
  }
  return beats;
}

// ---- Through the analyser, as the patterns hear it ----

constexpr float kRate = 16000.0f;
constexpr float kTwoPi = 6.2831853f;
constexpr int kFrameSamples = 533;  // 30 frames a second

// Makes sound a frame at a time and runs the tracker on it, as a pattern does.
struct Room {
  fx::AudioAnalyzer audio;
  fx::BeatTracker tracker;
  uint32_t noise = 12345;
  int sample = 0;
  int beats = 0;
  Room() { audio.reset(kRate); }

  float hiss(float amplitude) {
    noise = noise * 1664525u + 1013904223u;
    return amplitude * (static_cast<float>(noise >> 8) / 8388608.0f - 1.0f);
  }
  // A kick: a falling sine, 110 Hz down to 50 Hz, dying away in 0.15 s.
  static float kick(float since, float amplitude) {
    if (since < 0.0f || since > 0.4f) return 0.0f;
    const float phase = kTwoPi * (50.0f * since + 60.0f * 0.03f * (1.0f - std::exp(-since / 0.03f)));
    return amplitude * std::exp(-since / 0.15f) * std::sin(phase);
  }
  // Plays one frame. `level(t)` returns the sample at t seconds.
  template <typename F>
  void frame(F level) {
    int16_t chunk[kFrameSamples];
    for (int i = 0; i < kFrameSamples; ++i, ++sample) {
      float v = level(sample / kRate);
      if (v > 1.0f) v = 1.0f;
      if (v < -1.0f) v = -1.0f;
      chunk[i] = static_cast<int16_t>(std::lround(v * 32767.0f));
    }
    audio.push(chunk, kFrameSamples);
    tracker.update(kFrameSamples / kRate, audio);
    if (tracker.beat()) ++beats;
  }
  float now() const { return sample / kRate; }
};

// Kicks every `interval` seconds from `from`, over a little hiss. `skip`, if
// not negative, is a kick left out.
void playKicks(Room& room, float seconds, float interval = 0.5f, int skip = -1) {
  const float until = room.now() + seconds;
  while (room.now() < until) {
    room.frame([&](float t) {
      const int n = static_cast<int>(t / interval);
      const float since = t - n * interval;
      return (n == skip ? 0.0f : Room::kick(since, 0.5f)) + room.hiss(0.01f);
    });
  }
}

}  // namespace

void setUp() {}
void tearDown() {}

static void test_finds_each_kick() {
  fx::BeatTracker tracker;
  Track track;
  TEST_ASSERT_INT_WITHIN(1, 16, play(tracker, track, 8.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.03f, 0.5f, tracker.interval());
}

static void test_follows_a_faster_tempo() {
  fx::BeatTracker tracker;
  Track track;
  track.interval = 60.0f / 174.0f;  // drum and bass
  play(tracker, track, 6.0f);
  TEST_ASSERT_FLOAT_WITHIN(0.03f, track.interval, tracker.interval());
}

static void test_ignores_a_weaker_bass_line_between_kicks() {
  fx::BeatTracker tracker;
  Track track;
  track.noteDb = -30.0f;  // 10 dB under the kick
  TEST_ASSERT_INT_WITHIN(1, 16, play(tracker, track, 8.0f));
}

static void test_works_the_same_in_a_quiet_room() {
  fx::BeatTracker tracker;
  Track track;
  track.kickDb = -45.0f;
  track.restDb = -60.0f;
  TEST_ASSERT_INT_WITHIN(1, 16, play(tracker, track, 8.0f));
}

static void test_silence_has_no_beats() {
  fx::BeatTracker tracker;
  for (int i = 0; i < 300; ++i) {
    tracker.update(kDt, -120.0f, -120.0f, -120.0f);
    TEST_ASSERT_FALSE(tracker.beat());
  }
  TEST_ASSERT_EQUAL_UINT32(0, tracker.count());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, tracker.pulse());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, tracker.energy());
}

static void test_never_faster_than_the_shortest_gap() {
  fx::BeatTracker tracker;
  Track track;
  track.interval = 0.15f;  // far faster than any kick
  const int beats = play(tracker, track, 6.0f);
  TEST_ASSERT_TRUE(beats <= static_cast<int>(6.0f / fx::BeatConfig().minInterval) + 1);
}

static void test_pulse_jumps_on_a_beat_and_dies_away() {
  fx::BeatTracker tracker;
  Track track;
  play(tracker, track, 2.0f);
  // Run to the next beat.
  float t = 2.0f;
  while (!tracker.beat()) {
    tracker.update(kDt, track.levelAt(t), -30.0f, -40.0f);
    t += kDt;
  }
  TEST_ASSERT_EQUAL_FLOAT(1.0f, tracker.pulse());
  TEST_ASSERT_TRUE(tracker.phase() < 0.1f);
  float last = tracker.pulse();
  for (int i = 0; i < 8; ++i) {
    t += kDt;
    tracker.update(kDt, track.levelAt(t), -30.0f, -40.0f);
    TEST_ASSERT_TRUE(tracker.pulse() < last);
    last = tracker.pulse();
  }
  TEST_ASSERT_TRUE(tracker.phase() > 0.4f);
}

static void test_levels_stay_between_0_and_1() {
  fx::BeatTracker tracker;
  const float levels[] = {-120.0f, -60.0f, -10.0f, 0.0f, 6.0f, -30.0f};
  for (float db : levels) {
    for (int i = 0; i < 20; ++i) {
      tracker.update(kDt, db, db, db);
      TEST_ASSERT_TRUE(tracker.bass() >= 0.0f && tracker.bass() <= 1.0f);
      TEST_ASSERT_TRUE(tracker.energy() >= 0.0f && tracker.energy() <= 1.0f);
      TEST_ASSERT_TRUE(tracker.phase() >= 0.0f && tracker.phase() <= 1.0f);
    }
  }
}

static void test_a_long_hitch_or_bad_input_does_no_harm() {
  fx::BeatTracker tracker;
  Track track;
  play(tracker, track, 2.0f);
  tracker.update(5.0f, track.levelAt(2.0f), -30.0f, -40.0f);
  tracker.update(kDt, NAN, NAN, NAN);
  tracker.update(-1.0f, -20.0f, -30.0f, -40.0f);
  TEST_ASSERT_INT_WITHIN(1, 8, play(tracker, track, 4.0f, 2.1f));
}

static void test_reset_forgets_everything() {
  fx::BeatTracker tracker;
  Track track;
  play(tracker, track, 3.0f);
  tracker.reset();
  TEST_ASSERT_EQUAL_UINT32(0, tracker.count());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, tracker.pulse());
  TEST_ASSERT_EQUAL_FLOAT(0.5f, tracker.interval());
}


// A loud hiss (a fan, a crowd's roar) flickers the lows. Now and then a
// flicker passes for a kick, but it never settles into a rhythm.
static void test_room_hiss_has_no_rhythm() {
  static Room room;
  for (int i = 0; i < 300; ++i) {
    room.frame([&](float) { return room.hiss(0.02f); });
    TEST_ASSERT_FALSE(room.tracker.locked());
  }
  TEST_ASSERT_TRUE(room.tracker.count() <= 2);  // in 10 s
}

static void test_a_steady_hum_has_no_beats() {
  static Room room;
  for (int i = 0; i < 300; ++i) {
    room.frame([&](float t) { return 0.3f * std::sin(kTwoPi * 60.0f * t) + room.hiss(0.01f); });
  }
  TEST_ASSERT_EQUAL_UINT32(0, room.tracker.count());
}

static void test_locks_on_to_real_kicks() {
  static Room room;
  playKicks(room, 4.0f);
  TEST_ASSERT_TRUE(room.tracker.locked());
  TEST_ASSERT_FLOAT_WITHIN(0.02f, 0.5f, room.tracker.interval());
  room.beats = 0;
  playKicks(room, 4.0f);
  TEST_ASSERT_INT_WITHIN(1, 8, room.beats);
}

// Once it has the rhythm, a kick it doesn't hear still gets its beat.
static void test_fills_in_a_missed_kick() {
  static Room room;
  playKicks(room, 4.0f);
  room.beats = 0;
  playKicks(room, 2.0f, 0.5f, 10);  // kick 10 (at 5 s) is missing
  TEST_ASSERT_EQUAL_INT(4, room.beats);
}

// Once it has the rhythm, a hit halfway between kicks is not a beat.
static void test_ignores_one_hit_between_beats() {
  static Room room;
  playKicks(room, 4.0f);
  room.beats = 0;
  const float until = room.now() + 2.0f;
  while (room.now() < until) {
    room.frame([&](float t) {
      const float since = t - static_cast<int>(t / 0.5f) * 0.5f;
      return Room::kick(since, 0.5f) + Room::kick(t - 5.25f, 0.5f) + room.hiss(0.01f);
    });
  }
  TEST_ASSERT_EQUAL_INT(4, room.beats);
}

// Talking: syllables of a voice (a 140 Hz buzz with its overtones) at
// uneven times. It has some low end, but it is mostly in the voice range.
static void test_talking_is_not_a_beat() {
  static Room room;
  const float starts[] = {0.2f, 0.45f, 0.9f, 1.3f, 1.42f, 2.1f, 2.5f, 2.62f, 3.3f, 3.9f,
                          4.05f, 4.6f, 5.4f, 5.75f, 6.2f, 6.33f, 7.0f, 7.5f, 8.1f, 8.6f};
  for (int i = 0; i < 300; ++i) {
    room.frame([&](float t) {
      float v = room.hiss(0.01f);
      for (float s : starts) {
        const float since = t - s;
        if (since < 0.0f || since > 0.22f) continue;
        const float envelope = std::sin(3.14159f * since / 0.22f);
        for (int h = 1; h <= 12; ++h) {
          v += 0.25f / h * envelope * std::sin(kTwoPi * 140.0f * h * t);
        }
      }
      return v;
    });
  }
  TEST_ASSERT_TRUE(room.tracker.count() <= 2);
}

// When the music stops, so do the beats, and the rhythm is forgotten.
static void test_lets_go_when_the_music_stops() {
  static Room room;
  playKicks(room, 4.0f);
  TEST_ASSERT_TRUE(room.tracker.locked());
  room.beats = 0;
  for (int i = 0; i < 90; ++i) room.frame([&](float) { return room.hiss(0.005f); });
  TEST_ASSERT_TRUE(room.beats <= 1);  // the beat due as it stopped, at most
  TEST_ASSERT_FALSE(room.tracker.locked());
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_finds_each_kick);
  RUN_TEST(test_follows_a_faster_tempo);
  RUN_TEST(test_ignores_a_weaker_bass_line_between_kicks);
  RUN_TEST(test_works_the_same_in_a_quiet_room);
  RUN_TEST(test_silence_has_no_beats);
  RUN_TEST(test_never_faster_than_the_shortest_gap);
  RUN_TEST(test_pulse_jumps_on_a_beat_and_dies_away);
  RUN_TEST(test_levels_stay_between_0_and_1);
  RUN_TEST(test_a_long_hitch_or_bad_input_does_no_harm);
  RUN_TEST(test_reset_forgets_everything);
  RUN_TEST(test_room_hiss_has_no_rhythm);
  RUN_TEST(test_a_steady_hum_has_no_beats);
  RUN_TEST(test_locks_on_to_real_kicks);
  RUN_TEST(test_fills_in_a_missed_kick);
  RUN_TEST(test_ignores_one_hit_between_beats);
  RUN_TEST(test_talking_is_not_a_beat);
  RUN_TEST(test_lets_go_when_the_music_stops);
  return UNITY_END();
}
