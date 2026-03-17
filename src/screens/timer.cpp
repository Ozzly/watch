#include "apps.h"
#include "time.h"

void drawTimerBackground() {
  tft.fillScreen(APPS[2].color);
}

void drawTimer() {
  Serial.println("timer");
}