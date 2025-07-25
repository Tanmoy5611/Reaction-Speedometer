#include <avr/io.h>
#include "timer.h"

// Timer1 tick = 0.5 microseconds (prescaler 8 @ 16MHz)
static unsigned int start = 0;
static unsigned int stop = 0;

// Set up Timer1 in normal counting mode with prescaler 8
void initTimer(void) {
    TCCR1A = 0;
    TCCR1B = (1 << CS11);  // Prescaler 8
    TCNT1 = 0;
}

// Reset and store the timer start point
void startTimer(void) {
    TCNT1 = 0;      // Reset counter
    start = TCNT1;
}

// Store the stop point
void stopTimer(void) {
    stop = TCNT1;
}

// Return the elapsed time in milliseconds (0.5us per tick)
unsigned long getElapsedTime(void) {
    return (stop - start) / 2;  // Convert from microseconds to ms
}