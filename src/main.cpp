#include "encoder.h"
#include "globals.h"
#include "screens/home.h"
#include "secrets.h"
#include "ui.h"
#include "wifi_time.h"

#include <Arduino.h>
#include <TFT_eSPI.h>

bool timeSynced = false;

TFT_eSPI tft = TFT_eSPI();

UiScreens uiScreen          = UiScreens::Syncing;
bool      uiDirty           = true;
uint32_t  lastDisplayTickMs = 0;

//
//
//

void setup() {
  Serial.begin(115200);

  // Screen setup
  tft.begin();
  tft.setRotation(2);
  drawWatchBackground();

  // Encoder spin setup
  setupEncoder();
  setupButton();

  wifiBegin(SECRET_WIFI_SSID, SECRET_WIFI_PASS);

  uiScreen = UiScreens::Syncing;
  uiDirty  = true;
}

void loop() {
  // Button logic
  updateButton();
  if (buttonPressed()) { onButtonPress(); }

  int8_t step = readEncoder();
  if (step != 0) { onEncoderStep(step > 0 ? 1 : -1); }

  // Refresh clock once a second
  if (millis() - lastDisplayTickMs >= 1000) {
    lastDisplayTickMs = millis();
    uiDirty           = true;
  }

  if (uiDirty) { renderUi(); }
}
