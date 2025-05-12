#include <util/delay.h>
#include <avr/io.h>

#define NUMBER_OF_LEDS 4

void enableLed(int lednumber)
{
    if (lednumber < 0 || lednumber >= NUMBER_OF_LEDS) return;
    DDRB |= (1 << (PB2 + lednumber)); // Set pin as output
}

void lightUpLed(int lednumber)
{
    if (lednumber < 0 || lednumber >= NUMBER_OF_LEDS) return;
    PORTB &= ~(1 << (PB2 + lednumber)); // Set pin LOW to turn ON LED
}

void lightDownLed(int lednumber)
{
    if (lednumber < 0 || lednumber >= NUMBER_OF_LEDS) return;
    PORTB |= (1 << (PB2 + lednumber)); // Set pin HIGH to turn OFF LED
}