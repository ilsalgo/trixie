#include "canvas.h"
#include <math.h>
static uint16_t sw(uint16_t v) { return (v >> 8) | (v << 8); }
static uint16_t pack(Rgb c) { return (uint16_t(c.r * 31 + .5f) << 11) | (uint16_t(c.g * 63 + .5f) << 5) | uint16_t(c.b * 31 + .5f); }
static float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }
static float dist(float a, float b) { return sqrtf(a * a + b * b); }
static int lo(float v) { return v < 0 ? 0 : int(v); }
static int hi(float v, int m) { return v > m - 1 ? m - 1 : int(ceilf(v)); }
void Canvas::fill(Rgb c) { uint16_t v = sw(pack(c)); for (int i = 0; i < W * H; i++) buf_[i] = v; }
void Canvas::blend(int x, int y, Rgb c, float a) {
  if (a <= 0) return;
  uint16_t& p = buf_[y * W + x];
  if (a >= .99f) { p = sw(pack(c)); return; }
  uint16_t v = sw(p);
  Rgb o = {(v >> 11) / 31.f, ((v >> 5) & 63) / 63.f, (v & 31) / 31.f};
  p = sw(pack(mix(o, c, a)));
}
void Canvas::span(int y, float x0, float x1, Rgb c) {
  if (y < 0 || y >= H || x1 <= x0) return;
  int a = lo(ceilf(x0)), b = x1 > W ? W : int(floorf(x1));
  const uint16_t v = sw(pack(c));
  for (int x = a; x < b; x++) buf_[y * W + x] = v;
  if (a > 0 && a <= W) blend(a - 1, y, c, a - x0);
  if (b >= 0 && b < W) blend(b, y, c, x1 - b);
}
void Canvas::ellipse(float cx, float cy, float rx, float ry, Rgb c, float al) {
  if (rx < .5f || ry < .5f) return;
  const float m = rx < ry ? rx : ry, in = 1 - .5f / m, out = 1 + .5f / m;
  const uint16_t v = sw(pack(c));
  for (int y = lo(cy - ry - 1); y <= hi(cy + ry + 1, H); y++) {
    float dy = (y - cy) / ry, d2 = dy * dy;
    if (d2 >= out * out) continue;
    float wo = rx * sqrtf(out * out - d2), wi = d2 < in * in ? rx * sqrtf(in * in - d2) : -1;
    for (int x = lo(cx - wo); x <= hi(cx + wo, W); x++) {
      float ax = fabsf(x - cx);
      if (ax <= wi) { if (al >= .99f) buf_[y * W + x] = v; else blend(x, y, c, al); continue; }
      float dx = ax / rx;
      blend(x, y, c, al * clampf((1 - sqrtf(dx * dx + d2)) * m + .5f, 0, 1));
    }
  }
}
void Canvas::line(float x0, float y0, float x1, float y1, float w, Rgb c) {
  float r = w / 2, dx = x1 - x0, dy = y1 - y0, l2 = dx * dx + dy * dy;
  for (int y = lo(fminf(y0, y1) - r - 1); y <= hi(fmaxf(y0, y1) + r + 1, H); y++)
    for (int x = lo(fminf(x0, x1) - r - 1); x <= hi(fmaxf(x0, x1) + r + 1, W); x++) {
      float t = l2 > 0 ? clampf(((x - x0) * dx + (y - y0) * dy) / l2, 0, 1) : 0;
      blend(x, y, c, clampf(r + .5f - dist(x - x0 - t * dx, y - y0 - t * dy), 0, 1));
    }
}
void Canvas::curve(float cx, float cy, float hw, float bend, float w, Rgb c) {
  float r = w / 2, top = fminf(cy, cy + bend) - r - 1, bot = fmaxf(cy, cy + bend) + r + 1;
  for (int y = lo(top); y <= hi(bot, H); y++)
    for (int x = lo(cx - hw - r - 1); x <= hi(cx + hw + r + 1, W); x++) {
      float u = clampf((x - cx) / hw, -1, 1), d = 1e9f;
      for (int i = 0; i < 2; i++) {  // passo di Newton verso il punto piu' vicino
        float py = cy + bend * (1 - u * u), s = -2 * bend * u;
        d = fminf(d, dist(x - cx - u * hw, y - py));
        u = clampf(u + ((x - cx - u * hw) * hw + (y - py) * s) / (hw * hw + s * s), -1, 1);
      }
      d = fminf(d, dist(x - cx - u * hw, y - cy - bend * (1 - u * u)));
      blend(x, y, c, clampf(r + .5f - d, 0, 1));
    }
}
void Canvas::star(float cx, float cy, float r, float rot, Rgb c) {
  const float k = 6.2831853f / 5;
  for (int y = lo(cy - r - 1); y <= hi(cy + r + 1, H); y++)
    for (int x = lo(cx - r - 1); x <= hi(cx + r + 1, W); x++) {
      float dx = x - cx, dy = y - cy, d2 = dx * dx + dy * dy;
      if (d2 > (r + 1) * (r + 1)) continue;
      if (d2 < .16f * r * r) { blend(x, y, c, 1); continue; }
      float a = atan2f(dx, -dy) - rot;
      a = fabsf(a - k * roundf(a / k));
      float q = sqrtf(d2), px = q * cosf(a), py = q * sinf(a);
      // lato dalla punta (r,0) alla rientranza a 36 gradi
      const float ix = .52f * r * .809f, iy = .52f * r * .588f, ex = ix - r, ey = iy, n = dist(ex, ey);
      blend(x, y, c, clampf(-((px - r) * -ey + py * ex) / n * -1 + .5f, 0, 1));
    }
}
