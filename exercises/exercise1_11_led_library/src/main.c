#include <avr/io.h>
#include <util/delay.h>
#include "../lib/led/led.h"

int main(void) {
    enableAllLeds();         // Set all PC0–PC3 as outputs
    lightDownAllLeds();      // Make sure all are OFF first

    // Light up PC0 and PC2
    lightUpMultipleLeds(0b00000101);
    _delay_ms(1000);

    // Turn off PC2
    lightDownOneLed(2);
    _delay_ms(1000);

    // Toggle PC0
    lightToggleOneLed(0);
    _delay_ms(1000);

    // Blink all LEDs 3 times
    for (int i = 0; i < 3; i++) {
        lightUpAllLeds();
        _delay_ms(500);
        lightDownAllLeds();
        _delay_ms(500);
    }

    while (1);
}