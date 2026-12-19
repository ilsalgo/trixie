#pragma once
#include <stdint.h>
#include "mood.h"
// A batteria si spegne dopo 10 minuti di sonno, o di uovo non toccato. Col cavo mai.
class PowerPolicy {
public:
  static const uint32_t kOffMs = 10 * 60000;
  bool shouldOff(uint32_t ms, Mood m, bool touched, bool plugged);
private:
  bool armed_ = false;
  uint32_t since_ = 0;
};
