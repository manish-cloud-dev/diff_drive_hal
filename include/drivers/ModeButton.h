#pragma once
#include <stdint.h>

class ModeButton {
public:
    void init();
    bool update(); // Returns true once per debounced press

private:
    bool _lastReading = true;
    bool _stableState = true;
    uint32_t _lastDebounceTime = 0;
};
