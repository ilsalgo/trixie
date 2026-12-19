#include "board.h"
#include <Arduino.h>
#include <Wire.h>
#include <driver/rtc_io.h>
#include <esp_sleep.h>
#include "pins.h"
Display lcd;
uint16_t frame[240 * 240];
static LGFX_Sprite text(&lcd);

Display::Display() {
  auto b = bus_.config();
  b.spi_host = SPI2_HOST; b.spi_mode = 0; b.freq_write = 40000000; b.spi_3wire = true; b.use_lock = true;
  b.dma_channel = SPI_DMA_CH_AUTO; b.pin_sclk = TFT_SCLK; b.pin_mosi = TFT_MOSI; b.pin_miso = -1; b.pin_dc = TFT_DC;
  bus_.config(b); panel_.setBus(&bus_);
  auto p = panel_.config();
  p.pin_cs = TFT_CS; p.pin_rst = TFT_RST; p.pin_busy = -1; p.panel_width = p.memory_width = 240; p.panel_height = p.memory_height = 240;
  p.readable = false; p.invert = true; p.rgb_order = false; p.bus_shared = false;
  panel_.config(p);
  auto l = light_.config();
  l.pin_bl = TFT_BL; l.invert = true; l.freq = 20000; l.pwm_channel = 7;
  light_.config(l); panel_.setLight(&light_);
  setPanel(&panel_);
}
static bool tpWrite(uint8_t reg, uint8_t v) { Wire1.beginTransmission(0x15); Wire1.write(reg); Wire1.write(v); return Wire1.endTransmission() == 0; }
bool boardBegin() {
  rtc_gpio_hold_dis((gpio_num_t)PIN_POWER);  // il firmware originale puo' averlo bloccato
  rtc_gpio_deinit((gpio_num_t)PIN_POWER);
  pinMode(PIN_POWER, OUTPUT); digitalWrite(PIN_POWER, HIGH);
  pinMode(PIN_BOOT, INPUT_PULLUP); pinMode(TP_INT, INPUT_PULLUP); pinMode(PIN_CHARGING, INPUT_PULLUP);
  rtc_gpio_deinit((gpio_num_t)PIN_BOOT);
  delay(50);
  lcd.init(); lcd.setBrightness(0); lcd.fillScreen(0);
  text.setColorDepth(16); text.setBuffer(frame, 240, 240, 16);
  pinMode(TP_RST, OUTPUT); digitalWrite(TP_RST, LOW); delay(10); digitalWrite(TP_RST, HIGH); delay(60);
  Wire1.begin(TP_SDA, TP_SCL, 400000); Wire1.setTimeOut(10);
  bool ok = false;
  for (int i = 0; i < 5 && !ok; i++) { ok = tpWrite(0xFE, 1); if (!ok) delay(20); }  // niente sospensione automatica
  return ok;
}
bool touchRead(int& x, int& y) {
  Wire1.beginTransmission(0x15); Wire1.write(0x02);
  if (Wire1.endTransmission() != 0 || Wire1.requestFrom(0x15, 5) != 5) return false;
  uint8_t d[5]; for (auto& v : d) v = Wire1.read();
  if ((d[0] & 15) == 0 || (d[0] & 15) > 2) return false;
  x = ((d[1] & 15) << 8) | d[2]; y = ((d[3] & 15) << 8) | d[4];
  return x < 240 && y < 240;
}
bool buttonDown() { return digitalRead(PIN_BOOT) == LOW; }
int batteryMv() { return analogReadMilliVolts(PIN_BATTERY) * 2; }  // partitore 1:2 presunto
// A carica finita il segnale potrebbe spegnersi: una tensione da batteria piena conta come cavo collegato.
bool pluggedIn() { return digitalRead(PIN_CHARGING) == HIGH || batteryMv() > 4150; }
void powerOff() {
  while (buttonDown()) delay(10);
  lcd.setBrightness(0); lcd.sleep();
  digitalWrite(PIN_PA, LOW);
  const gpio_num_t pw = (gpio_num_t)PIN_POWER, bt = (gpio_num_t)PIN_BOOT;
  rtc_gpio_init(pw); rtc_gpio_set_direction(pw, RTC_GPIO_MODE_OUTPUT_ONLY); rtc_gpio_set_level(pw, 0); rtc_gpio_hold_en(pw);
  esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);  // tiene il pull-up del tasto
  rtc_gpio_pullup_en(bt); rtc_gpio_pulldown_dis(bt);
  esp_sleep_enable_ext0_wakeup(bt, 0);
  esp_deep_sleep_start();
}
void framePush() { lcd.pushImage(0, 0, 240, 240, (const lgfx::swap565_t*)frame); }
void frameText(const char* s, int y, uint16_t color) {
  text.setFont(&fonts::FreeSansBold12pt7b);
  if (text.textWidth(s) > 165) text.setFont(&fonts::FreeSansBold9pt7b);
  text.setTextColor(color); text.setTextDatum(lgfx::middle_center); text.drawString(s, 120, y);
}
static QueueHandle_t touches;
static void touchTask(void*) {
  for (;;) {
    int x = 0, y = 0;
    Touch t{millis(), touchRead(x, y), 0, 0};
    t.x = x; t.y = y;
    xQueueSend(touches, &t, 0);
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
void touchStart() { touches = xQueueCreate(64, sizeof(Touch)); xTaskCreatePinnedToCore(touchTask, "touch", 4096, nullptr, 5, nullptr, 0); }
bool touchNext(Touch& t) { return xQueueReceive(touches, &t, 0) == pdTRUE; }
