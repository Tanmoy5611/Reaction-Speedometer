// LED Chaos - Random LED blinking with random delays
// Author: Tanmoy Das

#include <avr/io.h>
#include <stdlib.h>    // for rand(), srand()
#include <stdint.h>    // for uint types

#define __DELAY_BACKWARD_COMPATIBLE__  // to allow variable delays
#include <util/delay.h>                // for _delay_ms()

#define LED_DDR DDRB        // All LEDs connected to PORTB
#define LED_PORT PORTB
#define LED_COUNT 8         // Number of LEDs on PORTB (D8 to D13, e.g. on KdG board)

void setupLEDs() {
    LED_DDR = 0xFF;     // Set all PORTB pins as output
    LED_PORT = 0x00;    // Start with all LEDs off
}

void turnOnLED(uint8_t ledIndex) {
    LED_PORT |= (1 << ledIndex);  // Set that bit HIGH
}

void turnOffLED(uint8_t ledIndex) {
    LED_PORT &= ~(1 << ledIndex); // Set that bit LOW
}

int main(void) {
    setupLEDs();

    // Seed the random generator (0 is fine for AVR, no real time clock)
    srand(0);

    while (1) {
        // Pick a random LED from 0 to (LED_COUNT - 1)
        uint8_t led = rand() % LED_COUNT;

        // Turn it on
        turnOnLED(led);

        // Random delay between 100ms to 1000ms
        uint16_t delayTime = (rand() % 901) + 100;
        _delay_ms(delayTime);

        // Turn off that LED
        turnOffLED(led);

        // Wait again before next LED
        delayTime = (rand() % 901) + 100;
        _delay_ms(delayTime);
    }
}