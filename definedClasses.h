#ifndef HEADER_FOR_CLASSES_H
#define HEADER_FOR_CLASSES_H
#include <Arduino.h>
class Button {
public:
    uint8_t pin;

    bool lastState;
    bool currentState;
    bool stableState;
    bool firstScanDone;

    unsigned long lastChangeMillis;
    unsigned long currentScanMillis;
    unsigned long debounceTimeMilSec;

    Button(uint8_t buttonPin);
    bool scanButton();

};
#endif