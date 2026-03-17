#include "apps.h"

const App APPS[] = {
  {     "Home",  UiScreens::HomeFace,  TFT_YELLOW},
  { "Pomodoro",  UiScreens::Pomodoro,     TFT_RED},
  {    "Timer",     UiScreens::Timer,   TFT_GREEN},
  {"Stopwatch", UiScreens::Stopwatch,    TFT_BLUE},
  { "Settings",  UiScreens::Settings, TFT_MAGENTA},
};
const size_t APP_COUNT = sizeof(APPS) / sizeof(APPS[0]);