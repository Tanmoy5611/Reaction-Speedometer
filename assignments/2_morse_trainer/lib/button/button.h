#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>
#include <stdint.h>

void initAllButtons();
bool isButtonPressed(uint8_t pin);

#endif