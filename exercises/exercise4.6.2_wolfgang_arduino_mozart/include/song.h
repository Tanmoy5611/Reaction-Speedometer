#ifndef SONG_H
#define SONG_H

#include <stdint.h>

// Define the melody
extern const uint16_t mozart[][2];
extern const uint16_t MOZART_LENGTH;

// Declare function
void playSong(const uint16_t song[][2], uint16_t length);

#endif