#include "display.h"
#include <util/delay.h>

// Segment map for numbers 0–9 (common cathode 7-segment codes)
const uint8_t SEGMENT_MAP[] = {
    0xC0, 0xF9, 0xA4, 0xB0,
    0x99, 0x92, 0x82, 0xF8,
    0x80, 0x90
};

// Segment map for capital letters A–Z
const uint8_t ALPHABET_MAP[] = {
    0x88, 0x83, 0xC6, 0xA1, 0x86,
    0x8E, 0xC2, 0x89, 0xCF, 0xE1,
    0x8A, 0xC7, 0xEA, 0xC8, 0xC0,
    0x8C, 0x4A, 0xCC, 0x92, 0x87,
    0xC1, 0xC1, 0xD5, 0x89, 0x91,
    0xA3
};

// Segment selection lines for 4-digit display (from left to right)
const uint8_t SEGMENT_SELECT[] = {
    0xF1, 0xF2, 0xF4, 0xF8
};

void initDisplay() {
    sbi(DDRD, LATCH_DIO);
    sbi(DDRD, CLK_DIO);
    sbi(DDRB, DATA_DIO);
}

void shift(uint8_t val, uint8_t bitorder) {
    for (uint8_t i = 0; i < NUMBER_OF_SEGMENTS; i++) {
        uint8_t bit = (bitorder == LSBFIRST)
                      ? !!(val & (1 << i))
                      : !!(val & (1 << (7 - i)));

        if (bit)
            sbi(PORTB, DATA_DIO);
        else
            cbi(PORTB, DATA_DIO);

        sbi(PORTD, CLK_DIO);
        cbi(PORTD, CLK_DIO);
    }
}

void writeNumberToSegment(uint8_t segment, uint8_t value) {
    cbi(PORTD, LATCH_DIO);
    shift(SEGMENT_MAP[value], MSBFIRST);
    shift(SEGMENT_SELECT[segment], MSBFIRST);
    sbi(PORTD, LATCH_DIO);
}

void writeNumber(int number) {
    if (number < 0 || number > 9999) return;

    writeNumberToSegment(0, number / 1000);
    writeNumberToSegment(1, (number / 100) % 10);
    writeNumberToSegment(2, (number / 10) % 10);
    writeNumberToSegment(3, number % 10);
}

void writeNumberAndWait(int number, int delay) {
    for (int i = 0; i < delay / 20; i++) {
        writeNumber(number);
        _delay_ms(20);
    }
}

void writeCharToSegment(uint8_t segment, char character) {
    uint8_t pattern = 0xFF;

    if (character >= '0' && character <= '9')
        pattern = SEGMENT_MAP[character - '0'];
    else if (character >= 'A' && character <= 'Z')
        pattern = ALPHABET_MAP[character - 'A'];
    else if (character >= 'a' && character <= 'z')
        pattern = ALPHABET_MAP[character - 'a'];
    else if (character == '?')
        pattern = 0xA3;
    else if (character == ' ')
        pattern = 0xFF;

    cbi(PORTD, LATCH_DIO);
    shift(pattern, MSBFIRST);
    shift(SEGMENT_SELECT[segment], MSBFIRST);
    sbi(PORTD, LATCH_DIO);
}

void writeCharWithDotToSegment(uint8_t segment, char character) {
    uint8_t pattern = 0xFF;

    if (character >= '0' && character <= '9')
        pattern = SEGMENT_MAP[character - '0'];
    else if (character >= 'A' && character <= 'Z')
        pattern = ALPHABET_MAP[character - 'A'];
    else if (character >= 'a' && character <= 'z')
        pattern = ALPHABET_MAP[character - 'a'];
    else if (character == '?')
        pattern = 0xA3;
    else if (character == ' ')
        pattern = 0xFF;

    pattern &= 0b01111111; // enable dot

    cbi(PORTD, LATCH_DIO);
    shift(pattern, MSBFIRST);
    shift(SEGMENT_SELECT[segment], MSBFIRST);
    sbi(PORTD, LATCH_DIO);
}

void writeDotToSegment(uint8_t segment) {
    cbi(PORTD, LATCH_DIO);
    shift(0b01111111, MSBFIRST); // Only dot ON
    shift(SEGMENT_SELECT[segment], MSBFIRST);
    sbi(PORTD, LATCH_DIO);
}

void writeString(char* str) {
    for (int i = 0; i < 4; i++) {
        writeCharToSegment(i, str[i]);
    }
}

void writeStringAndWait(char* str, int delay) {
    for (int i = 0; i < delay / 20; i++) {
        writeString(str);
        _delay_ms(20);
    }
}