#pragma once
#include <Arduino.h>
#include "../core/game.h"
#include "../core/buttons.h"
#include "../core/display.h"

class SnakeGame : public Game {
  static const int W = 19;
  static const int H = 17;
  static const int CELL = 8;
  static const int MAX_LEN = W * H;
  static const uint32_t TICK_MS = 400;  // E-ink friendly tick rate

  int8_t sx[MAX_LEN];
  int8_t sy[MAX_LEN];
  int len = 3;
  int8_t dx = 1;
  int8_t dy = 0;
  int8_t queuedDx = 1;
  int8_t queuedDy = 0;
  bool hasQueuedDir = false;

  int fx = 0;
  int fy = 0;
  int score = 0;
  uint32_t lastTick = 0;
  bool dead = false;
  bool won = false;
  bool dirty = true;

  bool isOccupied(int x, int y, int checkLen) const {
    for (int i = 0; i < checkLen; i++) {
      if (sx[i] == x && sy[i] == y) return true;
    }
    return false;
  }

  void placeFood() {
    int freeCells = MAX_LEN - len;
    if (freeCells <= 0) {
      won = true;
      return;
    }

    int target = random(freeCells);
    int seen = 0;
    for (int y = 0; y < H; y++) {
      for (int x = 0; x < W; x++) {
        if (!isOccupied(x, y, len)) {
          if (seen == target) {
            fx = x;
            fy = y;
            return;
          }
          seen++;
        }
      }
    }
  }

  void queueDirection(int8_t ndx, int8_t ndy) {
    // Compare with the direction the snake is really moving, not the queued one,
    // so two quick presses can't add up to a 180-degree turn
    if (ndx == -dx && ndy == -dy) return;

    queuedDx = ndx;
    queuedDy = ndy;
    hasQueuedDir = true;
  }

public:
  void begin() override {
    len = 3;
    dx = 1;
    dy = 0;
    queuedDx = 1;
    queuedDy = 0;
    hasQueuedDir = false;
    score = 0;
    dead = false;
    won = false;
    dirty = true;
    lastTick = millis();

    for (int i = 0; i < len; i++) {
      sx[i] = 9 - i;
      sy[i] = 8;
    }
    placeFood();
  }

  void update() override {
    if (dead || won) {
      if (buttonPressed(BTN_A)) {
        begin();
      }
      return;
    }

    if (buttonPressed(BTN_UP))    queueDirection(0, -1);
    if (buttonPressed(BTN_DOWN))  queueDirection(0, 1);
    if (buttonPressed(BTN_LEFT))  queueDirection(-1, 0);
    if (buttonPressed(BTN_RIGHT)) queueDirection(1, 0);

    uint32_t now = millis();
    if (now - lastTick < TICK_MS) return;
    lastTick = now;

    if (hasQueuedDir) {
      dx = queuedDx;
      dy = queuedDy;
      hasQueuedDir = false;
    }

    int nx = sx[0] + dx;
    int ny = sy[0] + dy;

    if (nx < 0 || nx >= W || ny < 0 || ny >= H) {
      dead = true;
      dirty = true;
      return;
    }

    bool willEat = (nx == fx && ny == fy);
    // Moving into the current tail tip is safe if we aren't growing this tick
    int bodyCheckLen = willEat ? len : (len - 1);
    if (isOccupied(nx, ny, bodyCheckLen)) {
      dead = true;
      dirty = true;
      return;
    }

    int nextLen = (willEat && len < MAX_LEN) ? (len + 1) : len;
    for (int i = nextLen - 1; i > 0; i--) {
      sx[i] = sx[i - 1];
      sy[i] = sy[i - 1];
    }
    sx[0] = nx;
    sy[0] = ny;
    len = nextLen;

    if (willEat) {
      score++;
      if (len >= MAX_LEN) {
        won = true;
      } else {
        placeFood();
      }
    }

    dirty = true;
  }

  bool needsRedraw() override { return dirty; }

  void draw() override {
    displayClear(SCREEN_BOTTOM);

    for (int i = 0; i < len; i++) {
      displayRect(SCREEN_BOTTOM, sx[i] * CELL, sy[i] * CELL, CELL, CELL, true);
    }

    if (!won) {
      displayRect(SCREEN_BOTTOM, fx * CELL, fy * CELL, CELL, CELL, false);
    }

    // Bottom wall (the other walls are the screen edges)
    displayRect(SCREEN_BOTTOM, 0, H * CELL, W * CELL, 1, true);

    char buf[32];
    snprintf(buf, sizeof(buf), "Score: %d", score);
    displayText(SCREEN_BOTTOM, 4, H * CELL + 4, buf);

    if (dead) {
      displayText(SCREEN_BOTTOM, 12, 50, "GAME OVER - A retry");
    } else if (won) {
      displayText(SCREEN_BOTTOM, 12, 50, "YOU WIN - A retry");
    }

    displayShow(SCREEN_BOTTOM);
    dirty = false;
  }
};