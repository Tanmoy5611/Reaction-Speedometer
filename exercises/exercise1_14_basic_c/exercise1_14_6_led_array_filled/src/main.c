// Main code for exercise1_14_6_led_array_filled
#include <avr/io.h>
#include <util/delay.h>

#define LED_PORT PORTB
#define LED_DDR  DDRB

// Initialize PB0 for a single LED
void setupLED() {
    LED_DDR |= (1 << PB0);
}

// Flash LED with delays from array
void fillArrayAndLight(uint16_t *array, uint8_t size) {
    for (uint8_t i = 0; i < size; i++) {
        LED_PORT |= (1 << PB0);        // LED ON
        _delay_ms(array[i]);           // Time from array
        LED_PORT &= ~(1 << PB0);       // LED OFF
        _delay_ms(200);                // Short pause
    }
}

int main(void) {
    uint16_t times[20];
    for (uint8_t i = 0; i < 20; i++) {
        times[i] = 10 + i * 50;  // 10ms, 60ms, ..., 1000ms
    }

    setupLED();
    while (1) {
        fillArrayAndLight(times, 20);
        _delay_ms(2000);
    }
}