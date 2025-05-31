// Main code for exercise1_14_3_led_function_blink
#include <avr/io.h>
#include <util/delay.h>

#define LED_PORT PORTB
#define LED_DDR  DDRB
#define BLINK_DELAY 500

// Initialize PB0 - PB3 as output pins
void setupLEDs() {
    LED_DDR |= 0x0F;
}

// Function to blink any LED, any number of times
void blinkLED(uint8_t ledNumber, uint8_t times) {
    for (uint8_t i = 0; i < times; i++) {
        LED_PORT |= (1 << ledNumber);  // LED ON
        _delay_ms(BLINK_DELAY);
        LED_PORT &= ~(1 << ledNumber); // LED OFF
        _delay_ms(BLINK_DELAY);
    }
}

int main(void) {
    setupLEDs();
    while (1) {
        blinkLED(1, 10);  // Blink LED at position 1, 10 times
        _delay_ms(2000);  // Pause between repeats
    }
}