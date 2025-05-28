#include <avr/io.h>
#include <stdio.h>
#include "usart.h"

#define BAUD 9600                                 // Baud rate for serial communication
#define BRC ((F_CPU / 16 / BAUD) - 1)             // Formula to calculate UBRR value

// Create a FILE stream for printf output
FILE usart_output = FDEV_SETUP_STREAM(usart_putchar, NULL, _FDEV_SETUP_WRITE);

// Initialize USART0 for serial output (used with printf)
void initUSART(void) {
    // Set baud rate (UBRR0 = BRC)
    UBRR0H = (BRC >> 8);    // High byte
    UBRR0L = BRC;           // Low byte

    // Enable transmitter
    UCSR0B = (1 << TXEN0);

    // Set frame format: 8 data bits, 1 stop bit, no parity
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

    // Connect printf to USART stream
    stdout = &usart_output;
}

// Function to send a single character over serial (used internally by printf)
int usart_putchar(char c, FILE *stream) {
    // Wait until the transmit buffer is empty
    while (!(UCSR0A & (1 << UDRE0)));

    // Put character into buffer to send it
    UDR0 = c;
    return 0;
}