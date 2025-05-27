#include "../lander/lander.h"
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <avr/interrupt.h>
#include "../../include/config.h"

LanderStatus lander = {
    .distance = INITIAL_DISTANCE,
    .speed = INITIAL_SPEED,
    .fuel = INITIAL_FUEL,
    .burst = 0
};

void initLander(void) {
    // Setup display, LED, serial, etc.
    DDRC |= 0x0F;  // PC0–PC3 for LEDs
    PORTC = 0x0F;
    // Init USART, etc.
}

void setupTimer(void) {
    TCCR1B |= (1 << WGM12); // CTC mode
    OCR1A = 15624; // 1 second at 16MHz prescaler 1024
    TCCR1B |= (1 << CS12) | (1 << CS10); // Prescaler 1024
    TIMSK1 |= (1 << OCIE1A); // Enable Timer1 compare interrupt
}

void setupButton(void) {
    DDRD &= ~(1 << PD2); // Input
    PORTD |= (1 << PD2); // Pull-up
    EICRA |= (1 << ISC00); // Any logical change
    EIMSK |= (1 << INT0);  // Enable INT0
}

void updatePhysics(void) {
    lander.speed += GRAVITY - (lander.burst / 5.0);
    lander.distance -= lander.speed;
    if (lander.distance < 0) lander.distance = 0;
    lander.fuel -= lander.burst;
    if (lander.fuel < 0) lander.fuel = 0;

    logStatus(); // Optional logging
}

void showParameters(void) {
    // Simulate 4-digit LED output + fuel LED logic
    if (lander.fuel > 1125)
        PORTC = 0x0F;
    else if (lander.fuel > 750)
        PORTC = 0x07;
    else if (lander.fuel > 375)
        PORTC = 0x03;
    else if (lander.fuel > 0)
        PORTC = 0x01;
    else
        PORTC = 0x00;
}

void logStatus(void) {
    char buf[64];
    sprintf(buf, "Dist: %.2f m, Speed: %.2f m/s, Fuel: %u, Burst: %u\n",
        lander.distance, lander.speed, lander.fuel, lander.burst);
    // Here you'd write it to serial or store in memory
}