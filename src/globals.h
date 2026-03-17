#pragma once
#include <TFT_eSPI.h>

extern TFT_eSPI tft;
constexpr int   centerX = 120;
constexpr int   centerY = 120;

enum class UiScreens {
  Syncing,
  HomeFace,
  Pomodoro,
  Timer,
  Stopwatch,
  Settings,
  AppList
};

struct App {
    const char    *name;
    UiScreens      screen;
    const uint32_t color;
};

extern bool      timeSynced;
extern UiScreens uiScreen;
// extern UiScreens lastUiScreen;
extern bool uiDirty;
// extern uint8_t   appIndex;
// extern bool      showAppOverlay;