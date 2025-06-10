#include <avr/io.h>
#include <util/delay.h>
#include "buzzer.h"

#define BUZZER_PIN PD6 // OC0A (Arduino pin 6)

void enableBuzzer() {
    DDRD |= (1 << BUZZER_PIN); // Set buzzer pin as output
}

void playTone(float frequency, uint32_t duration) {
    uint16_t ocrValue = (uint16_t)((F_CPU / (2 * 8 * frequency)) - 1);

    TCCR0A = (1 << COM0A0) | (1 << WGM01); // Toggle OC0A on Compare Match, CTC Mode
    TCCR0B = (1 << CS01);                  // Prescaler 8
    OCR0A = ocrValue;

    uint32_t cycles = (uint32_t)((F_CPU / 8) * duration / 1000UL / (ocrValue + 1));

    for (uint32_t i = 0; i < cycles; i++) {
        _delay_us(1);
    }

    TCCR0A = 0; // Stop timer
    TCCR0B = 0;
    PORTD &= ~(1 << BUZZER_PIN); // Turn off buzzer
}

void disableBuzzer() {
    TCCR0A = 0;
    TCCR0B = 0;
}