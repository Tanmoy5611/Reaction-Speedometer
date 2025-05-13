#include <avr/io.h>
#include <util/delay.h>
#include "usart.h"
#include "nim.h"

int main(void) {
    initUSART();
    NimGame* game = startGame();
    playGame(game);
    showResult(game);
    cleanup(game);
    return 0;
}