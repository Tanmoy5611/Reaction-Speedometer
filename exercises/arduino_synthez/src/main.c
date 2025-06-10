#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "buzzer.h"     // Buzzer library: enableBuzzer(), playTone(), disableBuzzer()
#include "display.h"    // LED Display library: displayNumber()
#include "potentio.h"   // Potentiometer library: readPotentiometer()

#define BUTTON_PIN PIND2   // Using PD2 (INT0) as button input
#define DEBOUNCE_DELAY 50  // Debounce time in milliseconds
#define SOUND_DURATION 500 // Tone duration in milliseconds

volatile uint8_t playing = 0; // Global flag to indicate tone playing (0: off, 1: on)

// Interrupt Service Routine for Button (toggle play state)
ISR(INT0_vect) {
    _delay_ms(DEBOUNCE_DELAY); // Simple software debounce
    playing ^= 1;              // Toggle playing state (0 -> 1, 1 -> 0)
}

void initButtonInterrupt() {
    EIMSK |= (1 << INT0);  // Enable INT0
    EICRA |= (1 << ISC01); // Trigger on falling edge (button press)
    sei();                 // Global Interrupt Enable
}

int main() {
    enableBuzzer();          // Initialize buzzer
    initDisplay();           // Initialize LED display
    initPotentiometer();     // Initialize ADC for potentiometer
    initButtonInterrupt();   // Initialize button interrupt

    while (1) {
        uint16_t adcValue = readPotentiometer();      // Read raw ADC value (0-1023)
        float frequency = 100 + ((float)adcValue / 1023.0) * 900; // Map 100 Hz to 1000 Hz

        displayNumber((uint16_t)frequency);           // Display frequency on 7-seg display

        if (playing) {
            playTone(frequency, SOUND_DURATION);      // Play tone for 500 ms
            _delay_ms(100);                           // Small delay before next tone
        }
    }
}