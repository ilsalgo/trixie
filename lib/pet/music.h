#pragma once
#include <stdint.h>
// Riconosce un ritmo regolare dal solo livello sonoro (nessun campione audio).
class MusicDetector {
public:
  static constexpr float kMinLevel = 20;  // sotto e' silenzio, anche se un orologio ticchetta
  void update(uint32_t ms, float level, bool selfSound);
  bool playing() const { return playing_; }
  uint32_t beatMs() const { return beat_; }
  float phase() const { return phase_; }  // 0-2: due battiti, per ondeggiare da un lato e dall'altro
  float score() const { return score_; }
private:
  static const int kBins = 512, kBinMs = 20;
  bool analyse();
  float nov_[kBins] = {}, s_[kBins] = {};  // nov_ < 0: non valido (suonava lui)
  float prev_[4] = {}, avg_ = 0, phase_ = 0, peak_ = 4, score_ = 0;
  int head_ = 0, filled_ = 0, good_ = 0, bad_ = 0, skip_ = 4, pi_ = 0;
  bool started_ = false, playing_ = false;
  uint32_t binAt_ = 0, checkAt_ = 0, heardAt_ = 0, beat_ = 500;
};
