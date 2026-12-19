#include <Arduino.h>
#include "audio.h"
#include "board.h"
#include "config.h"
#include "facedraw.h"
#include "power.h"
#include "store.h"
static Pet pet;
static GestureDetector gestures;
static Progress prog;
static PlayCounter plays;
static Canvas canvas(frame);
static Face face;
static PowerPolicy power;
static char msg[48];
static bool introduce;
static uint32_t msgAt, msgFor, savedAt, pressAt;
static bool dirty, pressed = true, muteDone = true, resetDone = true;  // il tocco che lo accende non conta

static void say(const char* s, uint32_t ms) { strlcpy(msg, s, sizeof msg); msgAt = millis(); msgFor = ms; }
static void save() { saveProgress(prog); savedAt = millis(); dirty = false; }

void setup() {
  Serial.begin(115200); Serial.setTxTimeoutMs(0);
  bool tp = boardBegin(), au = audioBegin();
  Serial.printf("touch=%d audio=%d\n", tp, au);
  prog = loadProgress();
  audioMute(prog.muted);
  pet.begin(millis(), prog.hatched);
  touchStart();
}
static void button(uint32_t ms) {
  bool d = buttonDown();
  if (d && !pressed) { pressAt = ms; muteDone = resetDone = false; }
  pressed = d;
  if (!d) return;
  if (!muteDone && ms - pressAt >= 1000) {
    muteDone = true; prog.muted = !prog.muted; audioMute(prog.muted); save();
    say(prog.muted ? "Silenzioso" : "Suoni attivi", 1200);
  }
  if (!resetDone && ms - pressAt >= 10000) {  // torna uovo, pronto da regalare
    resetDone = true; prog = Progress(); audioMute(false); save(); pet.begin(ms, false); msgFor = 0;
  }
}
static void step(const Touch& t) {
  const uint32_t ms = t.ms;
  Inputs in{ms, gestures.update(ms, t.down, t.x, t.y), t.down, micLevel(), isPlaying(), musicPlaying()};
  const Mood before = pet.mood();
  const int taps = pet.eggTaps(), level = levelFor(prog.points);
  const Mood now = pet.update(in);
  if (now == Mood::Egg) { if (pet.eggTaps() != taps) playMood(Mood::Egg); }
  else if (before == Mood::Egg) {
    prog.hatched = true; save(); playMood(Mood::Happy);
    introduce = PET_OWNER_NAME[0];
    say(introduce ? "Ciao " PET_OWNER_NAME "!" : "Ciao, sono " PET_NAME "!", introduce ? 3000 : 6000);
  } else if (now != before && !(before == Mood::Sleep && now == Mood::Curious)) playMood(now);  // di notte resta zitto
  else if (in.gesture == Gesture::Stroke) playMood(Mood::Purr);
  if (now != Mood::Egg && in.gesture != Gesture::None && plays.addPlay(prog, ms)) {
    dirty = true;
    if (levelFor(prog.points) != level) { save(); playMood(Mood::Happy); say("Che bello!", 2500); }
  }
}
void loop() {
  const uint32_t ms = millis();
  button(ms);
  static Touch last{};
  for (Touch t; touchNext(t);) { step(t); last = t; }
  const Mood now = pet.mood();
  if (introduce && ms - msgAt >= msgFor) { introduce = false; say("Sono " PET_NAME "!", 4000); }
  if (dirty && ms - savedAt >= 60000) save();

  static uint32_t plugAt = 0; static bool plug = true;
  if (ms - plugAt >= 1000) { plugAt = ms; plug = pluggedIn(); }
  if (power.shouldOff(ms, now, last.down || pressed, plug)) { if (dirty) save(); powerOff(); }

  FaceInput f;
  f.mood = now; f.level = levelFor(prog.points); f.eggTaps = pet.eggTaps(); f.ms = ms;
  f.beatPhase = musicPhase();
  f.touching = last.down; f.lookX = (last.x - 120) / 120.f; f.lookY = (last.y - 120) / 120.f;
  face.draw(canvas, f);
  if (msgFor && ms - msgAt < msgFor) frameText(msg, 206, now == Mood::Egg ? TFT_WHITE : 0x2126);
  framePush();

  static float light = 0;
  light += ((now == Mood::Sleep ? 25 : 200) - light) * .08f;
  lcd.setBrightness(uint8_t(light));

  static uint32_t frames = 0, logAt = 0; frames++;
  if (ms - logAt >= 5000) { Serial.printf("fps=%.1f umore=%d mic=%d musica=%d battito=%u ritmo=%.2f punti=%u batt=%d cavo=%d heap=%u\n", frames * 1000.f / (ms - logAt), int(now), micLevel(), musicPlaying(), musicBeatMs(), musicScore(), prog.points, batteryMv(), plug, ESP.getFreeHeap()); frames = 0; logAt = ms; }
  uint32_t spent = millis() - ms; if (spent < 30) delay(30 - spent); else delay(1);
}
