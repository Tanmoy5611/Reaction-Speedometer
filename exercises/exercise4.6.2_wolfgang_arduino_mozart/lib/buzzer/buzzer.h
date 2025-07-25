#ifndef BUZZER_H
#define BUZZER_H

#include <stdint.h>

// Function declarations
void initBuzzer(void);
void playTone(uint16_t frequency, uint16_t duration);
void initButton1(void);
uint8_t isButtonPressed1(void);

#endif