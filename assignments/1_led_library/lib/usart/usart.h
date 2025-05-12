#ifndef USART_H
#define USART_H

#include <stdio.h>  

void initUSART(void);
int usart_putchar(char c, FILE *stream);

#endif