#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "button.h"

// These are defined in main.c
extern volatile uint8_t button1Pressed;  // S1 (PC1)
extern volatile uint8_t button2Pressed;  // S2 (PC2)
extern volatile uint8_t button3Pressed;  // S3 (PC3)

void initButtons(void) {
    // Configure PC1 (A1), PC2 (A2), PC3 (A3) as inputs
    DDRC &= ~((1 << PC1) | (1 << PC2) | (1 << PC3));

    // Enable internal pull-up resistors
    PORTC |= (1 << PC1) | (1 << PC2) | (1 << PC3);

    // Enable pin change interrupt for Port C (PCINT14..8)
    PCICR |= (1 << PCIE1);

    // Enable interrupts specifically for PC1, PC2, and PC3
    PCMSK1 |= (1 << PC1) | (1 << PC2) | (1 << PC3);
}

// ISR: Triggered when any of PC1–PC3 change (pin change interrupt group 1)
ISR(PCINT1_vect) {
    _delay_ms(10); // Simple debounce (can be improved later)

    if (!(PINC & (1 << PC1))) {
        button1Pressed = 1;  // S1 pressed
    }
    if (!(PINC & (1 << PC2))) {
        button2Pressed = 1;  // S2 pressed
    }
    if (!(PINC & (1 << PC3))) {
        button3Pressed = 1;  // S3 pressed
    }
}