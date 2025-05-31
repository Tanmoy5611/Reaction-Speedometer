#include <avr/io.h>
#include <util/delay.h>
#include "display.h"

// 7-segment display lookup table for numbers 0-9
const uint8_t DIGIT_MAP[] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9
};

// Write a number (0-9999) on the 4-digit display
void writeNumber(uint16_t number) {
    // Assuming we have PORTs set to control the display
    for (int i = 0; i < 4; i++) {
        uint8_t digit = number % 10;   // Extract last digit
        number /= 10;
        // Example: PORTD = DIGIT_MAP[digit];
        _delay_ms(5);
    }
}