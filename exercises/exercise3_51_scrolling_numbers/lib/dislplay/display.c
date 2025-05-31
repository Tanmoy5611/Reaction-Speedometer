// display.c - Source file for 7-segment display functions
#include <avr/io.h>
#include "display.h"

// Example initialization (update based on your hardware connections)
void initDisplay(void) {
    // Example: Setup PORTB and PORTD as output (adjust pins accordingly)
    DDRB = 0xFF;  // All PORTB pins as output
    DDRD = 0xFF;  // All PORTD pins as output
}

// Example displayWrite function (you MUST adjust based on your real hardware)
void displayWrite(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4) {
    // This is a placeholder — your real display code will go here
    // For example, set PORTB/PORTD for each digit
}