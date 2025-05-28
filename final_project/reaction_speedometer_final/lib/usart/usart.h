#ifndef USART_H
#define USART_H

#include <stdio.h>  // Required for FILE stream support

// USART Function Prototypes

// Initialize USART0 with baud rate 9600 and connect printf output
void initUSART(void);

// Function used internally by printf to send one character over serial
int usart_putchar(char c, FILE *stream);

#endif