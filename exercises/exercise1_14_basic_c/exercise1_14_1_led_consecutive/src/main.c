// Main code for exercise1_14_1_led_consecutive
#include <avr/io.h>
#include <util/delay.h>

// Define LED port and data direction register
#define LED_PORT PORTB
#define LED_DDR  DDRB

// Time each LED stays ON (in milliseconds)
#define DELAY_TIME 500

// Set the first 4 pins of port B as output (LEDs are connected here)
void setupLEDs() {
    LED_DDR = 0x0F;
}

// Light up LEDs one by one
void lightUpConsecutively() {
    for (int i = 0; i < 4; i++) {
        LED_PORT = (1 << i);  // Only one LED ON at a time
        _delay_ms(DELAY_TIME);
    }
}

int main(void) {
    setupLEDs();  // Set LED pins as output
    while (1) {
        lightUpConsecutively();  // Keep lighting LEDs again and again
    }
}