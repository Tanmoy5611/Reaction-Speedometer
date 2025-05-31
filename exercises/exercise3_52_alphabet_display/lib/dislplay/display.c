#include "display.h"
#include <avr/io.h>
#include <util/delay.h>

// ALPHABET_MAP for A-Z (uppercase only)
const uint8_t ALPHABET_MAP[] = {
    0x88, 0x83, 0xC6, 0xA1, 0x86, 0x8E,
    0xC2, 0x89, 0xCF, 0xE1, 0x8A, 0xC7,
    0xEA, 0xC8, 0xC0, 0x8C, 0x4A, 0xCC,
    0x92, 0x87, 0xC1, 0xD5, 0x89, 0x91,
    0xA4
};

// Function to write a character to a specific 7-segment position
void writeCharToSegment(uint8_t segment, char character) {
    // Convert lowercase to uppercase
    if (character >= 'a' && character <= 'z') {
        character -= 32;
    }

    uint8_t value;

    // Check if character is A-Z
    if (character >= 'A' && character <= 'Z') {
        value = ALPHABET_MAP[character - 'A'];
    } else {
        value = SPACE; // Display empty if not A-Z
    }

    // Select the segment
    PORTC = ~(1 << segment);  // Activate correct segment
    PORTD = value;            // Send character value
}

// Function to write the first 4 characters of a string
void writeString(char* str) {
    for (uint8_t i = 0; i < 4; i++) {
        if (str[i] == '\0') {
            break; // End of string
        }
        writeCharToSegment(i, str[i]);
    }
}

// Function to write the string and wait with delay
void writeStringAndWait(char* str, int delay) {
    writeString(str);
    _delay_ms(delay);
}