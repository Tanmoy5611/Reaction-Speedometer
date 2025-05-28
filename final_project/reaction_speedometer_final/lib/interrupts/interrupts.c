#include <avr/io.h>
#include <avr/interrupt.h>
#include "interrupts.h"

// External global flag used in main
extern volatile uint8_t reactionDone;

// Initialize pin change interrupt on A1 (PC1) — S1 button
void initInterrupts(void) {
    // Enable pin change interrupt for PCINT[14:8] (Port C)
    PCICR |= (1 << PCIE1);

    // Enable pin change on PC1 (A1 = S1 button)
    PCMSK1 |= (1 << PC1);

    // Set PC1 (A1) as input
    DDRC &= ~(1 << PC1);

    // Enable internal pull-up to stabilize signal
    PORTC |= (1 << PC1);
}

// ISR for Pin Change Interrupt on PCINT[14:8] (Port C)
ISR(PCINT1_vect) {
    // Simple debounce: check if button is pressed (active LOW)
    if (!(PINC & (1 << PC1))) {
        reactionDone = 1;
    }
}