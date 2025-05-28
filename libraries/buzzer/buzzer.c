#include "buzzer.h"

void enableBuzzer(void) {
    BUZZER_DDR |= (1 << BUZZER_PIN);     // Set buzzer pin as output
}

void disableBuzzer(void) {
    BUZZER_PORT &= ~(1 << BUZZER_PIN);   // Set pin LOW (turn off)
}

void playTone(float frequency, uint32_t duration) {
    uint32_t delay = 1000000 / (2 * frequency);  // Half-period in microseconds
    uint32_t cycles = (frequency * duration) / 1000;  // Total number of cycles

    for (uint32_t i = 0; i < cycles; i++) {
        BUZZER_PORT |= (1 << BUZZER_PIN);   // HIGH
        _delay_us(delay);
        BUZZER_PORT &= ~(1 << BUZZER_PIN);  // LOW
        _delay_us(delay);
    }
}