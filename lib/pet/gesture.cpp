#include "gesture.h"
#include <math.h>
Gesture GestureDetector::update(uint32_t ms, bool down, int x, int y) {
  if (down && !down_) {
    down_ = true; ax_ = x; ay_ = y; path_ = total_ = 0; segStart_ = pressAt_ = ms;
    return Gesture::None;
  }
  if (down) {
    float d = hypotf(x - ax_, y - ay_);
    if (d >= 4) { path_ += d; total_ += d; ax_ = x; ay_ = y; }  // sotto i 4 px e' tremolio
    if (ms - segStart_ >= 400 || (total_ == path_ && ms - segStart_ >= 250)) {
      bool ok = path_ >= 40;
      if (ok || ms - segStart_ >= 400) { path_ = 0; segStart_ = ms; if (ok) total_ += 1; }
      if (ok) { tapCount_ = 0; return Gesture::Stroke; }
    }
    return Gesture::None;
  }
  if (!down_) return Gesture::None;
  down_ = false;
  if (ms - pressAt_ > 350 || total_ >= 25) { tapCount_ = 0; return Gesture::None; }
  if (tapCount_ == 4) { taps_[0] = taps_[1]; taps_[1] = taps_[2]; taps_[2] = taps_[3]; tapCount_ = 3; }
  taps_[tapCount_++] = pressAt_;
  if (tapCount_ == 4 && ms - taps_[0] <= 1200) { tapCount_ = 0; return Gesture::Tickle; }
  return Gesture::None;
}
