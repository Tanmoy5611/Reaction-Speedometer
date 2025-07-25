#ifndef INTERRUPTS_H
#define INTERRUPTS_H

void initInterrupts(void);

// Declare external button flags
extern volatile uint8_t button1Pressed;
extern volatile uint8_t button2Pressed;
extern volatile uint8_t button3Pressed;

#endif