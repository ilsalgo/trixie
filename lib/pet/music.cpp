#include "music.h"
#include <math.h>
static const float kSpiky = .06f, kTop = .65f;
static const int kGood = 6;  // 3 s di conferme
void MusicDetector::update(uint32_t ms, float level, bool self) {
  if (!started_) { started_ = true; binAt_ = checkAt_ = heardAt_ = ms; avg_ = level; }
  else if (ms - binAt_ < kBinMs - 2) return;
  binAt_ = ms;
  float n = -1;
  if (self) skip_ = 4;
  else {
    avg_ += (level - avg_) * .02f;  // media su circa 1 s
    if (skip_ > 0) skip_--;
    else { n = level - (prev_[0] + prev_[1] + prev_[2] + prev_[3]) / 4; n = n < 0 ? 0 : n > 12 ? 12 : n; }
    prev_[pi_] = level; pi_ = (pi_ + 1) % 4;
  }
  nov_[head_] = n; head_ = (head_ + 1) % kBins;
  if (filled_ < kBins) filled_++;
  phase_ += float(kBinMs) / beat_;
  if (n > 1.5f && n > .6f * peak_) {  // attacco: riporta dolcemente la fase sul battito
    float e = phase_ - roundf(phase_);
    if (fabsf(e) < .3f) phase_ -= e * .25f; else phase_ -= e * .05f;
  }
  while (phase_ >= 2) phase_ -= 2;
  if (phase_ < 0) phase_ += 2;
  if (ms - checkAt_ < 500) return;
  checkAt_ = ms;
  int valid = 0;
  for (int i = 0; i < filled_; i++) valid += nov_[i] >= 0;
  if (valid < 150) {  // mentre fa le fusa non sente: conserva l'ultima impressione per un po'
    if (playing_ && ms - heardAt_ >= 10000) { playing_ = false; good_ = 0; }
    return;
  }
  heardAt_ = ms;
  if (analyse()) { bad_ = 0; if (good_ < kGood) good_++; if (good_ >= kGood) playing_ = true; }
  else { if (good_ > 0) good_--; if (++bad_ >= 4) { playing_ = false; bad_ = 4; } }
}
// Autocorrelazione degli attacchi: alta solo se si ripetono a intervalli regolari (60-200 bpm).
bool MusicDetector::analyse() {
  score_ = 0;
  if (avg_ < kMinLevel) return false;
  const int N = filled_;
  auto at = [&](int k) { return nov_[(head_ - N + k + 2 * kBins) % kBins]; };
  float sum = 0, e = 0, m4 = 0, recent = 0, top = 0; int cnt = 0, rc = 0;
  for (int i = 0; i < N; i++) {
    float v = at(i);
    if (v < 0) { s_[i] = -1; continue; }
    float a = i ? at(i - 1) : 0, b = i < N - 1 ? at(i + 1) : 0;
    s_[i] = v + .6f * ((a > 0 ? a : 0) + (b > 0 ? b : 0));
    sum += s_[i]; cnt++;
    if (v > top) top = v;
    if (i >= N - 100) { recent += s_[i]; rc++; }
  }
  const float mean = sum / cnt;
  peak_ = top;
  if (rc > 50 && recent / rc < .3f * mean) return false;  // gli attacchi sono finiti
  for (int i = 0; i < N; i++) if (s_[i] >= 0) { float d = (s_[i] - mean) * (s_[i] - mean); e += d; m4 += d * d; }
  e /= cnt;
  if (e < .05f) return false;
  static float r[103];
  for (int L = 14; L <= 102; L++) {
    float c = 0; int p = 0;
    for (int i = L; i < N; i++) if (s_[i] >= 0 && s_[i - L] >= 0) { c += (s_[i] - mean) * (s_[i - L] - mean); p++; }
    r[L] = p >= 60 ? c / p / e : 0;
  }
  float q[52] = {}, best = 0;
  for (int L = 15; L <= 50; L++) {  // il ritmo vero si ripete anche a distanza doppia
    float dbl = fmaxf(r[2 * L], fmaxf(r[2 * L - 1], r[2 * L + 1]));
    q[L] = (r[L] + dbl) / 2; if (r[L] < .2f || dbl < .2f) q[L] = 0;
    if (q[L] > best) best = q[L];
  }
  score_ = best;
  // Pochi picchi isolati (voce, colpi) si allineano per caso piu' facilmente: serve piu' certezza.
  const float spiky = m4 / cnt / (e * e);
  const float kBase = 5.4f / sqrtf(cnt);  // piu' ascolta, meno il caso lo inganna: .34 a 5 s, .24 a 10 s
  float need = kBase + kSpiky * (spiky - 4); need = need < kBase ? kBase : need > kTop ? kTop : need;
  if (best < (playing_ ? .75f : 1.f) * need) return false;
  const uint32_t old = beat_;
  for (int L = 15; L <= 50; L++) if (q[L] >= .8f * best && q[L] >= q[L - 1] && q[L] >= q[L + 1]) { beat_ = L * kBinMs; break; }
  if (!playing_ && good_ && (beat_ > old ? beat_ - old : old - beat_) > 40) good_ = 0;  // ritmo non stabile
  return true;
}
