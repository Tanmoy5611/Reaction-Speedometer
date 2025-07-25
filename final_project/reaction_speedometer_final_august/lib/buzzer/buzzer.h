#ifndef BUZZER_H
#define BUZZER_H

#include <avr/io.h>

#define BUZZER_PORT PORTD
#define BUZZER_DDR  DDRD
#define BUZZER_PIN  PD3

void initBuzzer(void);
void buzzBuzzer(uint8_t times);
void stopBuzzer(void);
void randomBuzzerDistraction(void);
void turnBuzzerOn(void);
void playStartupMelody(void);

#endif