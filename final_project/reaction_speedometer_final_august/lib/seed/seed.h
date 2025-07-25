#ifndef SEED_H
#define SEED_H

#include <stdint.h>

/** Initialise Timer 1 in free-running mode so TCNT1 keeps ticking. */
void initSeed(void);

/** Grab a 16-bit value from TCNT1 to use as a random seed. */
uint16_t getSeed(void);

#endif