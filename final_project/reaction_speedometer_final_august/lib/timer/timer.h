#ifndef TIMER_H
#define TIMER_H

// Initialize Timer1 in normal mode
void initTimer(void);

// Start the timer (reset TCNT1 and store start time)
void startTimer(void);

// Stop the timer (store stop time)
void stopTimer(void);

// Return elapsed time in milliseconds (stop - start)
unsigned long getElapsedTime(void);

#endif