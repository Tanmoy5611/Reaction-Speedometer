#include <avr/io.h>
#include "timer.h"

// Internal variables to store timer values
static unsigned int start = 0;
static unsigned int stop = 0;

// Initialize Timer1 in normal mode with prescaler of 8
void initTimer(void) {
    TCCR1A = 0;            // Set Timer1 to normal counting mode
    TCCR1B = (1 << CS11);  // Start timer with prescaler = 8
                           // With 16MHz clock → 1 tick = 0.5 microseconds
    TCNT1 = 0;             // Reset the counter
}

// Start the timer (reset and store starting point)
void startTimer(void) {
    TCNT1 = 0;     // Reset timer counter to 0
    start = TCNT1; // Store current value as start time
}

// Stop the timer (store end point)
void stopTimer(void) {
    stop = TCNT1;  // Save current counter value as stop time
}

// Calculate and return elapsed time in milliseconds
unsigned long getElapsedTime(void) {
    // Each tick = 0.5 microseconds → divide by 2 to get milliseconds
    return (stop - start) / 2;
}