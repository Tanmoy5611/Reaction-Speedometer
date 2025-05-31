#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "button.h"

// Global variables to track LED states
volatile uint8_t led0_state = 0;
volatile uint8_t led1_state = 0;
volatile uint8_t led2_state = 0;

// ISR for Button 0 - toggle LED0
ISR(INT0_vect) {
    _delay_ms(50); // Software debounce
    led0_state ^= 1;
}

// ISR for Button 1 - toggle LED1
ISR(INT1_vect) {
    _delay_ms(50); // Software debounce
    led1_state ^= 1;
}

// ISR for Button 2 - toggle LED2
ISR(INT2_vect) {
    _delay_ms(50); // Software debounce
    led2_state ^= 1;
}

// Setup LEDs as output
void setupLEDs() {
    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2); // Set PB0, PB1, PB2 as outputs
}

int main(void) {
    setupLEDs();
    enableAllButtonInterrupts();

    while (1) {
        // If state is ON, blink the LED; otherwise keep it OFF
        if (led0_state) {
            PORTB ^= (1 << PB0); // Toggle LED0
        }
        if (led1_state) {
            PORTB ^= (1 << PB1); // Toggle LED1
        }
        if (led2_state) {
            PORTB ^= (1 << PB2); // Toggle LED2
        }
        _delay_ms(500); // Blink speed
    }
}