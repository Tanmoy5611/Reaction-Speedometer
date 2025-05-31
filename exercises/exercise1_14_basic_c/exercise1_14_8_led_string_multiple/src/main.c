// Main code for exercise1_14_8_led_string_multiple
#include <avr/io.h>
#include <util/delay.h>

#define LED_PORT PORTB
#define LED_DDR  DDRB

// Setup 4 LEDs
void setupLEDs() {
    LED_DDR |= 0x0F;
}

// Light LEDs multiple times based on letter position
void lightFromStringMultiple(const char *str) {
    while (*str != '\0') {
        uint8_t led = *str - 'a';  // Map 'a' to 0, 'b' to 1, etc.
        for (uint8_t i = 0; i <= led; i++) {  // Blink multiple times
            LED_PORT = (1 << led);
            _delay_ms(300);
            LED_PORT = 0x00;
            _delay_ms(300);
        }
        str++;
    }
}

int main(void) {
    const char *randomSequence = "acbdabdc";

    setupLEDs();
    while (1) {
        lightFromStringMultiple(randomSequence);
        _delay_ms(3000);
    }
}