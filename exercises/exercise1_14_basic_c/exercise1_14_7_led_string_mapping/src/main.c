// Main code for exercise1_14_7_led_string_mapping
#include <avr/io.h>
#include <util/delay.h>

#define LED_PORT PORTB
#define LED_DDR  DDRB

// Setup 4 LEDs
void setupLEDs() {
    LED_DDR |= 0x0F;
}

// Light LEDs based on character input
void lightFromString(const char *str) {
    while (*str != '\0') {
        uint8_t led = *str - 'a';    // Map 'a' -> 0, 'b' -> 1, etc.
        LED_PORT = (1 << led);
        _delay_ms(500);
        str++;  // Move to next character
    }
}

int main(void) {
    const char *sequence = "abcdabcd";

    setupLEDs();
    while (1) {
        lightFromString(sequence);
        _delay_ms(2000);
    }
}