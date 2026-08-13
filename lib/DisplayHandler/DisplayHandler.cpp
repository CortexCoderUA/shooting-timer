#include "DisplayHandler.hpp"
#include "config.h"

DisplayHandler::DisplayHandler() {}

void DisplayHandler::begin() {
    _oled.init();
    Wire.setClock(Config::I2C_SPEED);
    _oled.clear();
    _oled.setScale(Config::DISPLAY_SCALE);
    _oled.home();
}

void DisplayHandler::showTime(uint32_t ms) {
    uint16_t totalSeconds = ms / 1000;
    uint8_t minutes = totalSeconds / 60;
    uint8_t seconds = totalSeconds % 60;
    uint8_t centiseconds = (ms % 1000) / 10;

    _oled.clear();
    _oled.home();
    
    if (minutes < 10) _oled.print("0");
    _oled.print(minutes);
    _oled.print(":");
    if (seconds < 10) _oled.print("0");
    _oled.print(seconds);
    _oled.print(".");
    if (centiseconds < 10) _oled.print("0");
    _oled.print(centiseconds);
}

void DisplayHandler::showCountdown(uint8_t secondsLeft) {
    _oled.clear();
    _oled.home();
    _oled.print("Start in ");
    _oled.print(secondsLeft);
    _oled.print("...");
}

void DisplayHandler::showText(const char* text) {
    _oled.clear();
    _oled.home();
    _oled.print(text);
}
