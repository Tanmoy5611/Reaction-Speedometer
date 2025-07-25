#include <stdlib.h>
#include "structs.h"

// Create and initialize a LEVEL struct on the heap
LEVEL* createLevel(int levelNr) {
    LEVEL* level = (LEVEL*)malloc(sizeof(LEVEL));
    if (level == NULL) return NULL;

    level->levelNr = levelNr;
    level->measurements = (unsigned long*)malloc(10 * sizeof(unsigned long));

    return level;
}

// Free the memory used by a LEVEL struct and its internal array
void freeLevel(LEVEL* level) {
    if (level != NULL) {
        if (level->measurements != NULL) {
            free(level->measurements);
        }
        free(level);
    }
}