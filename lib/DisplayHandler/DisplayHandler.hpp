#pragma once
#include <GyverOLED.h>
#include "config.h"

class DisplayHandler {
public:
    DisplayHandler();

    void begin();
    void showTime(uint32_t ms);
    void showCountdown(uint8_t secondsLeft);
    void showText(const char* text);
private:
    GyverOLED<SSD1306_128x32, OLED_NO_BUFFER> _oled;
};
