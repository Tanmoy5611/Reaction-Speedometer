#include <avr/io.h>
#include <util/delay.h>
#include "button.h"

void initAllButtons() {
    DDRC &= ~((1 << PC1) | (1 << PC2) | (1 << PC3));
    PORTC |= (1 << PC1) | (1 << PC2) | (1 << PC3);
}

bool isButtonPressed(int buttonPin) {
    _delay_us(500);
    return !(PINC & (1 << buttonPin));
}