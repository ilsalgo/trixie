#include "power.h"
bool PowerPolicy::shouldOff(uint32_t ms, Mood m, bool touched, bool plugged) {
  if (plugged || touched || (m != Mood::Sleep && m != Mood::Egg)) { armed_ = false; return false; }
  if (!armed_) { armed_ = true; since_ = ms; }
  return ms - since_ >= kOffMs;
}
