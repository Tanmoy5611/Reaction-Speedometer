#include <avr/io.h>
#include "led.h"

// Each LED is connected to PORTC, pins PC0–PC3

void enableOneLed(int led) {
    DDRC |= (1 << led); // Set bit as output
}

void enableMultipleLeds(uint8_t leds) {
    DDRC |= leds; // Enable multiple LEDs by OR-ing bits
}

void enableAllLeds() {
    DDRC |= 0x0F; // Enable PC0 to PC3
}

void lightUpOneLed(int led) {
    PORTC |= (1 << led); // Set bit HIGH
}

void lightUpMultipleLeds(uint8_t leds) {
    PORTC |= leds; // Set multiple bits HIGH
}

void lightUpAllLeds() {
    PORTC |= 0x0F; // Set PC0 to PC3 HIGH
}

void lightDownOneLed(int led) {
    PORTC &= ~(1 << led); // Clear bit
}

void lightDownMultipleLeds(uint8_t leds) {
    PORTC &= ~leds; // Clear selected bits
}

void lightDownAllLeds() {
    PORTC &= ~0x0F; // Clear PC0 to PC3
}

void lightToggleOneLed(int led) {
    PORTC ^= (1 << led); // Toggle specific LED
}