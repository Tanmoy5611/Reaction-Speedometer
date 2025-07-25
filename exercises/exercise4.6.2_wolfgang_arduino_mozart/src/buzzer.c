#include <avr/io.h>
#include <util/delay.h>
#include "buzzer.h"

#define BUZZER_PIN PD3

void initBuzzer(void) {
    DDRD |= (1 << BUZZER_PIN); // Output mode
}

void playTone(uint16_t frequency, uint16_t duration_ms) {
    uint32_t period_us = 1000000UL / frequency;       // One period in microseconds
    uint32_t cycles = (frequency * duration_ms) / 1000; // Number of full cycles in the given duration

    for (uint32_t i = 0; i < cycles; i++) {
        PORTD |= (1 << BUZZER_PIN);  // ON
        for (volatile uint16_t d = 0; d < period_us / 2; d++) {
            __asm__ __volatile__("nop");
        }

        PORTD &= ~(1 << BUZZER_PIN); // OFF
        for (volatile uint16_t d = 0; d < period_us / 2; d++) {
            __asm__ __volatile__("nop");
        }
    }
}