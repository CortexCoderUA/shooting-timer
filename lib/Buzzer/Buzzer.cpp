#include "Buzzer.hpp"

Buzzer::Buzzer(uint8_t pin) : _pin(pin) {}

void Buzzer::begin() {
    pinMode(_pin, OUTPUT);
}

void Buzzer::playBeep(uint16_t freq, uint32_t duration) {
    tone(_pin, freq);
    _stopTime = millis() + duration;
    _isPlaying = true;
}

void Buzzer::update() {
    if (_isPlaying && millis() >= _stopTime) {
        noTone(_pin);
        _isPlaying = false;
    }
}
