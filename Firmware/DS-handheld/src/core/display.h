#pragma once 
#include <Arduino.h>

enum Screen { SCREEN_TOP, SCREEN_BOTTOM};

void displayBegin();
void displayClear(Screen s);
void displayText(Screen s, int x, int y, const char* text);
void displayRect(Screen s,int x, int y, int w, int h, bool fill);
void displayShow(Screen s);