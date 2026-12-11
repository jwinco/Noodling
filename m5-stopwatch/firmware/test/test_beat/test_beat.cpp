#include <unity.h>

#include <cmath>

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

static void test_hiss_in_a_silent_room_has_no_beats() {
  fx::BeatTracker tracker;
  uint32_t noise = 1;
  for (int i = 0; i < 300; ++i) {
    noise = noise * 1664525u + 1013904223u;
    const float jitter = static_cast<float>(noise >> 16) / 65536.0f * 6.0f;  // 0 to 6 dB
    tracker.update(kDt, -70.0f + jitter, -70.0f, -70.0f);
  }
  TEST_ASSERT_EQUAL_UINT32(0, tracker.count());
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

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_finds_each_kick);
  RUN_TEST(test_follows_a_faster_tempo);
  RUN_TEST(test_ignores_a_weaker_bass_line_between_kicks);
  RUN_TEST(test_works_the_same_in_a_quiet_room);
  RUN_TEST(test_silence_has_no_beats);
  RUN_TEST(test_hiss_in_a_silent_room_has_no_beats);
  RUN_TEST(test_never_faster_than_the_shortest_gap);
  RUN_TEST(test_pulse_jumps_on_a_beat_and_dies_away);
  RUN_TEST(test_levels_stay_between_0_and_1);
  RUN_TEST(test_a_long_hitch_or_bad_input_does_no_harm);
  RUN_TEST(test_reset_forgets_everything);
  return UNITY_END();
}
