#ifndef USART_H
#define USART_H

#include <stdio.h>  // Required for FILE*

// Initialize USART0 at 9600 baud and redirect printf()
void initUSART(void);

// Low-level character send (used by printf)
int usart_putchar(char c, FILE *stream);

// ✅ Custom function to send full string via USART (used by JavaFX)
void usart_send_string(const char *str);

#endif