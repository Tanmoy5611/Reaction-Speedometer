#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdlib.h>
#include "usart.h"
#include "led.h"
#include "button.h"
#include "morse.h"

int main(void) {
    initUSART();
    initAllLeds();
    initAllButtons();
    showCountdown();

    int score = 0;

    for (int round = 0; round < 5; round++) {
        char answer = getRandomLetter();
        char options[3] = {answer, getRandomLetter(), getRandomLetter()};
        flashMorse(answer);
        showAnswerOptions(answer, options);

        _delay_ms(3000);  // wait before reading

        if (isButtonPressed(PC1)) {
            if (options[0] == answer) score++;
        } else if (isButtonPressed(PC2)) {
            if (options[1] == answer) score++;
        } else if (isButtonPressed(PC3)) {
            if (options[2] == answer) score++;
        }

        printf("Score: %d\n", score);
        _delay_ms(1000);
    }

    printf("Final score: %d/5\n", score);
    danceLEDs();

    return 0;
}