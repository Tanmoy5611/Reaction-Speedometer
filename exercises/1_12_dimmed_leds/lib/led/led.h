#ifndef LED_H
#define LED_H

#include <avr/io.h>

// ======== Basic LED Setup ==========

// Set a specific LED pin as output (PC0–PC3)
void enableOneLed(int led);

// Set multiple LEDs as output using bitmask (e.g., 0b00001101)
void enableMultipleLeds(uint8_t leds);

// Set all PC0–PC3 pins as outputs
void enableAllLeds(void);

// ======== LED ON Functions ==========

// Light up one specific LED
void lightUpOneLed(int led);

// Light up multiple LEDs using bitmask
void lightUpMultipleLeds(uint8_t leds);

// Turn ON all LEDs
void lightUpAllLeds(void);

// ======== LED OFF Functions ==========

// Turn off one specific LED
void lightDownOneLed(int led);

// Turn off multiple LEDs using bitmask
void lightDownMultipleLeds(uint8_t leds);

// Turn OFF all LEDs
void lightDownAllLeds(void);

// Toggle one LED
void lightToggleOneLed(int led);

// ======== PWM / Fading ==========

// Dim an LED to a % brightness for a duration (manual PWM)
void dimLed(int led, int percentage, int duration);

// Gradually fade in the LED over a duration
void fadeInLed(int led, int duration);

// Gradually fade out the LED over a duration
void fadeOutLed(int led, int duration);

#endif