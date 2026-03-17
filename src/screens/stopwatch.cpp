#include "stopwatch.h"

#include "apps.h"

void drawStopwatchBackground() {
  tft.fillScreen(APPS[3].color);
}

void drawStopwatch() {
  Serial.println("stopwatch");
}