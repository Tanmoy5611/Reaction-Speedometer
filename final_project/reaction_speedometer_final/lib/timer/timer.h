#ifndef TIMER_H
#define TIMER_H

// Timer1 Function Prototypes

// Initialize Timer1 in normal mode with prescaler = 8
void initTimer(void);

// Start the timer by resetting and saving the start time
void startTimer(void);

// Stop the timer and save the end time
void stopTimer(void);

// Return the elapsed time in milliseconds (based on start/stop)
unsigned long getElapsedTime(void);

#endif