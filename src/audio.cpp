#include "audio.h"
#include <Arduino.h>
#include <Wire.h>
#include <driver/i2s.h>
#include "music.h"
#include "pins.h"
static const int kRate = 16000, kBlock = 320;  // 20 ms
static const float kMaxAmp = 0.6f;
struct Note { float f0, f1, vol, trem; int n; };
static QueueHandle_t notes;
static volatile int level_ = 0;
static volatile bool playing_ = false, music_ = false, muted_ = false, busy_ = false;
static volatile uint32_t beatMs_ = 500;
static volatile float phase_ = 0, score_ = 0;

static bool wr(uint8_t r, uint8_t v) { Wire.beginTransmission(0x18); Wire.write(r); Wire.write(v); return Wire.endTransmission() == 0; }
static bool codecBegin() {
  // ES8311 slave, I2S 16 bit, MCLK 4.096 MHz = 256 x 16 kHz (sequenza dal driver esp-bsp)
  if (!wr(0x00, 0x1F)) return false;
  delay(20);
  static const uint8_t seq[][2] = {{0x00, 0x00}, {0x00, 0x80}, {0x01, 0x3F}, {0x02, 0x00}, {0x03, 0x10}, {0x04, 0x10}, {0x05, 0x00},
    {0x06, 0x03}, {0x07, 0x00}, {0x08, 0xFF}, {0x09, 0x0C}, {0x0A, 0x0C}, {0x0D, 0x01}, {0x0E, 0x02}, {0x12, 0x00}, {0x13, 0x10},
    {0x1C, 0x6A}, {0x37, 0x08}, {0x14, 0x1A}, {0x16, 0x04}, {0x17, 0xC8}, {0x31, 0x00}, {0x32, 0xB0}};
  bool ok = true;
  for (auto& s : seq) ok &= wr(s[0], s[1]);
  return ok;
}
static void task(void*) {
  static int16_t in[kBlock * 2], out[kBlock * 2];
  static MusicDetector music;
  Note cur{}; int pos = 0, quiet = 1000; float ph = 0, tph = 0; uint32_t t = 0, selfUntil = 0; bool pa = false;
  for (;;) {
    size_t n = 0;
    i2s_read(I2S_NUM_0, in, sizeof in, &n, portMAX_DELAY);
    t += 20;
    float best = 0;
    for (int ch = 0; ch < 2; ch++) {  // canale piu' forte, senza componente continua
      float m = 0, e = 0;
      for (int i = 0; i < kBlock; i++) m += in[i * 2 + ch];
      m /= kBlock;
      for (int i = 0; i < kBlock; i++) { float d = in[i * 2 + ch] - m; e += d * d; }
      best = max(best, e / kBlock);
    }
    int lv = (10 * log10f(best / 1.07e9f + 1e-9f) + 70) * 100 / 70;
    level_ = constrain(lv, 0, 100);
    for (int i = 0; i < kBlock; i++) {
      if (pos >= cur.n) { pos = 0; cur.n = 0; if (xQueueReceive(notes, &cur, 0) != pdTRUE) cur.n = 0; }
      float v = 0;
      if (cur.n) {
        float u = float(pos) / cur.n, f = cur.f0 + (cur.f1 - cur.f0) * u;
        ph += f / kRate; ph -= floorf(ph); tph += cur.trem / kRate; tph -= floorf(tph);
        float env = min(1.f, min(pos, cur.n - pos) / 160.f);
        float tr = cur.trem > 0 ? .55f + .45f * sinf(tph * TWO_PI) : 1;
        v = (sinf(ph * TWO_PI) + .25f * sinf(ph * 2 * TWO_PI)) / 1.25f * env * tr * cur.vol * kMaxAmp;
        pos++;
      }
      if (muted_) v = 0;
      out[i * 2] = out[i * 2 + 1] = v * 32767;
    }
    busy_ = cur.n > 0;
    const bool sounding = cur.n > 0 && !muted_;
    if (sounding) { quiet = 0; selfUntil = t + 200; } else if (quiet < 1000) quiet++;
    bool want = quiet < 25;  // amplificatore spento nel silenzio: niente fruscio
    if (want != pa) { pa = want; digitalWrite(PIN_PA, pa); selfUntil = t + 300; }  // anche lo scatto dell'amplificatore e' "suo"
    playing_ = sounding || t < selfUntil;
    music.update(t, level_, t < selfUntil);
    music_ = music.playing(); beatMs_ = music.beatMs(); phase_ = music.phase(); score_ = music.score();
    i2s_write(I2S_NUM_0, out, sizeof out, &n, portMAX_DELAY);
  }
}
bool audioBegin() {
  pinMode(PIN_PA, OUTPUT); digitalWrite(PIN_PA, LOW);
  notes = xQueueCreate(24, sizeof(Note));
  i2s_config_t c = {};
  c.mode = i2s_mode_t(I2S_MODE_MASTER | I2S_MODE_TX | I2S_MODE_RX);
  c.sample_rate = kRate; c.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT; c.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
  c.communication_format = I2S_COMM_FORMAT_STAND_I2S; c.dma_buf_count = 4; c.dma_buf_len = kBlock;
  c.tx_desc_auto_clear = true; c.mclk_multiple = I2S_MCLK_MULTIPLE_256;
  if (i2s_driver_install(I2S_NUM_0, &c, 0, nullptr) != ESP_OK) return false;
  i2s_pin_config_t p = {}; p.mck_io_num = I2S_MCLK; p.bck_io_num = I2S_BCLK; p.ws_io_num = I2S_WS; p.data_out_num = I2S_DOUT; p.data_in_num = I2S_DIN;
  if (i2s_set_pin(I2S_NUM_0, &p) != ESP_OK) return false;
  Wire.begin(CODEC_SDA, CODEC_SCL, 100000);
  if (!codecBegin()) return false;
  return xTaskCreatePinnedToCore(task, "audio", 8192, nullptr, 10, nullptr, 0) == pdPASS;
}
int micLevel() { return level_; }
bool musicPlaying() { return music_; }
uint32_t musicBeatMs() { return beatMs_; }
float musicPhase() { return phase_; }
float musicScore() { return score_; }
bool isPlaying() { return playing_ || (!muted_ && notes && uxQueueMessagesWaiting(notes)); }
void audioMute(bool m) { muted_ = m; if (m && notes) xQueueReset(notes); }
void tone(int a, int b, int ms, float vol, float trem) {
  if (muted_ || !notes) return;
  Note n{float(a), float(b), vol, trem, ms * kRate / 1000};
  xQueueSend(notes, &n, 0);
}
static bool purring() { return busy_ || uxQueueMessagesWaiting(notes); }
void playMood(Mood m) {
  if (muted_ || !notes) return;
  if (m != Mood::Purr) xQueueReset(notes);
  switch (m) {
    case Mood::Happy: tone(700, 1000, 110, .8f); tone(0, 0, 30, 0); tone(1000, 1500, 160, .8f); break;
    case Mood::Purr: if (!purring()) tone(230, 210, 900, .9f, 22); break;
    case Mood::Giggle: for (int i = 0; i < 5; i++) { tone(1300 - i * 60, 1000 - i * 60, 70, .7f); tone(0, 0, 45, 0); } break;
    case Mood::Startled: tone(600, 1900, 130, .7f); break;
    case Mood::Curious: tone(800, 760, 120, .5f); tone(760, 1150, 180, .5f); break;
    case Mood::Dance: tone(900, 900, 80, .6f); tone(1200, 1200, 80, .6f); tone(1500, 1500, 120, .6f); break;
    case Mood::Yawn: tone(520, 780, 500, .3f); tone(780, 300, 900, .3f); break;
    case Mood::Egg: tone(1800, 900, 35, .6f); break;  // crepa nel guscio
    default: break;
  }
}
