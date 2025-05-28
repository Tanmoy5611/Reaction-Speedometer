#ifndef BUZZER_H
#define BUZZER_H

#include <avr/io.h>
#include <util/delay.h>

// Set the buzzer pin here (e.g., D7 = PD7)
#define BUZZER_DDR  DDRD
#define BUZZER_PORT PORTD
#define BUZZER_PIN  PD7

void enableBuzzer(void);
void playTone(float frequency, uint32_t duration);
void disableBuzzer(void);

#endif