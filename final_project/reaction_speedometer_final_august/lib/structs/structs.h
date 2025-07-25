#ifndef STRUCTS_H
#define STRUCTS_H

// Define the LEVEL struct used for storing test results
typedef struct {
    int levelNr;                    // Level number (1 to 5)
    unsigned long* measurements;   // Array of 10 reaction times (in ms)
} LEVEL;

// Create a level object dynamically
LEVEL* createLevel(int levelNr);

// Free the memory used by a level
void freeLevel(LEVEL* level);

#endif