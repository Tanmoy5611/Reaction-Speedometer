#include <avr/io.h>
#include <util/delay.h>
#include "buzzer.h"
#include "song.h"

const uint16_t mozart[][2] = {
    {440, 250},
    {494, 250},
    {523, 250},
    {587, 250}
};

const uint16_t MOZART_LENGTH = sizeof(mozart) / sizeof(mozart[0]);

void playSong(const uint16_t song[][2], uint16_t length) {
    for (uint16_t i = 0; i < length; i++) {
        playTone(song[i][0], song[i][1]);
        _delay_ms(50); // short pause between notes
    }
}