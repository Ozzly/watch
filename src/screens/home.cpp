#include "home.h"

#include "globals.h"

#include <Arduino.h>

// Watch face constants
constexpr int watchTimePositionOffsetX = 35;
int8_t        shownH                   = -1;
int8_t        shownM                   = -1;
int8_t        shownS                   = -1;

void drawWatchBackground() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK, true);

  tft.drawCentreString(":",
                       centerX - watchTimePositionOffsetX,
                       centerY - 16, 6);
  tft.drawCentreString(":",
                       centerX + watchTimePositionOffsetX,
                       centerY - 16, 6);

  // Force time redraw
  shownH = shownM = shownS = -1;
}

void drawTimePart(int x, uint8_t value) {
  char buf[3];
  snprintf(buf, sizeof(buf), "%02u", value);
  tft.setTextColor(TFT_WHITE, TFT_BLACK, true);
  tft.drawCentreString(buf, x, centerY - 16, 6);
}

void drawWatchFace() {
  struct tm t;
  getLocalTime(&t);
  uint8_t hh = t.tm_hour;
  uint8_t mm = t.tm_min;
  uint8_t ss = t.tm_sec;

  if (hh != shownH) {
    drawTimePart(centerX - (2 * watchTimePositionOffsetX),
                 hh);
    shownH = hh;
  }
  if (mm != shownM) {
    drawTimePart(centerX, mm);
    shownM = mm;
  }
  if (ss != shownS) {
    drawTimePart(centerX + (2 * watchTimePositionOffsetX),
                 ss);
    shownS = ss;
  }
}