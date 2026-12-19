#include "mood.h"
static const uint32_t kBored = 5 * 60000, kYawn = 8 * 60000;
void Pet::begin(uint32_t ms, bool hatched) {
  *this = Pet();
  active_ = lastMs_ = bornAt_ = ms;
  enter(hatched ? Mood::Calm : Mood::Egg, ms);
}
void Pet::enter(Mood m, uint32_t ms, uint32_t holdMs) { mood_ = m; since_ = ms; hold_ = holdMs; }
// Un rumore e' forte rispetto alla media recente: quello continuo diventa la nuova normalita'.
bool Pet::loud(const Inputs& in) {
  // Ignora la propria voce e i colpetti delle dita sulla scatola.
  if (in.selfSound || in.touched || mood_ == Mood::Purr) { selfRecent_ = true; selfAt_ = in.ms; }
  else if (selfRecent_ && in.ms - selfAt_ > 300) selfRecent_ = false;
  uint32_t dt = in.ms - lastMs_; lastMs_ = in.ms;
  if (selfRecent_) return false;
  if (!seeded_) { avg_ = in.mic; seeded_ = true; }
  if (warming_ && in.ms - bornAt_ < 1500) { avg_ += (in.mic - avg_) * .2f; return false; }
  bool l = in.mic > avg_ + 35;
  float k = dt / 1000.0f; if (k > 1) k = 1;
  avg_ += (in.mic - avg_) * k;
  warming_ = false;
  if (scared_ && in.ms - scaredAt_ < 5000) return false;
  scared_ = false;
  if (l) { scared_ = true; scaredAt_ = in.ms; }
  return l;
}
Mood Pet::update(const Inputs& in) {
  const uint32_t ms = in.ms;
  bool press = in.touched && !touched_;
  touched_ = in.touched;
  bool bang = loud(in);
  if (mood_ == Mood::Egg) {
    active_ = ms;
    if (press && ++eggTaps_ >= kEggTaps) enter(Mood::Happy, ms, 3000);
    return mood_;
  }
  if (in.touched || in.gesture != Gesture::None) active_ = ms;
  if (in.gesture == Gesture::Stroke) { enter(Mood::Purr, ms, 2000); return mood_; }
  if (in.gesture == Gesture::Tickle) { enter(Mood::Giggle, ms, 1500); return mood_; }
  if (hold_ && ms - since_ >= hold_) {
    if (mood_ == Mood::Startled) enter(Mood::Curious, ms, 3000);
    else if (mood_ == Mood::Yawn) enter(Mood::Sleep, ms);
    else enter(Mood::Calm, ms);
  }
  bool idle = mood_ == Mood::Bored || mood_ == Mood::Yawn || mood_ == Mood::Sleep;
  if (in.music) {
    active_ = ms;
    if (mood_ != Mood::Purr && mood_ != Mood::Giggle && mood_ != Mood::Dance) enter(Mood::Dance, ms);
    return mood_;
  }
  if (mood_ == Mood::Dance) { enter(Mood::Happy, ms, 3000); return mood_; }
  if (press && idle) { enter(Mood::Happy, ms, 3000); return mood_; }
  if (bang) {
    bool asleep = mood_ == Mood::Sleep;
    active_ = ms;
    enter(asleep ? Mood::Curious : Mood::Startled, ms, asleep ? 3000 : 1000);
    return mood_;
  }
  if (mood_ == Mood::Calm && ms - active_ >= kBored) enter(Mood::Bored, ms);
  else if (mood_ == Mood::Bored && ms - active_ >= kYawn) enter(Mood::Yawn, ms, 3000);
  return mood_;
}
