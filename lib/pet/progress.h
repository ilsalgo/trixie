#pragma once
#include <stdint.h>
struct Progress {
  static const uint16_t kVersion = 1;
  uint16_t version = kVersion;
  bool hatched = false;
  uint32_t points = 0;
  bool muted = false;
};
int levelFor(uint32_t points);
bool valid(const Progress& p);
class PlayCounter {  // al massimo un punto ogni 5 s
public:
  bool addPlay(Progress& p, uint32_t ms);
private:
  bool any_ = false;
  uint32_t last_ = 0;
};
