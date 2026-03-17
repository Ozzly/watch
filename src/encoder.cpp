#include "encoder.h"

#include "globals.h"

#include <Bounce2.h>
#include <ESP32Encoder.h>
// Define pins2
constexpr int PIN_ENC_A   = 18;
constexpr int PIN_ENC_B   = 19;
constexpr int PIN_ENC_BTN = 21;

ESP32Encoder encoder;

int8_t   lastDir      = 0;
int32_t  edgeAccum    = 0;
uint32_t lastStepTime = 0;
int32_t  lastDetent   = 0;
int32_t  lastRaw      = 0;

Bounce2::Button button = Bounce2::Button();

void setupEncoder() {
  ESP32Encoder::useInternalWeakPullResistors = puType::up;
  encoder.attachHalfQuad(PIN_ENC_A, PIN_ENC_B);
  encoder.setFilter(1023);
  encoder.clearCount();
}

void setupButton() {
  button.attach(PIN_ENC_BTN, INPUT_PULLUP);
  button.interval(50);
  button.setPressedState(LOW);
}

void updateButton() {
  button.update();
}

bool buttonPressed() {
  return button.pressed();
}

int readEncoder() {
  const int LOCKOUT_MS  = 30;
  const int STEP_COUNTS = 2;

  int32_t raw   = encoder.getCount();
  int32_t delta = raw - lastRaw;
  lastRaw       = raw;

  if (delta == 0) { return 0; }

  int8_t dir = (delta > 0) ? 1 : -1;

  if (lastDir == 0) { lastDir = dir; }
  // On reversal, update
  if (dir != lastDir) {
    edgeAccum = 0;
    lastDir   = dir;
  }

  edgeAccum += delta;

  if (millis() - lastStepTime < LOCKOUT_MS) { return 0; }

  if (edgeAccum >= STEP_COUNTS) {
    edgeAccum    = 0;
    lastDir      = 1;
    lastStepTime = millis();
    return 1;
  } else if (edgeAccum <= -STEP_COUNTS) {
    edgeAccum    = 0;
    lastDir      = -1;
    lastStepTime = millis();
    return -1;
  }

  return 0;
}