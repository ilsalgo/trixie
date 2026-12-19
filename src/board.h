#pragma once
#include <LovyanGFX.hpp>
class Display : public lgfx::LGFX_Device {
  lgfx::Panel_GC9A01 panel_;
  lgfx::Bus_SPI bus_;
  lgfx::Light_PWM light_;
public:
  Display();
};
extern Display lcd;
extern uint16_t frame[240 * 240];
bool boardBegin();                // alimentazione, schermo, touch, tasto; false se il touch non risponde
bool touchRead(int& x, int& y);
struct Touch { uint32_t ms; bool down; int16_t x, y; };
void touchStart();           // lettura ogni 10 ms in un task: nessun tocco perso mentre si disegna
bool touchNext(Touch& t);
bool buttonDown();
int batteryMv();
bool pluggedIn();
void powerOff();  // non ritorna: si riaccende con BOOT (o col tasto di accensione)
void framePush();
void frameText(const char* s, int y, uint16_t color);
