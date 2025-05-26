#include "led.h"
#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>

// Enable one LED as output
void enableOneLed(int led) {
    DDRC |= (1 << led);
}

// Enable multiple LEDs as outputs using bitmask
void enableMultipleLeds(uint8_t leds) {
    DDRC |= leds;
}

// Enable all LEDs
void enableAllLeds(void) {
    DDRC |= 0x0F; // PC0 to PC3
}

// Turn ON one LED
void lightUpOneLed(int led) {
    PORTC |= (1 << led);
}

// Turn OFF one LED
void lightDownOneLed(int led) {
    PORTC &= ~(1 << led);
}

// PWM dim function: dims LED to percentage for given duration
void dimLed(int led, int percentage, int duration) {
    int onTime = percentage / 10;         // e.g., 50% -> 5ms on
    int offTime = 10 - onTime;            // remaining time off
    int cycles = duration / 10;           // run for duration in 10ms slices

    for (int i = 0; i < cycles; i++) {
        if (onTime > 0) {
            PORTC |= (1 << led);          // LED ON
            _delay_ms(onTime);
        }
        if (offTime > 0) {
            PORTC &= ~(1 << led);         // LED OFF
            _delay_ms(offTime);
        }
    }
}

// Gradually fade in LED from 0% to 100%
void fadeInLed(int led, int duration) {
    int stepDelay = duration / 10;
    for (int p = 0; p <= 100; p += 10) {
        dimLed(led, p, stepDelay);
    }
}

// Gradually fade out LED from 100% to 0%
void fadeOutLed(int led, int duration) {
    int stepDelay = duration / 10;
    for (int p = 100; p >= 0; p -= 10) {
        dimLed(led, p, stepDelay);
    }
}