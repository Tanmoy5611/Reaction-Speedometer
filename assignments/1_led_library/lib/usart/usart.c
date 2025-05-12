#include <avr/io.h>
#include <stdio.h>

#define BAUD 9600
#define MYUBRR (F_CPU / 16 / BAUD - 1)

// Declare the putchar function prototype for FILE stream
int usart_putchar(char c, FILE *stream);

// Create the stream object
static FILE usart_stream = FDEV_SETUP_STREAM(usart_putchar, NULL, _FDEV_SETUP_WRITE);

// Initialize USART
void initUSART(void) {
    UBRR0H = (unsigned char)(MYUBRR >> 8);
    UBRR0L = (unsigned char)(MYUBRR);
    UCSR0B = (1 << TXEN0); // Enable transmitter
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // 8-bit data
    stdout = &usart_stream; // Redirect printf to USART
}

// Put character on serial
int usart_putchar(char c, FILE *stream) {
    if (c == '\n') {
        usart_putchar('\r', stream);
    }
    while (!(UCSR0A & (1 << UDRE0))); // Wait until buffer is empty
    UDR0 = c;
    return 0;
}