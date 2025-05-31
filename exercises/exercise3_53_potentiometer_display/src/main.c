#include <avr/io.h>
#include <util/delay.h>
#include "display.h"

// Function to initialize ADC
void initADC(void) {
    ADMUX = (1 << REFS0); // Reference voltage = AVcc (5V)
    ADCSRA = (1 << ADEN)  // ADC Enable
           | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // Prescaler 128
}

// Function to read ADC value
uint16_t readADC(uint8_t channel) {
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // Select ADC channel
    ADCSRA |= (1 << ADSC); // Start conversion
    while (ADCSRA & (1 << ADSC)); // Wait for conversion to finish
    return ADC;
}

int main(void) {
    initADC(); // Initialize ADC
    DDRD = 0xFF; // Set PORTD as output for display (example)

    while (1) {
        uint16_t potValue = readADC(0); // Read potentiometer from ADC0 (PC0)
        potValue = potValue * 5000UL / 1023; // Scale to 0-5000 mV

        writeNumber(potValue); // Display scaled value
        _delay_ms(500);

        // Exercise 2: Try reading buttons via ADC channels
        uint16_t buttonValue1 = readADC(1); // Button at PC1
        uint16_t buttonValue2 = readADC(2); // Button at PC2
        uint16_t buttonValue3 = readADC(3); // Button at PC3

        // Buttons are digital; ADC reads weird floating values
        // Not stable like potentiometer; result is unpredictable
    }
}