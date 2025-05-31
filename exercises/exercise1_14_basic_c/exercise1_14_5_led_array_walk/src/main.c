// Main code for exercise1_14_5_led_array_walk
#include <avr/io.h>
#include <util/delay.h>

#define LED_PORT PORTB
#define LED_DDR  DDRB

// Initialize first 4 pins as output
void setupLEDs() {
    LED_DDR |= 0x0F;
}

// Light LEDs based on array contents
void walkArrayAndLightLED(uint8_t *array, uint8_t size) {
    for (uint8_t i = 0; i < size; i++) {
        LED_PORT = (1 << array[i]);  // Light up the LED from array value
        _delay_ms(500);              // Delay for visible effect
    }
}

int main(void) {
    uint8_t ledArray[10] = {0, 1, 2, 3, 0, 1, 3, 2, 1, 0};

    setupLEDs();
    while (1) {
        walkArrayAndLightLED(ledArray, 10);
        _delay_ms(2000);
    }
}