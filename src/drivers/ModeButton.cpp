#include "drivers/ModeButton.h"
#include "board_config.h"
#include "calibration.h"
#include <Arduino.h>

void ModeButton::init() {
    pinMode(Pins::MODE_BTN, INPUT_PULLUP);
}

bool ModeButton::update() {
    bool reading = digitalRead(Pins::MODE_BTN);
    bool pressedEvent = false;

    if (reading != _lastReading) {
        _lastDebounceTime = millis();
    }

    if ((millis() - _lastDebounceTime) > Calibration::DEBOUNCE_MS) {
        if (reading != _stableState) {
            _stableState = reading;
            // Active LOW press event
            if (_stableState == LOW) {
                pressedEvent = true;
            }
        }
    }

    _lastReading = reading;
    return pressedEvent;
}
