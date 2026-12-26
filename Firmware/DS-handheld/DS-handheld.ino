#include "src/core/pins.h"
#include "src/core/buttons.h"
#include "src/core/display.h"
#include "src/core/game.h"
#include "src/games/snake.h"

struct MenuEntry {
  const char* name;
  Game* game;
};

static SnakeGame snake;

static MenuEntry menu[] = {
  {"Snake", &snake},
  // {"Dino", &dino},   // add later
};
static const int MENU_COUNT = sizeof(menu) / sizeof(menu[0]);

static Game* current = nullptr;
static int selected = 0;
static bool menuDirty = true;

static void drawMenu() {
  displayClear(SCREEN_TOP);
  displayText(SCREEN_TOP, 10, 10, "DS HANDHELD");
  for (int i = 0; i < MENU_COUNT; i++) {
    displayText(SCREEN_TOP, 10, 40 + i * 16, (i == selected) ? ">" : " ");
    displayText(SCREEN_TOP, 30, 40 + i * 16, menu[i].name);
  }
  displayShow(SCREEN_TOP);
}

static void startGame(Game* g) {
  current = g;
  displayClear(SCREEN_TOP);
  displayText(SCREEN_TOP, 10, 10, "Press Y to go back");
  displayShow(SCREEN_TOP);
  current->begin();
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("DS handheld booting");
  buttonsBegin();
  displayBegin();
}

void loop() {
  buttonsUpdate();

  if (current == nullptr) {
    if (buttonPressed(BTN_UP) && selected > 0) { selected--; menuDirty = true; }
    if (buttonPressed(BTN_DOWN) && selected < MENU_COUNT - 1) { selected++; menuDirty = true; }
    if (buttonPressed(BTN_A)) { startGame(menu[selected].game); return; }
    if (menuDirty) { drawMenu(); menuDirty = false; }
  } else {
    if (buttonPressed(BTN_Y)) { current = nullptr; menuDirty = true; return; }
    current->update();
    if (current->needsRedraw()) current->draw();
  }

  delay(5);
}