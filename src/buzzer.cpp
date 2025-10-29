#include "buzzer.h"

struct {
    unsigned long timestamp;
    uint8_t delay;
    unsigned int frequency;
    unsigned long duration;
    bool active;
    bool one_time; // true for buzzer_on_when, false for buzzer_on_for
} buzzer_state = {0, 0, 0, 0, false, false};

void buzzer_init() {
    pinMode(BUZZER_PIN, OUTPUT);
    buzzer_state.active = false;
}

void buzzer_update() {
    if (buzzer_state.active) {
        unsigned long now = millis();
        if (now >= buzzer_state.timestamp) {
            if (buzzer_state.one_time) {
                // For buzzer_on_when
                tone(BUZZER_PIN, buzzer_state.frequency);
                buzzer_state.active = false;
            } else {
                // For buzzer_on_for
                tone(BUZZER_PIN, buzzer_state.frequency, buzzer_state.duration);
                buzzer_state.active = false;
            }
        }
    }
}

void buzzer_on_when(unsigned int frequency, uint8_t delay)
{
    if (delay > 0) {
        buzzer_state.timestamp = millis() + delay;
        buzzer_state.delay = delay;
        buzzer_state.frequency = frequency;
        buzzer_state.active = true;
        buzzer_state.one_time = true;
    } else {
        // if delay is 0, trigger immediately
        tone(BUZZER_PIN, frequency);
        buzzer_state.active = false;
    }
}

void buzzer_on_for(unsigned int frequency, unsigned long duration, uint8_t delay)
{
    if (delay > 0) {
        buzzer_state.timestamp = millis() + delay;
        buzzer_state.delay = delay;
        buzzer_state.frequency = frequency;
        buzzer_state.duration = duration;
        buzzer_state.active = true;
        buzzer_state.one_time = false;
    } else {
        // if delay is 0, trigger immediately
        tone(BUZZER_PIN, frequency, duration);
        buzzer_state.active = false;
    }
}
