#include <avr/io.h>
#include "seed.h"

/* Put timer into normal mode with the default prescaler (clk/64). 
   This starts TCNT1 ticking ≈ 250 kHz on a 16 MHz Arduino Uno.         */
void initSeed(void)
{
    TCCR1A = 0;                 // normal mode, no PWM
    TCCR1B = (1 << CS11) | (1 << CS10);  // prescaler 64
    TCNT1  = 0;                 // start from zero
}

/* Return whatever value happens to be in the 16-bit counter. */
uint16_t getSeed(void)
{
    return TCNT1;
}