#include <avr/io.h>
#include "button.h"

#define BUTTON_PORT PINC
#define DDR_BUTTON DDRC
#define PORT_BUTTON PORTC

static uint8_t lastState[4] = {1, 1, 1, 1};

void enableButton(int button) {
    DDR_BUTTON &= ~(1 << button);     // Set as input
    PORT_BUTTON |= (1 << button);     // Enable pull-up resistor
}

int buttonPushed(int button) {
    uint8_t current = (BUTTON_PORT & (1 << button)) == 0;
    int pushed = (lastState[button] == 1 && current == 1);
    lastState[button] = current;
    return pushed;
}

int buttonReleased(int button) {
    uint8_t current = (BUTTON_PORT & (1 << button)) == 0;
    int released = (lastState[button] == 0 && current == 0);
    lastState[button] = current;
    return released;
}