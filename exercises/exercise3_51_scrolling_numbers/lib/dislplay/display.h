// display.h - Header file for 7-segment display functions
#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

// Initialize the 7-segment display
void initDisplay(void);

// Write 4 digits to the display
void displayWrite(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4);

#endif // DISPLAY_H