#include <unity.h>
#include "progress.h"
void setUp() {} void tearDown() {}
void test_levels() { const uint32_t p[] = {0, 19, 20, 59, 60, 149, 150, 299, 300, 4000000000u}; const int l[] = {0, 0, 1, 1, 2, 2, 3, 3, 4, 4};
  for (int i = 0; i < 10; i++) TEST_ASSERT_EQUAL(l[i], levelFor(p[i])); }
void test_rate() { Progress p; PlayCounter c; for (uint32_t t = 0; t < 20000; t += 20) c.addPlay(p, t); TEST_ASSERT_EQUAL_UINT32(4, p.points); }
void test_never_wraps() { Progress p; p.points = 0xFFFFFFFFu; PlayCounter c; c.addPlay(p, 0); TEST_ASSERT_EQUAL_UINT32(0xFFFFFFFFu, p.points); }
void test_valid() { Progress p; TEST_ASSERT_TRUE(valid(p)); p.version = 77; TEST_ASSERT_FALSE(valid(p)); p.version = 0; TEST_ASSERT_FALSE(valid(p)); }
int main() { UNITY_BEGIN(); RUN_TEST(test_levels); RUN_TEST(test_rate); RUN_TEST(test_never_wraps); RUN_TEST(test_valid); return UNITY_END(); }
