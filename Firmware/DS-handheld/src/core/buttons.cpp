#include "buttons.h"
#include "pins.h"

static const uint8_t pins[BTN_COUNT] = {
    PIN_BTN_UP, PIN_BTN_DOWN, PIN_BTN_LEFT, PIN_BTN_RIGHT,
    PIN_BTN_A, PIN_BTN_B, PIN_BTN_X, PIN_BTN_Y
};

static bool stateNow[BTN_COUNT];
static bool lastRaw[BTN_COUNT];
static bool latched[BTN_COUNT];  // presses seen since the last buttonsUpdate()
static bool pressed[BTN_COUNT];  // presses handed to the current loop
static uint32_t lastChange[BTN_COUNT];

void buttonsBegin() {
    for (int i = 0; i < BTN_COUNT; i++) {
        pinMode(pins[i], INPUT_PULLUP);
        stateNow[i] = lastRaw[i] = latched[i] = pressed[i] = false;
        lastChange[i] = 0;
    }
}

void buttonsPoll() {
    uint32_t now = millis();
    for (int i = 0; i < BTN_COUNT; i++) {
        bool raw = digitalRead(pins[i]) == LOW;
        if (raw != lastRaw[i]) { lastRaw[i] = raw; lastChange[i] = now; }
        if (now - lastChange[i] > 20 && raw != stateNow[i]) {
            stateNow[i] = raw;
            if (raw) latched[i] = true;  // remember it until the game reads it
        }
    }
}

void buttonsUpdate() {
    buttonsPoll();
    for (int i = 0; i < BTN_COUNT; i++) {
        pressed[i] = latched[i];
        latched[i] = false;
    }
}

bool buttonDown(Button b) { return stateNow[b]; }
bool buttonPressed(Button b) { return pressed[b]; }
