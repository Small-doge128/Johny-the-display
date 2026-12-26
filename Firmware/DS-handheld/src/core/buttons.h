#pragma once
#include <Arduino.h>

enum Button {BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_A, BTN_B, BTN_X, BTN_Y, BTN_COUNT};

void buttonsBegin();
void buttonsUpdate();   // call once at the start of each loop
void buttonsPoll();     // reads the pins; also called while a screen refreshes
bool buttonDown(Button b);
bool buttonPressed(Button b);
