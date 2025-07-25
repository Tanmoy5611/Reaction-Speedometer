#include <avr/io.h>
#include <stdio.h>
#include "usart.h"

// Set baud rate to 9600
#define BAUD 9600
#define BRC ((F_CPU / 16 / BAUD) - 1)

// FILE stream to redirect printf() to USART
FILE usart_output = FDEV_SETUP_STREAM(usart_putchar, NULL, _FDEV_SETUP_WRITE);

void initUSART(void) {
    // Set baud rate
    UBRR0H = (BRC >> 8);
    UBRR0L = BRC;

    // Enable transmitter
    UCSR0B = (1 << TXEN0);

    // 8 data bits, 1 stop bit
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

    // Redirect printf output to USART
    stdout = &usart_output;
}

int usart_putchar(char c, FILE *stream) {
    while (!(UCSR0A & (1 << UDRE0)));  // Wait until buffer is empty
    UDR0 = c;                          // Send character
    return 0;
}

// ✅ Helper to send full strings directly (for JavaFX)
void usart_send_string(const char *str) {
    while (*str) {
        usart_putchar(*str++, NULL);
    }
}