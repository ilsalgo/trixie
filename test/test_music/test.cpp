#include <stdio.h>
#include <unity.h>
#include <stdlib.h>
#include "music.h"
void setUp() { srand(7); } void tearDown() {}
struct Sim { MusicDetector d; uint32_t t = 0; bool ever = false;
  void feed(float level, bool self = false) { t += 20; d.update(t, level, self); ever |= d.playing(); } };
static int noise(int n) { return rand() % (2 * n + 1) - n; }
// base + colpo che decade, come una batteria sopra un accompagnamento
static int beatLevel(uint32_t since, int base, int hit) { int h = hit - int(since) * hit / 200; return base + (h > 0 ? h : 0) + noise(2); }
static void rhythm(Sim& s, int period, uint32_t ms, int base, int hit) { uint32_t t0 = s.t; while (s.t - t0 < ms) s.feed(beatLevel((s.t - t0) % period, base, hit)); }
void test_120bpm() { Sim s; rhythm(s, 500, 8000, 40, 20); TEST_ASSERT_TRUE(s.d.playing()); TEST_ASSERT_UINT32_WITHIN(40, 500, s.d.beatMs()); }
void test_90bpm_soft() { Sim s; rhythm(s, 660, 8000, 35, 10); TEST_ASSERT_TRUE(s.d.playing()); TEST_ASSERT_UINT32_WITHIN(40, 660, s.d.beatMs()); }
void test_stops() { Sim s; rhythm(s, 500, 8000, 40, 20); for (int i = 0; i < 200; i++) s.feed(8 + noise(1)); TEST_ASSERT_FALSE(s.d.playing()); }
void test_constant_noise() { Sim s; for (int i = 0; i < 6000; i++) s.feed(50 + noise(3)); TEST_ASSERT_FALSE(s.ever); }
void test_irregular() { int bad = 0; for (int k = 0; k < 20; k++) { srand(k); Sim s; for (int i = 0; i < 60; i++) rhythm(s, 5000, 200 + rand() % 900, 30, 25); bad += s.ever; } TEST_ASSERT_EQUAL(0, bad); }
void test_single_hit() { Sim s; for (int i = 0; i < 100; i++) s.feed(10); s.feed(90); for (int i = 0; i < 400; i++) s.feed(10); TEST_ASSERT_FALSE(s.ever); }
void test_self_sound() { Sim s; for (int i = 0; i < 500; i++) s.feed(i % 25 < 5 ? 80 : 20, true); TEST_ASSERT_FALSE(s.ever); }
static float gauss() { float a = 0; for (int i = 0; i < 12; i++) a += rand() / float(RAND_MAX); return a - 6; }
void test_clock_is_not_music() { int bad = 0; for (int k = 0; k < 20; k++) { srand(k); Sim s; for (int i = 0; i < 3000; i++) s.feed((i % 50 ? 17 : 27) + noise(1)); bad += s.ever; } TEST_ASSERT_EQUAL(0, bad); }
// colpo forte quanto il resto del brano (+3 dB = 4.3 unita'), fruscio di 1 dB
void test_compressed_music() { int ok = 0; for (int k = 0; k < 20; k++) { srand(k); Sim s; for (int i = 0; i < 750; i++) { float h = 4.3f - (i % 25) * .43f; s.feed(int(55 + (h > 0 ? h : 0) + 1.4f * gauss() + .5f)); } ok += s.ever; } TEST_ASSERT_GREATER_OR_EQUAL(18, ok); }
// Come misurato sulla scheda: livello 30-45, ritmo debole (circa 0.30 su 5 s)
static float weakScore = 0;
void test_board_music() { int ok = 0; float sum = 0; for (int k = 0; k < 20; k++) { srand(k); Sim s; float drift = 0; for (int i = 0; i < 1000; i++) { drift += .15f * gauss() - drift * .01f; float h = 2.85f - (i % 27) * .285f;
  s.feed(37 + drift + (h > 0 ? h : 0) + 1.5f * gauss()); if (i == 260) sum += s.d.score(); } ok += s.ever; } weakScore = sum / 20; printf("ritmo medio a 5 s: %.2f, rilevate %d/20\n", weakScore, ok); TEST_ASSERT_GREATER_OR_EQUAL(18, ok); }
void test_plain_hiss_many() { int bad = 0; for (int k = 0; k < 40; k++) { srand(k); Sim s; for (int i = 0; i < 6000; i++) s.feed(int(55 + 1.4f * gauss() + .5f)); bad += s.ever; } TEST_ASSERT_LESS_OR_EQUAL(1, bad); }
void test_strokes_keep_dancing() { Sim s; rhythm(s, 500, 8000, 40, 20); TEST_ASSERT_TRUE(s.d.playing());
  for (int i = 0; i < 300; i++) { s.feed(80, true); TEST_ASSERT_TRUE(s.d.playing()); }
  uint32_t t0 = s.t; while (s.t - t0 < 6000) { s.feed(beatLevel(s.t % 500, 40, 20)); TEST_ASSERT_TRUE(s.d.playing()); } }
void test_phase_follows_beat() { Sim s; rhythm(s, 500, 12000, 40, 20); float lo = 9, hi = -1;
  for (int i = 0; i < 100; i++) { s.feed(beatLevel(s.t % 500, 40, 20)); float p = s.d.phase(); if (p < lo) lo = p; if (p > hi) hi = p; }
  TEST_ASSERT_TRUE(lo >= 0 && lo < .1f && hi > 1.9f && hi < 2); }
void test_speech() { int bad = 0; for (int k = 0; k < 20; k++) { srand(k); Sim s; while (s.t < 60000) { if (rand() % 8 == 0) for (int i = 0; i < 20; i++) s.feed(32 + noise(2));
  int len = 280 * (1 + .35f * gauss()), hit = 12 + rand() % 18; if (len < 100) len = 100; uint32_t t0 = s.t; while (int(s.t - t0) < len) s.feed(beatLevel(s.t - t0, 34, hit)); } bad += s.ever; } TEST_ASSERT_LESS_OR_EQUAL(2, bad); }
int main() { UNITY_BEGIN(); RUN_TEST(test_120bpm); RUN_TEST(test_90bpm_soft); RUN_TEST(test_stops); RUN_TEST(test_constant_noise); RUN_TEST(test_irregular); RUN_TEST(test_single_hit); RUN_TEST(test_self_sound); RUN_TEST(test_clock_is_not_music); RUN_TEST(test_compressed_music); RUN_TEST(test_board_music); RUN_TEST(test_plain_hiss_many); RUN_TEST(test_strokes_keep_dancing); RUN_TEST(test_phase_follows_beat); RUN_TEST(test_speech); return UNITY_END(); }
