#ifndef NIM_H
#define NIM_H
typedef struct {
    int moves[100];
    int moveCount;
    int matches;
    int maxTake;
} NimGame;
NimGame* startGame();
void playGame(NimGame* game);
void showResult(NimGame* game);
void cleanup(NimGame* game);
#endif