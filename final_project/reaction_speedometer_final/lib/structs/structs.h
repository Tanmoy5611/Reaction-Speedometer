#ifndef STRUCTS_H
#define STRUCTS_H

//  Level Struct Definition

// This struct stores data for a single game level
typedef struct {
    int levelNr;                    // Level number (e.g., 1 to 5)
    unsigned long* measurements;   // Pointer to array of 10 reaction times (in ms)
} LEVEL;

//  Function Prototypes

// Creates a new level struct and allocates memory for measurements
LEVEL* createLevel(int levelNr);

// Frees the memory used by a level struct
void freeLevel(LEVEL* level);

#endif