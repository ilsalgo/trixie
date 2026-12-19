#include <unity.h>
#include "gesture.h"
void setUp() {} void tearDown() {}
static void swipe(GestureDetector& g, uint32_t t0, uint32_t dur, int px, int& strokes, uint32_t& last, uint32_t& minGap) {
  for (uint32_t t = 0; t <= dur; t += 20) {
    if (g.update(t0 + t, true, 60 + int(px * t / dur), 120) == Gesture::Stroke) {
      if (strokes) { uint32_t gap = t0 + t - last; if (gap < minGap) minGap = gap; }
      last = t0 + t; strokes++;
    }
  }
}
void test_stroke() { GestureDetector g; int n = 0; uint32_t l = 0, m = ~0u; swipe(g, 0, 400, 100, n, l, m); TEST_ASSERT_EQUAL(1, n); }
void test_stroke_repeats_slowly() { GestureDetector g; int n = 0; uint32_t l = 0, m = ~0u;
  for (int i = 0; i < 6; i++) swipe(g, i * 420, 400, (i % 2) ? -100 : 100, n, l, m);
  TEST_ASSERT_GREATER_THAN(2, n); TEST_ASSERT_GREATER_OR_EQUAL_UINT32(400, m); }
void test_still_finger() { GestureDetector g; for (uint32_t t = 0; t < 10000; t += 20) TEST_ASSERT_TRUE(g.update(t, true, 120 + (t / 20) % 2, 120) == Gesture::None); }
static int tap(GestureDetector& g, int count, int gap) { int n = 0;
  for (int i = 0; i < count; i++) { uint32_t t = i * gap; g.update(t, true, 120, 120); if (g.update(t + 80, false, 0, 0) == Gesture::Tickle) n++; } return n; }
void test_one_tap() { GestureDetector g; TEST_ASSERT_EQUAL(0, tap(g, 1, 250)); }
void test_tickle() { GestureDetector g; TEST_ASSERT_EQUAL(1, tap(g, 4, 250)); }
void test_slow_taps() { GestureDetector g; TEST_ASSERT_EQUAL(0, tap(g, 8, 700)); }
int main() { UNITY_BEGIN(); RUN_TEST(test_stroke); RUN_TEST(test_stroke_repeats_slowly); RUN_TEST(test_still_finger); RUN_TEST(test_one_tap); RUN_TEST(test_tickle); RUN_TEST(test_slow_taps); return UNITY_END(); }
