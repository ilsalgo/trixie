#include <unity.h>
#include "power.h"
void setUp() {} void tearDown() {}
static bool run(PowerPolicy& p, uint32_t& t, uint32_t ms, Mood m, bool plug = false) { bool o = false; for (uint32_t i = 0; i < ms; i += 100) { t += 100; o |= p.shouldOff(t, m, false, plug); } return o; }
void test_sleep() { PowerPolicy p; uint32_t t = 0xFFFFFFFFu - 60000; TEST_ASSERT_FALSE(run(p, t, 599000, Mood::Sleep)); TEST_ASSERT_TRUE(run(p, t, 2000, Mood::Sleep)); }
void test_egg() { PowerPolicy p; uint32_t t = 0; TEST_ASSERT_FALSE(run(p, t, 500000, Mood::Egg)); p.shouldOff(t, Mood::Egg, true, false); TEST_ASSERT_FALSE(run(p, t, 599000, Mood::Egg)); TEST_ASSERT_TRUE(run(p, t, 2000, Mood::Egg)); }
void test_plugged() { PowerPolicy p; uint32_t t = 0; TEST_ASSERT_FALSE(run(p, t, 3600000, Mood::Sleep, true)); TEST_ASSERT_FALSE(run(p, t, 599000, Mood::Sleep)); }
void test_awake() { PowerPolicy p; uint32_t t = 0; TEST_ASSERT_FALSE(run(p, t, 3600000, Mood::Dance)); run(p, t, 590000, Mood::Sleep); run(p, t, 3000, Mood::Curious); TEST_ASSERT_FALSE(run(p, t, 590000, Mood::Sleep)); }
int main() { UNITY_BEGIN(); RUN_TEST(test_sleep); RUN_TEST(test_egg); RUN_TEST(test_plugged); RUN_TEST(test_awake); return UNITY_END(); }
