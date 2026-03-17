#include "wifi_time.h"

#include "globals.h"

#include <WiFi.h>

void wifiBegin(const char *ssid, const char *password) {
  WiFi.begin(ssid, password);
  configTime(0, 0, "pool.ntp.org");
}

void drawSyncScreen() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK, true);
  tft.drawCentreString("Syncing time...", centerX,
                       centerY - 16, 4);
}

void updateSyncing() {
  if (WiFi.status() != WL_CONNECTED) { return; }

  struct tm t;
  if (!getLocalTime(&t) || t.tm_year <= 100) { return; }

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  timeSynced = true;
  uiScreen   = UiScreens::HomeFace;
  uiDirty    = true;
}