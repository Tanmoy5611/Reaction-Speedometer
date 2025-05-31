// Main code for exercise1_14_4_led_longer_burn
#include <avr/io.h>
#include <util/delay.h>

#define LED_PORT PORTB
#define LED_DDR  DDRB
#define LED_PIN  PB0

// Set PB0 as output
void setupLED() {
    LED_DDR |= (1 << LED_PIN);
}

// Increase LED ON time slowly
void increasingBurn() {
    for (uint16_t delay = 10; delay <= 1000; delay += 50) {
        LED_PORT |= (1 << LED_PIN);  // LED ON
        _delay_ms(delay);            // Stay ON longer and longer
        LED_PORT &= ~(1 << LED_PIN); // LED OFF
        _delay_ms(500);              // Wait between flashes
    }
}

int main(void) {
    setupLED();
    while (1) {
        increasingBurn();  // Repeat pattern
        _delay_ms(2000);
    }
}