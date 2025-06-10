#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

// Include modules
#include "../lib/usart/usart.h"
#include "../lib/timer/timer.h"
#include "../lib/display/display.h"
#include "../lib/structs/structs.h"
#include "../lib/interrupts/interrupts.h"

#define LEVEL_COUNT 5
#define TEST_COUNT 2

#define LED_PORT PORTD
#define LED_PIN PD6

#define BUZZER_PORT PORTD
#define BUZZER_PIN PD7

volatile uint8_t reactionDone = 0;   // Set when user presses S1 (reaction button)
volatile uint8_t proceedToNext = 0;  // Set when user presses S1 at CNT? screen

// Flash LED (used in Level 3)
void flashLED() {
    for (int i = 0; i < 3; i++) {
        LED_PORT |= (1 << LED_PIN);
        _delay_ms(150);
        LED_PORT &= ~(1 << LED_PIN);
        _delay_ms(150);
    }
}

// Buzz buzzer (used in Level 4)
void buzzBuzzer() {
    for (int i = 0; i < 2; i++) {
        BUZZER_PORT |= (1 << BUZZER_PIN);
        _delay_ms(200);
        BUZZER_PORT &= ~(1 << BUZZER_PIN);
        _delay_ms(100);
    }
}

// LED + buzzer distraction (used in Level 5)
void distractPlayer() {
    int choice = rand() % 3;
    if (choice == 0) flashLED();
    else if (choice == 1) buzzBuzzer();
    else { flashLED(); buzzBuzzer(); }
}

int main(void) {
    // Initialize modules
    initUSART();
    initTimer();
    initDisplay();
    initInterrupts();

    // Set LED and Buzzer pins as output
    DDRD |= (1 << LED_PIN) | (1 << BUZZER_PIN);

    sei(); // Enable global interrupts

    LEVEL* levels[LEVEL_COUNT];
    int levelsPlayed = 0; // Track how many levels were completed

    printf("\n=== Reaction Speedometer Started ===\n");

    for (int i = 2; i < LEVEL_COUNT; i++) {
        levels[i] = createLevel(i + 1);
        levelsPlayed++;

        // Display current level on 7-segment (e.g., LVL1)
        char levelStr[5];
        snprintf(levelStr, sizeof(levelStr), "LVL%d", i + 1);
        writeStringAndWait(levelStr, 1500);

        for (int j = 0; j < TEST_COUNT; j++) {
            // Display test number (e.g., T003)
            char testStr[5];
            snprintf(testStr, sizeof(testStr), "T%03d", j + 1);
            writeStringAndWait(testStr, 1000);

            // Wait randomly between 1–3 seconds
            int delay = 1000 + (rand() % 2000);
            for (int d = 0; d < delay; d++) _delay_ms(1);

            // Signal for reaction based on level
            if (i + 1 == 3) flashLED();
            else if (i + 1 == 4) buzzBuzzer();
            else if (i + 1 == 5) distractPlayer();

            reactionDone = 0; // Reset flag

            startTimer();  // Start measuring reaction

            // Wait for user to press button (S1)
            while (!reactionDone);

            stopTimer();   // Stop timer when pressed

            unsigned long reaction = getElapsedTime();
            levels[i]->measurements[j] = reaction;

            printf("Level %d - Test %d: %lu ms\n", i + 1, j + 1, reaction);
            _delay_ms(400);
        }

        // Ask user if they want to continue (CNT?)
        writeStringAndWait("CNT?", 1000);

        proceedToNext = 0; // Reset continue flag

        // Give user 5 seconds to press button to continue
        for (int d = 0; d < 250; d++) {
            if (proceedToNext) break;
            _delay_ms(20);
        }

        // If button not pressed, break the loop early
        if (!proceedToNext) {
            break;
        }
    }

    //  Final summary 
    unsigned long total = 0;

    for (int i = 0; i < levelsPlayed; i++) {
        unsigned long sum = 0;
        for (int j = 0; j < TEST_COUNT; j++) {
            sum += levels[i]->measurements[j];
        }
        unsigned long avg = sum / TEST_COUNT;
        printf("Level %d average: %lu ms\n", i + 1, avg);
        total += avg;
    }

    unsigned long finalAvg = total / levelsPlayed;

    //  Realistic reaction age scaling
    int reactionAge;
    if (finalAvg < 300) reactionAge = 5;
    else if (finalAvg < 500) reactionAge = 10;
    else if (finalAvg < 800) reactionAge = 15;
    else if (finalAvg < 1200) reactionAge = 25;
    else if (finalAvg < 2000) reactionAge = 35;
    else if (finalAvg < 3000) reactionAge = 45;
    else reactionAge = 60;

    printf("Estimated Reaction Age: %dYr\n", reactionAge);

    char ageStr[5];
    snprintf(ageStr, sizeof(ageStr), "%03dY", reactionAge);
    writeStringAndWait(ageStr, 30000);

    while (1); // End program
}