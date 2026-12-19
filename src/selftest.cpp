// Prova hardware: colori, touch, tasto, microfono, altoparlante, batteria.
#include <Arduino.h>
#include "audio.h"
#include "board.h"
static bool tp, au;
void setup() {
  Serial.begin(115200); Serial.setTxTimeoutMs(0);
  tp = boardBegin(); au = audioBegin(); lcd.setBrightness(160);
  if (au) { tone(800, 800, 120); tone(1200, 1200, 120); }
}
void loop() {
  static LGFX_Sprite s(&lcd); static bool init = false, was = false; static int lx = 120, ly = 120; static uint32_t log = 0;
  if (!init) { s.setColorDepth(16); s.setBuffer(frame, 240, 240, 16); init = true; }
  int x, y; bool t = touchRead(x, y);
  if (t) { lx = x; ly = y; if (!was && au) tone(1000, 1400, 120); }
  was = t;
  s.fillScreen(TFT_BLACK);
  s.fillRect(60, 28, 40, 26, TFT_RED); s.fillRect(100, 28, 40, 26, TFT_GREEN); s.fillRect(140, 28, 40, 26, TFT_BLUE);
  s.setFont(&fonts::FreeSans9pt7b); s.setTextColor(TFT_WHITE); s.setTextDatum(lgfx::middle_center);
  s.drawString("ROSSO VERDE BLU", 120, 66);
  s.setTextColor(tp ? TFT_GREEN : TFT_RED); s.drawString(tp ? "Touch OK" : "Touch NON trovato", 120, 92);
  s.setTextColor(au ? TFT_GREEN : TFT_RED); s.drawString(au ? "Audio OK" : "Audio NON trovato", 120, 114);
  s.setTextColor(TFT_WHITE); s.drawString(buttonDown() ? "Tasto: PREMUTO" : "Tasto: -", 120, 136);
  char b[64]; snprintf(b, sizeof b, "%d mV  cavo: %s", batteryMv(), pluggedIn() ? "si" : "no"); s.drawString(b, 120, 158);
  s.drawRect(50, 174, 140, 14, TFT_WHITE); s.fillRect(51, 175, micLevel() * 138 / 100, 12, TFT_YELLOW);
  static float top = 0; top = max(top, musicScore()); if (buttonDown()) top = 0;  // BOOT azzera il massimo
  snprintf(b, sizeof b, "Mic %d  ritmo %.2f max %.2f", micLevel(), musicScore(), top);
  s.drawString(musicPlaying() ? "MUSICA!" : b, 120, 204);
  if (t) s.fillCircle(lx, ly, 12, TFT_MAGENTA);
  framePush();
  if (millis() - log > 1000) { log = millis(); Serial.printf("touch=%d audio=%d x=%d y=%d mic=%d musica=%d batt=%d psram=%u\n", tp, au, lx, ly, micLevel(), musicPlaying(), batteryMv(), ESP.getPsramSize()); }
}
