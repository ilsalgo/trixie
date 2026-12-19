#pragma once
#include <stdint.h>
enum class Gesture { None, Stroke, Tickle };
class GestureDetector {
public:
  Gesture update(uint32_t ms, bool down, int x, int y);
private:
  bool down_ = false;
  int ax_ = 0, ay_ = 0;
  float path_ = 0, total_ = 0;
  uint32_t segStart_ = 0, pressAt_ = 0;
  uint32_t taps_[4] = {};
  int tapCount_ = 0;
};
