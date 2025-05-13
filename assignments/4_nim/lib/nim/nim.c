#include <stdlib.h>
#include <stdio.h>
#include "nim.h"

NimGame* startGame() {
    NimGame* g = malloc(sizeof(NimGame));
    g->matches = 21;
    g->maxTake = 3;
    g->moveCount = 0;
    return g;
}

void playGame(NimGame* g) {
    while (g->matches > 1) {
        int take = (g->matches - 1) % (g->maxTake + 1);
        if (take == 0) take = 1 + rand() % g->maxTake;
        g->matches -= take;
        g->moves[g->moveCount++] = take;
        printf("Took: %d, Left: %d\n", take, g->matches);
    }
}

void showResult(NimGame* g) {
    for (int i = 0; i < g->moveCount; i++) {
        printf("Turn %d: %d matches\n", i + 1, g->moves[i]);
    }
}

void cleanup(NimGame* g) {
    free(g);
}