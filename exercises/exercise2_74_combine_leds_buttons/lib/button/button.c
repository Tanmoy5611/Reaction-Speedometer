#include <avr/io.h>
#include <avr/interrupt.h>
#include "button.h"

// Enable interrupt for a specific button (only 0 and 1)
void enableButtonInterrupt(int button) {
    if (button == 0) {
        // Enable INT0 interrupt
        EIMSK |= (1 << INT0);         // Enable external interrupt INT0
        EICRA |= (1 << ISC01);        // Trigger INT0 on falling edge
    } else if (button == 1) {
        // Enable INT1 interrupt
        EIMSK |= (1 << INT1);         // Enable external interrupt INT1
        EICRA |= (1 << ISC11);        // Trigger INT1 on falling edge
    }
}

// Enable interrupts for both buttons
void enableAllButtonInterrupts(void) {
    enableButtonInterrupt(0);     // Enable button 0 (D2)
    enableButtonInterrupt(1);     // Enable button 1 (D3)
}