#ifndef DISPLAY_H
#define DISPLAY_H

#include <avr/io.h>
#include <stdint.h>

//  Pin Configuration for Shift Register 
#define LATCH_DIO PD4   // Latch pin (connects to ST_CP)
#define CLK_DIO   PD7   // Clock pin (connects to SH_CP)
#define DATA_DIO  PB0   // Data pin (connects to DS)

//  Bit Order Definitions 
#define LSBFIRST 0      // Least Significant Bit First
#define MSBFIRST 1      // Most Significant Bit First

//  Logic Level Macros
#define HIGH 1
#define LOW  0

// Total number of segments (bits) to shift out
#define NUMBER_OF_SEGMENTS 8

//  Bit Manipulation Macros 
#define sbi(register, bit) (register |= _BV(bit))   // Set bit
#define cbi(register, bit) (register &= ~_BV(bit))  // Clear bit

//  Function Declarations

// Initialize the shift register control pins
void initDisplay();

// Write a single digit (0–9) to a specific 7-segment digit
void writeNumberToSegment(uint8_t segment, uint8_t value);

// Display a full number (0000–9999) on 4-digit display
void writeNumber(int number);

// Same as above, but hold the number for given delay (ms)
void writeNumberAndWait(int number, int delay);

// Write a single character (A-Z, a-z, 0-9, ?, space) to a segment
void writeCharToSegment(uint8_t segment, char character);

// Display first 4 characters of a string
void writeString(char* str);

// Show string and keep it on display for a delay
void writeStringAndWait(char* str, int delay);

#endif