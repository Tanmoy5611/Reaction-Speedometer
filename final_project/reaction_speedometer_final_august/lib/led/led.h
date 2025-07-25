#ifndef LED_H
#define LED_H

#include <avr/io.h>

#define LED_DDR   DDRB
#define LED_PORT  PORTB
#define LED1      PB2
#define LED2      PB3
#define LED3      PB4

void initLED(void);
void flashLED(uint8_t times);
void turnOffLEDs(void);

#endif