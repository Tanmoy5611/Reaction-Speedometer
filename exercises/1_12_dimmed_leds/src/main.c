#define __DELAY_BACKWARD_COMPATIBLE__  // Allow variables in _delay_ms
#include <avr/io.h>
#include <util/delay.h>
#include "../lib/led/led.h"  // Your custom LED library

int main(void) {
    enableOneLed(0); // Set PC0 as output

    while (1) {
        // 🔆 Fade In PC0 over 1 second
        fadeInLed(0, 1000);      // LED gets brighter gradually
        _delay_ms(500);          // Hold at full brightness

        // 🌑 Fade Out PC0 over 1 second
        fadeOutLed(0, 1000);     // LED dims gradually
        _delay_ms(500);          // Pause before next cycle
    }
}