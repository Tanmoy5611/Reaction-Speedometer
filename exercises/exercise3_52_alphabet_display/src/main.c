#include <avr/io.h>
#include <util/delay.h>
#include "display.h"

// Setup function for display
void setupDisplay() {
    DDRC = 0x0F;   // First 4 pins for selecting digits
    DDRD = 0xFF;   // All PORTD pins for segments
}

int main(void) {
    setupDisplay();

    char text[] = "EASY"; // Text to display

    while (1) {
        writeStringAndWait(text, 1000); // Display text with delay
    }
}