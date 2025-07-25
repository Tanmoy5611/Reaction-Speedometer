#include "buzzer.h"
#include <util/delay.h>

// Initialize buzzer pin (D3 = PD3) as OUTPUT
void initBuzzer(void) {
    BUZZER_DDR |= (1 << BUZZER_PIN);     // Set PD3 as output
    stopBuzzer();                        // Make sure buzzer is OFF
}

// Turn buzzer ON (Active LOW = pull LOW)
void turnBuzzerOn(void) {
    BUZZER_PORT &= ~(1 << BUZZER_PIN);   // LOW = ON
}

// Turn buzzer OFF
void stopBuzzer(void) {
    BUZZER_PORT |= (1 << BUZZER_PIN);    // HIGH = OFF
}

// Buzz 'times' times with 100ms ON/OFF
void buzzBuzzer(uint8_t times) {
    for (uint8_t i = 0; i < times; i++) {
        turnBuzzerOn();     // ON
        _delay_ms(100);
        stopBuzzer();       // OFF
        _delay_ms(100);
    }

    stopBuzzer();           // Final safety
}

// Short distraction buzz
void randomBuzzerDistraction(void) {
    turnBuzzerOn();
    _delay_ms(120);
    stopBuzzer();
}

// Startup melody
void playStartupMelody(void) {
    for (uint8_t i = 0; i < 3; i++) {
        turnBuzzerOn();     // ON
        _delay_ms(200);
        stopBuzzer();       // OFF
        _delay_ms(100);
    }

    stopBuzzer();           // Final OFF (very important!)
}