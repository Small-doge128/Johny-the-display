#include <GxEPD2_BW.h>
#include <SPI.h>
#include "pins.h"
#include "display.h"
#include "buttons.h"

// Full-height buffers, so clear -> draw -> show covers the whole screen
GxEPD2_BW<GxEPD2_426_GDEQ0426T82, GxEPD2_426_GDEQ0426T82::HEIGHT>
  bigDisp(GxEPD2_426_GDEQ0426T82(PIN_EPD_CS_1, PIN_EPD_DC, PIN_EPD_RES, PIN_EPD_BUSY_1));

GxEPD2_BW<GxEPD2_154_T8, GxEPD2_154_T8::HEIGHT>
  smallDisp(GxEPD2_154_T8(PIN_EPD_CS_2, PIN_EPD_DC, PIN_EPD_RES, PIN_EPD_BUSY_2));

static Adafruit_GFX& gfx(Screen s) {
  if (s == SCREEN_TOP) return bigDisp;
  return smallDisp;
}

// The library calls this over and over while a panel is refreshing
static void pollWhileBusy(const void*) {
  buttonsPoll();
  delay(1);
}

void displayBegin() {
  SPI.begin(PIN_EPD_SCK, -1, PIN_EPD_SDI, -1);
  bigDisp.epd2.selectSPI(SPI, SPISettings(4000000, MSBFIRST, SPI_MODE0));
  smallDisp.epd2.selectSPI(SPI, SPISettings(4000000, MSBFIRST, SPI_MODE0));
  bigDisp.init(115200, true, 2, false);
  smallDisp.init(115200, true, 2, false);
  bigDisp.epd2.setBusyCallback(pollWhileBusy);
  smallDisp.epd2.setBusyCallback(pollWhileBusy);
  bigDisp.setRotation(0);
  smallDisp.setRotation(0);
  displayClear(SCREEN_TOP);
  displayClear(SCREEN_BOTTOM);
}

void displayClear(Screen s) {
  gfx(s).fillScreen(GxEPD_WHITE);
}

void displayText(Screen s, int x, int y, const char* text) {
  Adafruit_GFX& d = gfx(s);
  d.setTextColor(GxEPD_BLACK);  // the library default is white
  d.setTextSize(s == SCREEN_TOP ? 2 : 1);
  d.setCursor(x, y);
  d.print(text);
}

void displayRect(Screen s, int x, int y, int w, int h, bool fill) {
  if (fill) gfx(s).fillRect(x, y, w, h, GxEPD_BLACK);
  else gfx(s).drawRect(x, y, w, h, GxEPD_BLACK);
}

void displayShow(Screen s) {
  // true = fast partial refresh (the library forces a full one the first time)
  if (s == SCREEN_TOP) bigDisp.display(true);
  else smallDisp.display(true);
}
