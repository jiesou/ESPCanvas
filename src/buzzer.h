#pragma once
#include <Arduino.h>
#define BUZZER_PIN 2

void buzzer_init();

void buzzer_update();

void buzzer_on_when(unsigned int frequency, uint8_t delay = 0);

inline void buzzer_on(unsigned int frequency, unsigned long duration)
{
    tone(BUZZER_PIN, frequency, duration);
}

void buzzer_on_for(unsigned int frequency, unsigned long duration, uint8_t delay = 0);

inline void buzzer_off()
{
    noTone(BUZZER_PIN);
}

inline void buzzer_tap_low()
{
    buzzer_on(500, 10);
}

inline void buzzer_tap_high()
{
    buzzer_on(1000, 10);
}

inline void buzzer_tada()
{
    buzzer_on(3000, 10);
    buzzer_on_for(500, 10, 5);
    buzzer_on_for(2000, 5, 10);
}
inline void buzzer_warn()
{
    buzzer_on(200, 500);
}
