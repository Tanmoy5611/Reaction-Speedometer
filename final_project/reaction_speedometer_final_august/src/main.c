#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

// Custom libraries
#include "../lib/usart/usart.h"
#include "../lib/timer/timer.h"
#include "../lib/display/display.h"
#include "../lib/structs/structs.h"
#include "../lib/button/button.h"
#include "../lib/buzzer/buzzer.h"
#include "../lib/led/led.h"
#include "../lib/seed/seed.h"
#include "../lib/distraction/distraction.h"

#define LEVEL_COUNT 7
#define TEST_COUNT 2

volatile uint8_t button1Pressed = 0;
volatile uint8_t button2Pressed = 0;
volatile uint8_t button3Pressed = 0;

void resetButtons() {
    button1Pressed = 0;
    button2Pressed = 0;
    button3Pressed = 0;
}

int main(void) {
    cli(); // Disable interrupts

    // I/O setup
    DDRB |= (1 << PB2) | (1 << PB3) | (1 << PB4);
    PORTB |= (1 << PB2) | (1 << PB3) | (1 << PB4);
    DDRD |= (1 << PD3);
    PORTD &= ~(1 << PD3);

    // Init
    initUSART();
    initTimer();
    initSeed();
    initDisplay();
    initButtons();
    initBuzzer();
    initLED();
    turnOffLEDs();
    stopBuzzer();

    // Startup
    writeStringAndWait("Hi  ", 1200);
    writeStringAndWait("PRES", 800);
    writeStringAndWait("LETS", 1000);
    writeStringAndWait("3   ", 400);
    writeStringAndWait("2   ", 400);
    writeStringAndWait("1   ", 400);
    writeStringAndWait("S2GO", 1000);   // Start Go
    playStartupMelody();               // Fun little tune to begin

    // Blink the dots across all 4 segments, 2 times
    for (int j = 0; j < 2; j++) {
        for (int i = 0; i < 4; i++) {
            writeDotToSegment(i);
            _delay_ms(250);
        }
        writeStringAndWait("    ", 250);    // Clear display
    }

    sei(); // Enable global interrupts (for timer)

    printf("========== 🚀 REACTION SPEEDOMETER ==========\n");
    printf("🎮 Buttons:\nS1 - LEFT   | S2 - CENTER   | S3 - RIGHT\n");
    printf("🔄 Use S1/S3 to switch levels, S2 to select.\n");

    LEVEL* levels[LEVEL_COUNT];     // Setup level array and counte
    uint8_t levelCount = 0;

    while (1) {                             // Main loop: show level selector screen
        uint8_t selectedLevel = 1;
        while (1) {
            char str[5];
            snprintf(str, sizeof(str), "LVL%d", selectedLevel);   // show level number (LVL1, LVL2...)
            writeStringAndWait(str, 300);
            if (button1Pressed) {                // S1 - next level
                button1Pressed = 0;
                selectedLevel = (selectedLevel % LEVEL_COUNT) + 1;
            }
            if (button3Pressed) {               // S3 - previous level
                button3Pressed = 0;
                selectedLevel = (selectedLevel == 1) ? LEVEL_COUNT : selectedLevel - 1;
            }
            if (button2Pressed) {                // S2 - select current level
                button2Pressed = 0;
                break;
            }
        }

        LEVEL* lvl = createLevel(selectedLevel);    // Create a level struct to store results
        if (!lvl || !lvl->measurements) continue;   // if level is null or invalid, skip this loop

        // LEVEL 6 - MEMORY SEQUENCE TEST
        if (selectedLevel == 6) {
            for (int i = 0; i < TEST_COUNT; i++) {
                stopBuzzer();                      // Make sure buzzer is off before starting
                turnOffLEDs();       
                printf("🧪 Level 6 - Test %d:\n", i + 1);

                char sequence[4];                     // This array holds a 3-letter sequence like "LCR"
                for (int s = 0; s < 3; s++) {
                    uint8_t idx = rand() % 3;          // Random number 0, 1, or 2
                    sequence[s] = (idx == 0) ? 'L' : (idx == 1) ? 'C' : 'R';   // Convert to char
                    writeCharToSegment(s, sequence[s]);                        // Show L/C/R on 7-seg
                    flashLED(s + 1);                                           // Flash LED 1/2/3 for effect
                    _delay_ms(500);
                }

                _delay_ms(500);
                writeStringAndWait("    ", 300);

                unsigned long time = 3000;
                uint8_t success = 0;                 // Flag to check if test was passed

                for (uint8_t attempt = 0; attempt < 3; attempt++) {
                    resetButtons();
                    startTimer();                 // ⏱Start measuring reaction time

                    uint8_t ok = 1;
                    for (int s = 0; s < 3; s++) {
                        while (!button1Pressed && !button2Pressed && !button3Pressed);   // Wait for any button press
                         //  Check if correct button was pressed for current character
                        if ((sequence[s] == 'L' && button1Pressed) ||
                            (sequence[s] == 'C' && button2Pressed) ||
                            (sequence[s] == 'R' && button3Pressed)) {
                            resetButtons();
                        } else {
                            ok = 0;                // Wrong button!
                            printf("❌ Wrong input! Try again (%d/3)\n", attempt + 1);
                            break;
                        }
                    }

                    if (ok) {
                        stopTimer();
                        time = getElapsedTime();   // Capture the player's reaction time
                        success = 1;
                        printf("🧠 Correct! Time: %lums\n", time);
                        break;
                    }
                }

                if (!success) {
                    printf("⚠️ Failed 3x. Max time assigned.\n");
                }

                lvl->measurements[i] = time;      // Save result into level struct
            }

            levels[levelCount++] = lvl;      // Add the level results to the levels array
            goto continuePrompt;             // Go back to level selector screen
        }

        //LEVEL 7 – PATTERN DISTRACTION TEST
        else if (selectedLevel == 7) {
            LEVEL* lvl = createLevel(selectedLevel);   // Create struct to store results
            if (!lvl || !lvl->measurements) continue;

            for (int i = 0; i < TEST_COUNT; i++) {
                stopBuzzer();
                turnOffLEDs();
                printf("🧪 Level 7 - Test %d:\n", i + 1);

                // 🎯 Generate a random target (LED+Button) and a pattern type
                uint8_t targetIndex = rand() % 3;
                uint8_t patternType = rand() % 3;

                // Show random signal pattern
                if (patternType == 0) {
                    for (int j = 0; j < 15; j++) {
                        writeDotToSegment(targetIndex);   // Show only dot distraction
                        _delay_ms(20);
                    }
                } else if (patternType == 1) {              // Pattern 1 – Flash the LED of the correct button once
                    flashLED(targetIndex + 1);              // (+1 because LED index starts from 1)
                } else {
                    // 🔤 Pattern 2 – Display signal character on segment (L/C/R)
                    char signal = (targetIndex == 0) ? 'L' : (targetIndex == 1) ? 'C' : 'R';
                    char signalStr[5] = "    ";
                    signalStr[0] = signal;                   // Insert char at first index
                    writeStringAndWait(signalStr, 300);
                    printf("🔤 Signal: %c\n", signal);
                }

                _delay_ms(500);
                writeStringAndWait("    ", 300);

                unsigned long time = 3000;
                uint8_t success = 0;

                for (uint8_t attempt = 0; attempt < 3; attempt++) {
                    resetButtons();
                    startTimer();

                    // ⏳ Wait for player input (only one allowed at a time)
                    while (!button1Pressed && !button2Pressed && !button3Pressed);

                    uint8_t ok = 0;
                    if ((targetIndex == 0 && button1Pressed) ||
                        (targetIndex == 1 && button2Pressed) ||
                        (targetIndex == 2 && button3Pressed)) {
                        ok = 1;             // Correct button was pressed
                    }

                    if (ok) {
                        stopTimer();
                        time = getElapsedTime();    // Calculate duration
                        success = 1;
                        printf("✅ Correct! Time: %lums\n", time);
                        break;
                    } else {
                        printf("❌ Wrong! Try again (%d/3)\n", attempt + 1);
                    }
                }

                if (!success) {
                    printf("⚠️ Failed 3x. Max time assigned.\n");
                }

                lvl->measurements[i] = time;
            }

            levels[levelCount++] = lvl;
            goto continuePrompt;
        }


        for (int i = 0; i < TEST_COUNT; i++) {
            stopBuzzer();
            turnOffLEDs();

            char label[5];
            snprintf(label, sizeof(label), "T%03d", i + 1);   // Label like T001, T002 etc.
            writeStringAndWait(label, 300);

            // 🎯 Randomly choose target (L=0, C=1, R=2)
            uint8_t targetIndex = rand() % 3;
            uint16_t delay = 1000 + (rand() % 6000);        // Random delay between 1s and 6s to prevent memorization
            while (delay--) _delay_ms(1);
            if (selectedLevel == 1) {                          // Pattern display logic depending on selected level:
                for (int j = 0; j < 15; j++) {               //Level 1 = dot appears at correct position
                    writeDotToSegment(targetIndex);         // Show dot (L/C/R)
                    _delay_ms(20);
                }

            } else if (selectedLevel == 2 || selectedLevel == 5) {
                // 🔤 Level 2 or 5 = Show character signal like 'L', 'C', or 'R'
                char signal = (targetIndex == 0) ? 'L' : (targetIndex == 1) ? 'C' : 'R';
                char signalStr[5] = "    ";
                signalStr[0] = signal;
                writeStringAndWait(signalStr, 300);    // Display the character on screen
                printf("🎯 Signal: %c\n", signal);

                if (selectedLevel == 5) {
                    distractPlayer();
                    stopBuzzer();
                    turnOffLEDs();
                }

            } else if (selectedLevel == 3) {         // Level 3 = LED blinks at correct position
                flashLED(targetIndex + 1);

            } else if (selectedLevel == 4) {        // Level 4 = Buzzer plays from correct direction
                buzzBuzzer(targetIndex + 1);        // +1 because buzzer index starts from 1
            }

            resetButtons();
            startTimer();

            // Wait until the user presses correct button
            while (1) {
                if (targetIndex == 0 && button1Pressed) break;
                if (targetIndex == 1 && button2Pressed) break;
                if (targetIndex == 2 && button3Pressed) break;
            }

            stopTimer();
            unsigned long time = getElapsedTime();      // get user's reaction time
            lvl->measurements[i] = time;
            printf("✅ Level %d - Test %d: %lums\n", selectedLevel, i + 1, time);

            stopBuzzer();
            turnOffLEDs();
            _delay_ms(300);
        }

        levels[levelCount++] = lvl;            // Save the full level measurements into memory

        continuePrompt:
        writeStringAndWait("CNT?", 800);     // Show “Continue?” prompt on display
        resetButtons();
        uint8_t cont = 0;
        for (int i = 0; i < 200; i++) {
            if (button1Pressed) {
                cont = 1;               //User wants to continue
                break;
            }
            _delay_ms(20);
        }

        if (!cont) break;        // Exit if no button was pressed within time
    }


    // Summary calculation
    unsigned long total = 0;
    for (int i = 0; i < levelCount; i++) {
        unsigned long sum = 0;
        for (int j = 0; j < TEST_COUNT; j++) {
            sum += levels[i]->measurements[j];
        }
        unsigned long avg = sum / TEST_COUNT;
        total += avg;
    }

    unsigned long finalAvg = total / levelCount;
    int age;                                      //Estimate player's reaction age based on final average
    if (finalAvg < 10000) age = 18;
    else if (finalAvg < 15000) age = 20;
    else if (finalAvg < 17000) age = 25;
    else if (finalAvg < 19000) age = 30;
    else if (finalAvg < 21000) age = 35;
    else if (finalAvg < 23000) age = 42;
    else if (finalAvg < 25000) age = 48;
    else if (finalAvg < 28000) age = 50;
    else if (finalAvg < 32000) age = 55;
    else if (finalAvg < 40000) age = 60;
    else if (finalAvg < 45000) age = 65;
    else if (finalAvg < 50000) age = 70;
    else if (finalAvg < 55000) age = 75;
    else age = 80;

    char ageStr[5];
    snprintf(ageStr, sizeof(ageStr), "%03dY", age);

    // Show final summary in Serial Monitor
    printf("\n========= 📋 FINAL REACTION REPORT =========\n");
    printf("👩‍🦰/👨‍🦱 Your reaction age: %dYr (Avg: %lu ms)\n", age, finalAvg);
    printf("🧪 Levels completed     : %d\n", levelCount);

    writeStringAndWait("SUMM", 1200);    // Show 'SUMM' (summary) label on display

    // 🔁 Show each level’s average one by one
    char dispStr[5];
    for (int i = 0; i < levelCount; i++) {
        unsigned long sum = 0;
        for (int j = 0; j < TEST_COUNT; j++) sum += levels[i]->measurements[j];  // Sum all attempts in the level
        unsigned long avg = sum / TEST_COUNT;           // Calculate level avg

        printf(" - Level %d Avg Time     : %lu ms\n", levels[i]->levelNr, avg);
        snprintf(dispStr, sizeof(dispStr), "L%03d", levels[i]->levelNr);
        writeStringAndWait(dispStr, 1000);

        snprintf(dispStr, sizeof(dispStr), "T%03lu", avg > 999 ? 999 : avg);
        writeStringAndWait(dispStr, 1000);
    }

    // 📊 Show final result summary
    printf("📊 Overall Avg Time    : %lu ms\n", finalAvg);
    writeStringAndWait("OVRG", 1000);
    snprintf(dispStr, sizeof(dispStr), "T%03lu", finalAvg > 999 ? 999 : finalAvg);
    writeStringAndWait(dispStr, 1000);

    printf("👩‍🦰/👨‍🦱 Estimated Reaction Age : %d years\n", age);
    writeStringAndWait("AGE ", 1000);
    writeStringAndWait(ageStr, 1500);
    // 💬 Give feedback to user based on their avg time
    if (finalAvg < 15000) {
        printf("🌟🌟🌟 Excellent reflexes!\n");
        writeStringAndWait("EXCL", 2000);
    } else if (finalAvg < 22000) {
        printf("🌟🌟 Good job! Still sharp!\n");
        writeStringAndWait("GJOB", 2000);
    } else if (finalAvg < 28000) {
        printf("🌟 Keep practicing! ⚡\n");
        writeStringAndWait("PRAC", 2000);
    } else {
        printf("🕰️ Try again… reaction slowing down!\n");
        writeStringAndWait("SLOW", 2000);
    }

    printf("============================================\n\n");


// === JavaFX-compatible serial output ===
_delay_ms(2000); // Give JavaFX time to open serial connection

usart_send_string("BEGIN_STATS\n");
_delay_ms(1000);

char serialBuffer[64];

for (int i = 0; i < levelCount; i++) {
    unsigned long sum = 0;
    for (int j = 0; j < TEST_COUNT; j++) {
        sum += levels[i]->measurements[j];
    }
    unsigned long avg = sum / TEST_COUNT;
    snprintf(serialBuffer, sizeof(serialBuffer), "Level %d avg: %lu ms\n", levels[i]->levelNr, avg);
    usart_send_string(serialBuffer);
    _delay_ms(1000); // Enough delay for each line
}

usart_send_string("END_STATS\n");
_delay_ms(1000);

// Finish game
writeStringAndWait("BYE ", 3000);

    return 0;
}