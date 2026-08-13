#include <Arduino.h>
#include <GyverOLED.h>
#include <GyverButton.h>

#include "config.h"
#include "Buzzer.hpp"
#include "DisplayHandler.hpp"

DisplayHandler display;
Buzzer buzz(Config::BUZZER_PIN);

#define BTN_PIN1 4
#define BUZZER 6
#define SCALE 2

GyverOLED<SSD1306_128x32, OLED_NO_BUFFER> oled;
GButton btn(BTN_PIN1);

volatile bool running = false;
uint32_t lastMillis = 0;
uint32_t elapsed = 0;

volatile bool beep = false;

bool waitingToStart = false;      // Чи очікуємо запуск після затримки
uint32_t startDelayBegin = 0;     // Час початку затримки
uint32_t startDelay = 0;          // Затримка в мс (випадкова)

void displayTime(uint32_t ms) {
  uint16_t totalSeconds = ms / 1000;
  uint8_t minutes = totalSeconds / 60;
  uint8_t seconds = totalSeconds % 60;
  uint8_t centiseconds = (ms % 1000) / 10;

  oled.clear();
  oled.home();
  oled.setScale(SCALE);

  if (minutes < 10) oled.print("0");
  oled.print(minutes);
  oled.print(":");
  if (seconds < 10) oled.print("0");
  oled.print(seconds);
  oled.print(".");
  if (centiseconds < 10) oled.print("0");
  oled.print(centiseconds);
}

void interrupt(){
  running = false;
  beep = true;
}

void setup() {
  attachInterrupt(0, interrupt, FALLING);

  oled.init();
  Wire.setClock(800000L);
  oled.clear();
  oled.setScale(SCALE);
  oled.home();
  oled.print("00:00.00");
  btn.setDebounce(80);

  randomSeed(analogRead(A0)); // Ініціалізація генератора випадкових чисел
}

void loop() {
  btn.tick();

  if(beep){
    beep = false;

    tone(BUZZER, 300);
    delay(100);
    noTone(BUZZER);
  }

  if (btn.isClick()) {
    if (!running && !waitingToStart) {
      startDelay = random(1000, 5001);
      waitingToStart = true;
      startDelayBegin = millis();
      oled.clear();
      oled.home();
      oled.print("Start in ");
      oled.print((startDelay + 999) / 1000);
      oled.print("...");
    } else if (running) {
      running = false;
    } else if (waitingToStart) {
      waitingToStart = false;
      oled.clear();
      displayTime(elapsed);
    }
  }

  if (btn.isHold()) {
    running = false;
    waitingToStart = false;
    elapsed = 0;
    displayTime(0);
  }

  if (waitingToStart) {
    uint32_t now = millis();
    uint32_t diff = now - startDelayBegin;
    if (diff >= startDelay) {
      elapsed = 0;
      running = true;
      waitingToStart = false;
      lastMillis = now;

      // Start signal
      tone(BUZZER, 1000);  // 1000 Hz
      delay(200);          // 200 ms
      noTone(BUZZER);

    } else {
      oled.clear();
      oled.home();
      oled.print("Start in ");
      int secondsLeft = (startDelay - diff + 999) / 1000;
      oled.print(secondsLeft);
      oled.print("...");
      delay(200);
    }
  }

  if (running) {
    uint32_t now = millis();
    elapsed += now - lastMillis;
    lastMillis = now;
    displayTime(elapsed);
    delay(10);
  }
}
