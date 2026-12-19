#pragma once
#include <stdint.h>
#include "gesture.h"
enum class Mood { Egg, Calm, Happy, Purr, Giggle, Startled, Curious, Dance, Bored, Yawn, Sleep };
struct Inputs {
  uint32_t ms;
  Gesture gesture;
  bool touched;
  int mic;  // 0-100
  bool selfSound;
  bool music;
};
class Pet {
public:
  static const int kEggTaps = 5;
  void begin(uint32_t ms, bool hatched);
  Mood update(const Inputs& in);
  Mood mood() const { return mood_; }
  int eggTaps() const { return eggTaps_; }
private:
  void enter(Mood m, uint32_t ms, uint32_t holdMs = 0);
  bool loud(const Inputs& in);
  Mood mood_ = Mood::Egg;
  uint32_t since_ = 0, hold_ = 0, active_ = 0, bornAt_ = 0, selfAt_ = 0, scaredAt_ = 0;
  bool touched_ = false, selfRecent_ = false, scared_ = false, seeded_ = false, warming_ = true;
  float avg_ = 0;
  uint32_t lastMs_ = 0;
  int eggTaps_ = 0;
};
