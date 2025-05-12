#include <avr/io.h>
#include "led.h"

void initAllLeds() {
    DDRB |= (1 << PB2) | (1 << PB3) | (1 << PB4) | (1 << PB5);
}

void lightUpLed(int led) {
    PORTB |= (1 << (PB2 + led));
}

void lightDownLed(int led) {
    PORTB &= ~(1 << (PB2 + led));
}