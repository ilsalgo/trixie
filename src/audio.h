#pragma once
#include <stdint.h>
#include "mood.h"
bool audioBegin();  // false se il codec non risponde
int micLevel();     // 0-100: nessun campione lascia audio.cpp
bool musicPlaying();
uint32_t musicBeatMs();
float musicPhase();
float musicScore();
void tone(int hz0, int hz1, int ms, float vol = 1, float tremHz = 0);  // non bloccante
void playMood(Mood m);
void audioMute(bool m);
bool isPlaying();
