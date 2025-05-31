// Main code for exercise1_14_2_led_10times
#include <avr/io.h>
#include <util/delay.h>

#define LED_PORT PORTB
#define LED_DDR  DDRB
#define LED_PIN  PB0
#define BLINK_DELAY 500

// Set PB0 pin as output
void setupLED() {
    LED_DDR |= (1 << LED_PIN);
}

// Blink LED exactly 10 times
void blinkLED10Times() {
    for (int i = 0; i < 10; i++) {
        LED_PORT |= (1 << LED_PIN);  // Turn LED ON
        _delay_ms(BLINK_DELAY);
        LED_PORT &= ~(1 << LED_PIN); // Turn LED OFF
        _delay_ms(BLINK_DELAY);
    }
}

int main(void) {
    setupLED();
    while (1) {
        blinkLED10Times();   // Blink 10 times
        _delay_ms(2000);     // Wait 2 seconds before repeating
    }
}