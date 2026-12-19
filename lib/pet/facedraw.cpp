#include "facedraw.h"
#include <math.h>
static const Rgb kInk = {.13f, .11f, .20f}, kWhite = {1, 1, 1}, kPink = {1, .45f, .55f};
// Tempo ridotto con interi: resta fluido anche dopo settimane acceso.
static float turn(uint32_t ms, uint32_t period) { return float(ms % period) / period; }
static float wave(uint32_t ms, uint32_t period) { return sinf(turn(ms, period) * 6.2831853f); }
static Rgb hue(float h) {
  auto f = [&](float o) { float x = fabsf(fmodf(h + o, 1) * 6 - 3) - 1; return .55f + .4f * (x < 0 ? 0 : x > 1 ? 1 : x); };
  return {f(0), f(2 / 3.f), f(1 / 3.f)};
}
Face::Pose Face::target(const FaceInput& in) {
  //                      open  size  happy smile mouth mW   blush lx ly
  switch (in.mood) {
    case Mood::Happy:    return {1,   1.05f, 1,  1,   .55f, 1.2f, 1,  0, 0};
    case Mood::Purr:     return {.08f,1,    0,  .8f, 0,    .9f,  1,  0, 0};
    case Mood::Giggle:   return {1,   1,    1,  1,   .9f,  1.1f, 1,  0, 0};
    case Mood::Startled: return {1.1f,1.2f, 0,  0,   .8f,  .45f, 0,  0, 0};
    case Mood::Curious:  return {1.05f,1.1f,0,  .3f, .4f,  .4f,  0,  0, -.3f};
    case Mood::Dance:    return {1,   1.05f,1,  1,   .6f,  1.2f, 1,  0, 0};
    case Mood::Bored:    return {.5f, 1,    0,  0,   0,    .7f,  0,  0, .5f};
    case Mood::Yawn:     return {.08f,1,    0,  0,   1.2f, .8f,  0,  0, 0};
    case Mood::Sleep:    return {.05f,1,    0,  .4f, 0,    .5f,  .4f,0, 0};
    default:             return {1,   1,    0,  .6f, 0,    .9f,  .3f,0, 0};
  }
}
void Face::egg(Canvas& c, const FaceInput& in) {
  if (in.eggTaps != taps_) { taps_ = in.eggTaps; wobbleAt_ = in.ms; }
  float t = (in.ms - wobbleAt_) / 1000.f, idle = turn(in.ms, 4000) * 4;
  float w = t < .6f ? sinf(t * 40) * 9 * (1 - t / .6f) : idle < .5f ? sinf(idle * 38) * 3 : 0;
  c.fill({.16f, .17f, .32f});
  c.ellipse(120, 208, 62, 9, {.10f, .11f, .22f});
  const Rgb shell = {1, .95f, .84f}, spot = {.56f, .83f, .76f};
  for (int y = 36; y < 209; y++) {  // uovo a fette: piu' largo in basso
    float v = (y - 36) / 172.f, hw = 64 * sqrtf(fmaxf(0, 1 - (2 * v - 1) * (2 * v - 1))) * (.84f + .28f * v);
    c.span(y, 120 + w * (1 - v) - hw, 120 + w * (1 - v) + hw, shell);
  }
  c.ellipse(96 + w * .6f, 92, 13, 11, spot); c.ellipse(150 + w * .4f, 118, 16, 14, spot);
  c.ellipse(98 + w * .2f, 166, 17, 14, spot); c.ellipse(134 + w * .7f, 66, 8, 7, spot);
  static const float cr[][2] = {{66, 134}, {82, 122}, {96, 140}, {112, 124}, {128, 142}, {144, 126}, {160, 142}, {176, 130}};
  static const int from[] = {3, 2, 1, 0}, to[] = {4, 5, 6, 7};
  if (taps_ > 0) { int k = taps_ > 4 ? 3 : taps_ - 1;
    for (int i = from[k]; i < to[k]; i++) c.line(cr[i][0] + w * .4f, cr[i][1], cr[i + 1][0] + w * .4f, cr[i + 1][1], 3, kInk); }
}
void Face::draw(Canvas& c, const FaceInput& in) {
  const uint32_t ms = in.ms;
  if (!init_) { init_ = true; last_ = ms; blinkAt_ = ms + 2000; glanceAt_ = ms + 1500; wobbleAt_ = ms - 1000; taps_ = in.eggTaps; p_ = target(in); }
  if (in.mood == Mood::Egg) { last_ = ms; egg(c, in); return; }
  Pose g = target(in);
  if (in.touching) { gx_ = in.lookX; gy_ = in.lookY; glanceAt_ = ms + 900; }
  else if (int32_t(ms - glanceAt_) >= 0) {
    bool rest = rnd(2); gx_ = rest ? 0 : (int(rnd(200)) - 100) / 120.f; gy_ = rest ? 0 : (int(rnd(200)) - 100) / 160.f;
    glanceAt_ = ms + 900 + rnd(2200);
  }
  g.lookX += gx_; g.lookY += gy_;
  float k = 1 - expf(-float(ms - last_) / 60);  // ~95% in 180 ms
  last_ = ms;
  float *a = &p_.open, *b = &g.open;
  for (unsigned i = 0; i < sizeof(Pose) / sizeof(float); i++) a[i] += (b[i] - a[i]) * k;
  float blink = 1;
  int32_t bt = int32_t(ms - blinkAt_);
  if (bt >= 0) { if (bt < 160) blink = fabsf(bt - 80) / 80.f; else blinkAt_ = ms + 2000 + rnd(4000); }

  Rgb bg = in.level >= 4 ? hue(turn(ms, 40000)) : in.level >= 2 ? Rgb{1, .78f, .62f} : Rgb{.58f, .86f, .80f};
  if (in.mood == Mood::Sleep) bg = mix(bg, {.14f, .15f, .32f}, .6f);
  c.fill(bg);
  c.ellipse(120, 128, 96, 92, mix(bg, kWhite, in.mood == Mood::Sleep ? .06f : .22f));

  float ox = 0, oy = wave(ms, 3900) * 2, tilt = 0;
  if (in.mood == Mood::Giggle) { ox = wave(ms, 140) * 4; oy = wave(ms, 203) * 3; }
  if (in.mood == Mood::Purr) ox = wave(ms, 90) * 1.2f;
  if (in.mood == Mood::Startled) oy = -8;
  if (in.mood == Mood::Curious) tilt = 8;
  if (in.mood == Mood::Dance) {
    float ph = in.beatPhase;
    oy = 4 - 14 * fabsf(sinf(ph * 3.14159f)); ox = 12 * sinf(ph * 3.14159f); tilt = 10 * sinf(ph * 3.14159f);
  }
  const float ey = 104 + oy;
  for (int side = -1; side <= 1; side += 2) {
    float ex = 120 + ox + side * 47, y = ey + side * tilt;
    if (in.level >= 1) c.ellipse(120 + ox + side * 76, y + 42, 17, 11, kPink, .75f * p_.blush);
    if (p_.happy > .5f) {
      if (in.level >= 3) c.star(ex, y, 31, wave(ms, 2100) * .2f, {1, .80f, .15f});
      else c.curve(ex, y + 12, 24, -26, 11, kInk);
      continue;
    }
    float open = p_.open * (in.mood == Mood::Purr || in.mood == Mood::Sleep ? 1 : blink);
    float rx = 25 * p_.size, ry = 34 * p_.size * open, lx = p_.lookX * 11, ly = p_.lookY * 9;
    if (ry < 7) { c.curve(ex, y - 2, 24, 13, 9, kInk); continue; }
    c.ellipse(ex + lx, y + ly, rx, ry, kInk);
    float hs = open > 1 ? 1 : open;
    c.ellipse(ex + lx - 8, y + ly - 13 * open, 9 * hs, 10 * hs, kWhite);
    c.ellipse(ex + lx + 9, y + ly + 13 * open, 4.5f * hs, 4.5f * hs, kWhite, .8f);
    if (in.mood == Mood::Bored) c.line(ex - 27, y + ly - ry + 2, ex + 27, y + ly - ry + 2, 7, kInk);
  }
  float mx = 120 + ox + p_.lookX * 5, my = 158 + oy;
  if (p_.mouth > .1f) {
    float rx = 20 * p_.mouthW, ry = 18 * p_.mouth;
    c.ellipse(mx, my + 6, rx, ry, kInk);
    if (ry > 8) c.ellipse(mx, my + 6 + ry * .5f, rx * .6f, ry * .36f, kPink);
  } else c.curve(mx, my, 18 * p_.mouthW, 12 * p_.smile, 7, kInk);

  if (in.mood == Mood::Sleep) for (int i = 0; i < 3; i++) {
    float u = turn(ms + i * 1000, 3000), z = 5 + 8 * u, x = 168 + 22 * u, y = 78 - 48 * u;
    Rgb q = mix(bg, kWhite, .8f * sinf(u * 3.14159f));
    c.line(x - z, y - z, x + z, y - z, 3, q); c.line(x + z, y - z, x - z, y + z, 3, q); c.line(x - z, y + z, x + z, y + z, 3, q);
  }
  if (in.mood == Mood::Dance) for (int i = 0; i < 2; i++) {
    float u = turn(ms + i * 1200, 2400), x = (i ? 196 : 44) + 8 * sinf(u * 9), y = 92 - 50 * u;
    Rgb q = mix(bg, kInk, .75f * sinf(u * 3.14159f));
    c.ellipse(x, y, 7, 5.5f, q); c.line(x + 6, y, x + 6, y - 22, 3, q); c.line(x + 6, y - 22, x + 14, y - 16, 4, q);
  }
}
