#include <unity.h>
#include "mood.h"
void setUp() {} void tearDown() {}
struct Sim {
  Pet p; uint32_t t; int mic = 10; bool self = false, music = false;
  Sim(uint32_t t0 = 0, bool h = true) : t(t0) { p.begin(t0, h); }
  Mood step(Gesture g = Gesture::None, bool touch = false) { t += 20; return p.update({t, g, touch, mic, self, music}); }
  Mood run(uint32_t ms) { Mood m = p.mood(); for (uint32_t i = 0; i < ms; i += 20) m = step(); return m; }
  int count(uint32_t ms, Mood w) { int n = 0; Mood b = p.mood(); for (uint32_t i = 0; i < ms; i += 20) { Mood m = step(); if (m == w && b != w) n++; b = m; } return n; }
};
#define IS(m, v) TEST_ASSERT_EQUAL((int)Mood::m, (int)(v))
void test_egg() { Sim s(0, false); for (int i = 0; i < 4; i++) { s.step(Gesture::None, true); IS(Egg, s.step()); }
  for (int i = 0; i < 3; i++) IS(Happy, s.step(Gesture::None, true)); IS(Calm, s.run(3100)); }
void test_egg_hold_is_one_tap() { Sim s(0, false); for (int i = 0; i < 100; i++) IS(Egg, s.step(Gesture::None, true)); }
void test_hatched_calm() { Sim s; IS(Calm, s.step()); }
void test_gestures() { Sim s; IS(Purr, s.step(Gesture::Stroke, true)); IS(Purr, s.run(1900)); IS(Calm, s.run(200));
  IS(Giggle, s.step(Gesture::Tickle)); IS(Giggle, s.run(1400)); IS(Calm, s.run(200)); }
void test_noise() { Sim s; s.run(2000); s.mic = 70; IS(Startled, s.step()); s.mic = 10; IS(Curious, s.run(1100)); IS(Calm, s.run(3100)); }
void test_constant_noise_once() { Sim s; s.run(2000); s.mic = 80; TEST_ASSERT_EQUAL(1, s.count(60000, Mood::Startled)); }
void test_own_voice() { Sim s; s.run(2000); s.self = true; s.mic = 90; TEST_ASSERT_EQUAL(0, s.count(1000, Mood::Startled));
  s.self = false; TEST_ASSERT_EQUAL(0, s.count(280, Mood::Startled)); s.mic = 10; TEST_ASSERT_EQUAL(0, s.count(1000, Mood::Startled)); }
static void toSleep(Sim& s) { IS(Calm, s.run(299000)); IS(Bored, s.run(2000)); IS(Bored, s.run(178000)); IS(Yawn, s.run(2000)); IS(Sleep, s.run(3100)); }
void test_lonely() { Sim s; toSleep(s); IS(Happy, s.step(Gesture::None, true)); }
void test_noise_while_asleep() { Sim s; toSleep(s); s.mic = 70; IS(Curious, s.step()); }
void test_wraparound() { Sim s(0xFFFFFFFFu - 60000); IS(Calm, s.run(120000)); Sim z(0xFFFFFFFFu - 200000); toSleep(z); }
void test_music() { Sim s; s.music = true; IS(Dance, s.step()); s.mic = 90; TEST_ASSERT_EQUAL(0, s.count(5000, Mood::Startled));
  IS(Purr, s.step(Gesture::Stroke, true)); IS(Dance, s.run(2100)); s.music = false; s.mic = 10; IS(Happy, s.step()); IS(Calm, s.run(3100)); }
void test_music_wakes() { Sim b; b.run(302000); IS(Bored, b.p.mood()); b.music = true; IS(Dance, b.step()); Sim s; toSleep(s); s.music = true; IS(Dance, s.step()); }
void test_own_thumps() { Sim s; s.run(3000); s.mic = 80; for (int i = 0; i < 5; i++) IS(Calm, s.step(Gesture::None, true)); IS(Calm, s.run(200)); s.mic = 10; IS(Calm, s.run(1000));
  s.step(Gesture::Stroke, true); s.mic = 80; IS(Purr, s.step()); }
void test_boot_transient() { Sim s; s.mic = 0; s.step(); s.mic = 60; TEST_ASSERT_EQUAL(0, s.count(5000, Mood::Startled)); }
int main() { UNITY_BEGIN(); RUN_TEST(test_egg); RUN_TEST(test_egg_hold_is_one_tap); RUN_TEST(test_hatched_calm); RUN_TEST(test_gestures); RUN_TEST(test_noise); RUN_TEST(test_constant_noise_once); RUN_TEST(test_own_voice); RUN_TEST(test_lonely); RUN_TEST(test_noise_while_asleep); RUN_TEST(test_wraparound); RUN_TEST(test_music); RUN_TEST(test_own_thumps); RUN_TEST(test_boot_transient); RUN_TEST(test_music_wakes); return UNITY_END(); }
