#define __DELAY_BACKWARD_COMPATIBLE__

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "../include/config.h"
#include "../lib/lander/lander.h"

volatile uint8_t secondsPassed = 0;
volatile uint8_t burstActive = 0;

ISR(TIMER1_COMPA_vect) {
    secondsPassed = 1;
}

ISR(INT0_vect) {
    if (!(PIND & (1 << PD2)) && burstActive < MAX_BURST) {
        burstActive += 10; // Each press adds 10L fuel burst
    }
}

int main(void) {
    initLander();
    setupTimer();
    setupButton();
    sei(); // Enable global interrupts

    while (lander.distance > 0) {
        if (secondsPassed) {
            secondsPassed = 0;
            lander.burst = burstActive;
            burstActive = 0;

            updatePhysics();
            showParameters();
        }
    }

    // Final outcome (check if success or crash)
    if (lander.distance == 0 && lander.speed <= 5) {
        // Success sound or LED
    } else {
        // Crash logic
    }

    while (1); // Stay here
}