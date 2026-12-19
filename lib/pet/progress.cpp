#include "progress.h"
int levelFor(uint32_t p) { return p >= 300 ? 4 : p >= 150 ? 3 : p >= 60 ? 2 : p >= 20 ? 1 : 0; }
bool valid(const Progress& p) { return p.version == Progress::kVersion; }
bool PlayCounter::addPlay(Progress& p, uint32_t ms) {
  if (any_ && ms - last_ < 5000) return false;
  any_ = true; last_ = ms;
  if (p.points != 0xFFFFFFFFu) p.points++;
  return true;
}
