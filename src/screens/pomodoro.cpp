#include "pomodoro.h"

#include "apps.h"

void drawPomodoroBackground() {
  tft.fillScreen(APPS[1].color);
}

void drawPomodoro() {
  Serial.println("pomodoro");
}