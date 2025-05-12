#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <led.h>

int main(void)
{
    initUSART(); // Start serial communication
    printf("Testing LED library functions...\n");

    enableLed(1); // Enable LED 1

    while (1)
    {
        printf("Turning LED 1 ON\n");
        lightUpLed(1);
        _delay_ms(1000);

        printf("Turning LED 1 OFF\n");
        lightDownLed(1);
        _delay_ms(1000);
    }

    return 0;
}