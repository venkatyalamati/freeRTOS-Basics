#include <Arduino.h>
#include "definedClasses.h"

  Button::Button(uint8_t buttonPin) {
      pin = buttonPin;
      pinMode(pin, INPUT_PULLUP);

      lastState = HIGH;
      currentState = HIGH;
      stableState = HIGH;

      firstScanDone = false;

      lastChangeMillis = 0;
      currentScanMillis = 0;
      debounceTimeMilSec = 40;
  }

  bool Button::scanButton() {
    bool retVal = false;
      currentScanMillis = millis();
      if(!firstScanDone){
        lastChangeMillis = currentScanMillis;
        firstScanDone = true;
      }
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