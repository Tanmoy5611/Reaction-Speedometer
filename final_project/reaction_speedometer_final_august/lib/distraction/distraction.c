#include "../led/led.h"
#include "../buzzer/buzzer.h"
#include <stdlib.h>
#include <util/delay.h>
#include "distraction.h"

// Trigger a random distraction (LED, buzzer, or both)
void distractPlayer(void) {
    uint8_t choice = rand() % 3;

    // Always stop any leftover signal first
    stopBuzzer();
    PORTB &= ~((1 << PB2) | (1 << PB3) | (1 << PB4)); // Turn off all LEDs

    if (choice == 0) {
        flashLED(3); // Flash LED 3 times
    } else if (choice == 1) {
        buzzBuzzer(2); // Buzz twice
    } else {
        flashLED(2);   // Flash twice
        buzzBuzzer(1); // Buzz once
    }

    // Final safety reset again
    stopBuzzer();
    PORTB &= ~((1 << PB2) | (1 << PB3) | (1 << PB4));
}