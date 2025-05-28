#include <stdlib.h>
#include "structs.h"

// Create a LEVEL struct with memory allocation
LEVEL* createLevel(int levelNr) {
    // Allocate memory on the heap for one LEVEL structure
    LEVEL* level = (LEVEL*)malloc(sizeof(LEVEL));

    // Set the level number (e.g., 1–5)
    level->levelNr = levelNr;

    // Allocate memory for storing 10 test measurements (reaction times)
    level->measurements = (unsigned long*)malloc(10 * sizeof(unsigned long));

    return level;
}

// Free the memory used by a LEVEL struct
void freeLevel(LEVEL* level) {
    if (level != NULL) {
        // First free the measurements array inside the struct
        if (level->measurements != NULL) {
            free(level->measurements);
        }

        // Then free the LEVEL struct itself
        free(level);
    }
}