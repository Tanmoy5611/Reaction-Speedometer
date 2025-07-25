#include <avr/io.h>
#include <avr/interrupt.h>
#include "interrupts.h"

// External flags for button presses
volatile uint8_t button1Pressed = 0;
volatile uint8_t button2Pressed = 0;
volatile uint8_t button3Pressed = 0;

void initInterrupts(void) {
    // Enable pin change interrupt for PCINT[14:8]
    PCICR |= (1 << PCIE1);

    // Enable PC1, PC2, PC3 interrupts
    PCMSK1 |= (1 << PC1) | (1 << PC2) | (1 << PC3);

    // Set all 3 as input with pull-up
    DDRC &= ~((1 << PC1) | (1 << PC2) | (1 << PC3));
    PORTC |= (1 << PC1) | (1 << PC2) | (1 << PC3);
}

ISR(PCINT1_vect) {
    if (!(PINC & (1 << PC1))) button1Pressed = 1;
    if (!(PINC & (1 << PC2))) button2Pressed = 1;
    if (!(PINC & (1 << PC3))) button3Pressed = 1;
}