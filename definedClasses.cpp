#include <Arduino.h>
#include "definedClasses.h"

  Button::Button(uint8_t buttonPin) {
      pin = buttonPin;
      pinMode(pin, INPUT_PULLUP);

      lastState = HIGH;
      currentState = HIGH;
      stableState = HIGH;

      lastChangeMillis = 0;
      currentScanMillis = 0;
      debounceTimeMilSec = 50;
  }

  bool Button::scanButton() {
    bool retVal = false;
      currentScanMillis = millis();
      currentState = digitalRead(pin);

      if (currentState != lastState) {
          lastChangeMillis = currentScanMillis;
          lastState = currentState;
      }
      if ((currentScanMillis - lastChangeMillis) >= debounceTimeMilSec) {
          if (stableState != currentState) {
              stableState = currentState;

              if (stableState == LOW) {
                retVal = true;
              }
          }
      }
      return retVal;
  }