#include "store.h"
#include <Preferences.h>
Progress loadProgress() {
  Preferences s; Progress p;
  if (!s.begin("pet", true)) return p;
  p.version = s.getUShort("version", 0); p.hatched = s.getBool("hatched", false);
  p.points = s.getUInt("points", 0); p.muted = s.getBool("muted", false);
  s.end();
  return valid(p) ? p : Progress();
}
void saveProgress(const Progress& p) {
  Preferences s;
  if (!s.begin("pet", false)) { log_e("memoria non disponibile"); return; }
  s.putBool("hatched", p.hatched); s.putUInt("points", p.points); s.putBool("muted", p.muted); s.putUShort("version", p.version);
  s.end();
}
