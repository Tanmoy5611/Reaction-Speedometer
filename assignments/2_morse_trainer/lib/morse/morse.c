#include <util/delay.h>
#include <avr/io.h>
#include <stdlib.h>
#include <stdio.h>
#include "morse.h"
#include "led.h"
#include "usart.h"

// Morse code A-Z
const char* morseCode[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
};

void showCountdown() {
    for (int i = 4; i >= 0; i--) {
        for (int j = 0; j <= i; j++) lightUpLed(j);
        _delay_ms(500);
        for (int j = 0; j <= i; j++) lightDownLed(j);
        _delay_ms(300);
    }
}

void flashMorse(char letter) {
    int index = letter - 'A';
    const char* pattern = morseCode[index];

    while (*pattern) {
        for (int i = 0; i < 4; i++) lightUpLed(i);

        // Fixed delay logic
        if (*pattern == '.') {
            _delay_ms(250);
        } else {
            _delay_ms(800);
        }

        for (int i = 0; i < 4; i++) lightDownLed(i);
        _delay_ms(200);
        pattern++;
    }
}

char getRandomLetter() {
    return 'A' + (rand() % 26);
}

void showAnswerOptions(char correct, char* options) {
    printf("\nWhat is the letter for the Morse code?\n");
    for (int i = 0; i < 3; i++) {
        printf("Answer %c: %c\n", 'A' + i, options[i]);
    }
}

void danceLEDs() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            lightUpLed(j);
            _delay_ms(100);
            lightDownLed(j);
        }
    }
}