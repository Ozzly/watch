#include "ui.h"

#include "apps.h"
#include "globals.h"
#include "screens/home.h"
#include "screens/pomodoro.h"
#include "screens/settings.h"
#include "screens/stopwatch.h"
#include "screens/timer.h"
#include "wifi_time.h"

UiScreens lastUiScreen   = UiScreens::HomeFace;
uint8_t   appIndex       = 0;
bool      showAppOverlay = false;

void spinAppIndex(int8_t step) {
  int8_t next = appIndex + step;
  if (next < 0 || next >= APP_COUNT) { return; };
  appIndex     = (uint8_t) next;
  uiDirty      = true;
  lastUiScreen = UiScreens::AppList;
}

void onEncoderStep(int8_t step) {
  if (showAppOverlay) { spinAppIndex(step); }
}

void onButtonPress() {
  if (showAppOverlay) {
    uiScreen       = APPS[appIndex].screen;
    showAppOverlay = false;
    lastUiScreen   = UiScreens::AppList;
  } else {
    showAppOverlay = true;
  }
  uiDirty = true;
}

void drawOverlay() {
  const App &app = APPS[appIndex];

  // Selected app: prominent, at left-centre (angle PI,
  // radius 70)
  tft.fillSmoothCircle(40, 120, 25, app.color, TFT_BLACK);

  // Apps before (lower index): arc above the selected app
  for (int i = (int) appIndex - 1; i >= 0; i--) {
    int   offset = appIndex - i;
    float angle  = PI + offset * (PI / 6.0f);
    tft.fillSmoothCircle((int) (120 + 90 * cos(angle)),
                         (int) (120 + 90 * sin(angle)), 15,
                         APPS[i].color, TFT_BLACK);
  }

  // Apps after (higher index): arc below the selected app
  for (size_t i = appIndex + 1; i < APP_COUNT; i++) {
    int   offset = (int) (i - appIndex);
    float angle  = PI - offset * (PI / 6.0f);
    tft.fillSmoothCircle((int) (120 + 90 * cos(angle)),
                         (int) (120 + 90 * sin(angle)), 15,
                         APPS[i].color, TFT_BLACK);
  }
}

void renderUi() {
  bool screenChanged = uiScreen != lastUiScreen;

  // Draw correct background for new screens
  if (screenChanged) {
    switch (uiScreen) {
      case UiScreens::Syncing: drawSyncScreen(); break;
      case UiScreens::HomeFace:
        drawWatchBackground();
        break;
      case UiScreens::Pomodoro:
        drawPomodoroBackground();
        break;
      case UiScreens::Timer: drawTimerBackground(); break;
      case UiScreens::Stopwatch:
        drawStopwatchBackground();
        break;
      case UiScreens::Settings:
        drawSettingsBackground();
        break;
      default: tft.fillScreen(TFT_BROWN); break;
    }
    lastUiScreen = uiScreen;
  }

  // Draw dynamic parts of screen
  switch (uiScreen) {
    case UiScreens::Syncing : updateSyncing(); break;
    case UiScreens::HomeFace: drawWatchFace(); break;
    case UiScreens::Pomodoro: drawPomodoro(); break;
    default                 : break;
  }

  if (showAppOverlay) { drawOverlay(); }

  uiDirty = false;
}