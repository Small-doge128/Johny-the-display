#pragma once
#include <Arduino.h>

// buttons
#define PIN_BTN_UP    1
#define PIN_BTN_DOWN  7
#define PIN_BTN_LEFT  6
#define PIN_BTN_RIGHT 9
#define PIN_BTN_A     3
#define PIN_BTN_B     2
#define PIN_BTN_X     4
#define PIN_BTN_Y     5

// display (shared RES, D/C, SDI and SCK pins)
#define PIN_EPD_SCK     15
#define PIN_EPD_SDI     23
#define PIN_EPD_DC      20
#define PIN_EPD_RES     21
#define PIN_EPD_CS_1    18
#define PIN_EPD_CS_2    19
#define PIN_EPD_BUSY_1  14
#define PIN_EPD_BUSY_2  22