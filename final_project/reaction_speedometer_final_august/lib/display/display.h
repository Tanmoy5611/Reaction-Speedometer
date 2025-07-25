#ifndef DISPLAY_H
#define DISPLAY_H

#include <avr/io.h>
#include <stdint.h>

// Shift Register Pins
#define LATCH_DIO PD4
#define CLK_DIO   PD7
#define DATA_DIO  PB0

// Bit order
#define LSBFIRST 0
#define MSBFIRST 1

#define HIGH 1
#define LOW  0

#define NUMBER_OF_SEGMENTS 8

// Bit manipulation
#define sbi(register, bit) (register |= _BV(bit))
#define cbi(register, bit) (register &= ~_BV(bit))

// Function declarations
void initDisplay();

void writeNumberToSegment(uint8_t segment, uint8_t value);
void writeNumber(int number);
void writeNumberAndWait(int number, int delay);

void writeCharToSegment(uint8_t segment, char character);
void writeCharWithDotToSegment(uint8_t segment, char character);

void writeDotToSegment(uint8_t segment);  // NEW for Level 1

void writeString(char* str);
void writeStringAndWait(char* str, int delay);

#endif