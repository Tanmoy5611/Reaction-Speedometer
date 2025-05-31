// Main file for Scrolling Numbers: exercise 3.5.1
#include <avr/io.h>
#include <util/delay.h>
#include "display.h" // Custom library to control 7-segment display

#define DELAY_MS 1000  // Time delay between each scroll

int main(void) {
    initDisplay();    // Initialize 7-segment display

    // Start with digits 1, 2, 3, 4
    uint8_t d1 = 1;
    uint8_t d2 = 2;
    uint8_t d3 = 3;
    uint8_t d4 = 4;

    while (1) {
        // Write current digits to the 7-segment display
        displayWrite(d1, d2, d3, d4);

        _delay_ms(DELAY_MS); // Wait for a second

        // Shift all digits one step left
        d1 = d2;
        d2 = d3;
        d3 = d4;
        d4 = (d4 + 1) % 10; // Increment d4 and wrap around 0-9
    }
}