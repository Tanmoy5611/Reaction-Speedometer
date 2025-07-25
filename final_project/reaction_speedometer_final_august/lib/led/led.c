#include "led.h"
#include <util/delay.h>

// Setup LED pins (PB2, PB3, PB4)
void initLED(void) {
    LED_DDR |= (1 << LED1) | (1 << LED2) | (1 << LED3);     // Set as output
    LED_PORT |= (1 << LED1) | (1 << LED2) | (1 << LED3);    // Set HIGH (OFF if active LOW)
}

// Flash all LEDs a number of times (used in Level 3 or distraction)
void flashLED(uint8_t times) {
    for (uint8_t i = 0; i < times; i++) {
        // Turn ON (active LOW → pull LOW)
        LED_PORT &= ~((1 << LED1) | (1 << LED2) | (1 << LED3));
        _delay_ms(150);

        // Turn OFF (pull HIGH)
        LED_PORT |= (1 << LED1) | (1 << LED2) | (1 << LED3);
        _delay_ms(150);
    }
}

// Turn off all LEDs — for safety/reset
void turnOffLEDs(void) {
    LED_PORT |= (1 << LED1) | (1 << LED2) | (1 << LED3);  // HIGH = OFF
}