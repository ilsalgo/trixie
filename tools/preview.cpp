// Anteprima: foglio PPM con tutte le espressioni. Uso: preview out.ppm
#include <stdio.h>
#include <vector>
#include "facedraw.h"
int main(int, char** v) {
  struct S { Mood m; int level, taps; } s[] = {{Mood::Egg,0,0},{Mood::Egg,0,2},{Mood::Egg,0,4},{Mood::Calm,0,0},{Mood::Happy,0,0},{Mood::Purr,1,0},
    {Mood::Giggle,1,0},{Mood::Startled,1,0},{Mood::Curious,1,0},{Mood::Dance,1,0},{Mood::Bored,2,0},{Mood::Yawn,2,0},{Mood::Sleep,2,0},{Mood::Happy,3,0},{Mood::Calm,4,0},{Mood::Dance,4,0}};
  const int C = 4, R = 4; std::vector<unsigned char> o(C * R * 240 * 240 * 3);
  for (int k = 0; k < 16; k++) {
    std::vector<uint16_t> b(240 * 240); Canvas c(b.data()); Face f; FaceInput in; in.mood = s[k].m; in.level = s[k].level; in.eggTaps = s[k].taps;
    for (in.ms = 5000; in.ms < 6300; in.ms += 33) { in.beatPhase = (in.ms % 1000) / 500.f; f.draw(c, in); }
    for (int y = 0; y < 240; y++) for (int x = 0; x < 240; x++) {
      uint16_t p = b[y * 240 + x]; p = (p >> 8) | (p << 8);
      bool inside = (x - 119.5) * (x - 119.5) + (y - 119.5) * (y - 119.5) < 14400;
      unsigned char* q = &o[((k / C * 240 + y) * C * 240 + k % C * 240 + x) * 3];
      q[0] = inside ? (p >> 11) * 255 / 31 : 0; q[1] = inside ? ((p >> 5) & 63) * 255 / 63 : 0; q[2] = inside ? (p & 31) * 255 / 31 : 0;
    }
  }
  FILE* f = fopen(v[1], "wb"); fprintf(f, "P6 %d %d 255\n", C * 240, R * 240); fwrite(o.data(), 1, o.size(), f); fclose(f);
}
