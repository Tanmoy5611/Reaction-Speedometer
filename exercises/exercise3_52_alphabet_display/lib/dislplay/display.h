#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

// Define a macro for empty segment
#define SPACE 0xFF

// Function prototypes
void writeCharToSegment(uint8_t segment, char character);
void writeString(char* str);
void writeStringAndWait(char* str, int delay);

#endif