#pragma once
#include "canvas.h"
#include "mood.h"
struct FaceInput {
  Mood mood = Mood::Calm;
  int level = 0, eggTaps = 0;
  uint32_t ms = 0;
  float beatPhase = 0;  // 0-2, due battiti
  bool touching = false;
  float lookX = 0, lookY = 0;  // -1..1, usati quando touching
};
class Face {
public:
  void draw(Canvas& c, const FaceInput& in);
private:
  struct Pose { float open, size, happy, smile, mouth, mouthW, blush, lookX, lookY; };
  static Pose target(const FaceInput& in);
  void egg(Canvas& c, const FaceInput& in);
  Pose p_ = {1, 1, 0, .5f, 0, 1, 0, 0, 0};
  uint32_t last_ = 0, blinkAt_ = 2000, glanceAt_ = 0, wobbleAt_ = 0, seed_ = 12345;
  float gx_ = 0, gy_ = 0;
  int taps_ = 0;
  bool init_ = false;
  uint32_t rnd(uint32_t n) { seed_ = seed_ * 1103515245u + 12345u; return (seed_ >> 16) % n; }
};
