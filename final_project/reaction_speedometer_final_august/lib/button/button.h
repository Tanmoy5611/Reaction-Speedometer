#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

// Volatile flags updated in ISR
extern volatile uint8_t button1Pressed;  // A1 (PC1) - Reaction button
extern volatile uint8_t button2Pressed;  // A2 (PC2) - Level selection
extern volatile uint8_t button3Pressed;  // A3 (PC3) - Back/confirm

// Call this in setup to initialize all buttons
void initButtons(void);

#endif