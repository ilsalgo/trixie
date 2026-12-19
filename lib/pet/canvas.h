#pragma once
#include <stdint.h>
struct Rgb { float r, g, b; };  // 0-1
inline Rgb mix(Rgb a, Rgb b, float t) { return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t}; }
// Disegno con bordi morbidi su un buffer 240x240 RGB565 con byte scambiati (ordine del display).
class Canvas {
public:
  static const int W = 240, H = 240;
  explicit Canvas(uint16_t* buf) : buf_(buf) {}
  void fill(Rgb c);
  void ellipse(float cx, float cy, float rx, float ry, Rgb c, float alpha = 1);
  void line(float x0, float y0, float x1, float y1, float w, Rgb c);
  // Parabola: estremi a (cx-/+hw, cy), centro spostato di bend (positivo = in basso).
  void curve(float cx, float cy, float hw, float bend, float w, Rgb c);
  void star(float cx, float cy, float r, float rot, Rgb c);
  void span(int y, float x0, float x1, Rgb c);  // riga orizzontale con estremi morbidi
private:
  void blend(int x, int y, Rgb c, float a);
  uint16_t* buf_;
};
