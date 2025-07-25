#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include "buzzer.h"
#include "song.h"

// ✅ Optional USART init for debugging (can be removed if not needed)
void initUSART(void) {
    UBRR0H = 0;
    UBRR0L = 103;  // 9600 baud for 16MHz
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);     // Enable RX, TX
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);   // 8-bit data
}

void seedRandom() {
    while (PIND & (1 << PD2));  // Wait until button is pressed
    uint16_t seed = 0;

    while (!(PIND & (1 << PD2))) {  // While button is held down
        seed++;
        _delay_ms(1);               // Use constant delay inside loop
    }

    srand(seed);  // Use measured delay as seed
}

int main(void) {
    initUSART();     // Optional: Enable serial debugging
    initBuzzer();    // Setup buzzer pins
    sei();           // Enable global interrupts
    seedRandom();    // Use push button to generate randomness

    for (int i = 0; i < 4; i++) {
        playSong(mozart, MOZART_LENGTH);  // 🧠 Play song 4 times
        _delay_ms(500);                   // Small delay between repeats
    }

    while (1); // Infinite loop
}