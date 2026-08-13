#pragma once

#include <Arduino.h>

// Hardware Config
namespace Config {
    constexpr uint8_t BTN_PIN        = 4;
    constexpr uint8_t BUZZER_PIN     = 6;
    constexpr uint8_t SENSOR_INT_PIN = 2;

    constexpr uint32_t I2C_SPEED    = 800000L;
    constexpr uint8_t DISPLAY_SCALE = 2;

    // Time Constants
    constexpr uint32_t MIN_DELAY_MS = 1000;
    constexpr uint32_t MAX_DELAY_MS = 5000;
}
