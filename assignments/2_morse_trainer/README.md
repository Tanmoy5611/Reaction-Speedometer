# Morse Trainer Project (Week 2.1)

## Description:
A game to learn Morse code. Arduino flashes a Morse letter, and user selects the correct option using buttons.

## Features:
- LED countdown (4 to 0)
- Morse letter blinking (dot/dash)
- 3 answer options on serial
- Button input via polling
- Score tracking over 5 rounds
- LED celebration if successful

## Components Used:
- Buttons: PC1, PC2, PC3
- LEDs: PB2–PB5
- USART: Serial via printf()

## Libraries:
- usart
- led
- button
- morse