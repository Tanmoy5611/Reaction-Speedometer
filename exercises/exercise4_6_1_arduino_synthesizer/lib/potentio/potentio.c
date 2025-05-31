#include <avr/io.h>
#include "potentio.h"

void initPotentiometer() {
    ADMUX = (1 << REFS0);                 // AVcc with external capacitor at AREF pin
    ADCSRA = (1 << ADEN) | (1 << ADPS2);   // Enable ADC, prescaler = 16
}

uint16_t readPotentiometer() {
    ADMUX &= 0xF0; // Select ADC0 (PC0, pin A0)
    ADCSRA |= (1 << ADSC); // Start conversion
    while (ADCSRA & (1 << ADSC)); // Wait for conversion to complete
    return ADC;
}