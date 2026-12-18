#pragma once

#if defined(BOARD_UNO)
    #include "boards/board_uno.h"
#elif defined(BOARD_PICO)
    #include "boards/board_pico.h"
#elif defined(BOARD_ESP32)
    #include "boards/board_esp32.h"
#elif defined(BOARD_STM32)
    #include "boards/board_stm32.h"
#else
    #error "No target board defined! Define BOARD_UNO, BOARD_PICO, BOARD_ESP32, or BOARD_STM32 in platformio.ini."
#endif
