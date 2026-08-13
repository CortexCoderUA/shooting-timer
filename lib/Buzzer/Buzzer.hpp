#pragma once
#include <Arduino.h>

class Buzzer {
public:
    explicit Buzzer(uint8_t pin);

    void begin();
    void playBeep(uint16_t freq, uint32_t duration);
    void update();
private:
    uint8_t _pin;
    uint32_t _stopTime = 0;
    bool _isPlaying = false;
};
