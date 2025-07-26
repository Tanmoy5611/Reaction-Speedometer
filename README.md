## Introduction
This portfolio contains the collection of all my work during the Infrastructure 2 course (ACS102A). Throughout the semester, I have completed various assignments, exercises, and a final embedded systems project using Arduino Uno. The portfolio showcases the progression of my skills in embedded C programming, using timers, interrupts, ADCs, and creating reusable libraries for modular development.

All the work is structured and submitted via GitLab, following the official course instructions. Below is a complete overview of what I have worked on and achieved during this term.

## GitLab Repository Structure
- **assignments/**  
  Contains weekly assignment projects such as LED Library, Morse Trainer, Simon Says, Nim Game, Lunar Lander, and others.
- **exercises/**  
  Small exercises based on C programming and embedded systems like LED blinking, potentiometer readings, display exercises, etc.
- **libraries/**  
  Reusable C libraries I created (LED, Button, Buzzer, USART) to modularize common hardware interactions.
- **final_project/**  
  My final project submission: Reaction Speedometer game that includes level selection, timers, interrupts, LEDs, buzzer distractions, and result display.
- **play_ground/**  
  Folder for testing and experimenting with different codes during practice.

## Assignments Completed
1. **1_led_library**  
   Created a basic LED library for controlling LEDs.

2. **2_morse_trainer**  
   Developed a Morse Code trainer using a button for input and LED for signaling.

4. **4_nim**  
   Implemented the classic Nim matchstick game between user and Arduino.

5. **5_lunar_lander**  
   Simulated a lunar landing game with manual fuel control and LED feedback using potentiometer input.

## Exercises Completed
1. **exercise1_11_led_library**  
   Built and modularized a reusable LED control library.

2. **exercise1_12_dimmed_leds**  
   Used PWM to dim LEDs, creating fade-in and fade-out effects.

3. **exercise1_13_led_chaos**  
   Random LED blinking patterns using random number generation (rand from stdlib.h).

4. **exercise1_14_basic_c**  
   Completed a full set of basic C exercises focusing on arrays, loops, functions, randomization, and LED control.

5. **exercise2_72_pointers_practice**  
   Practiced pointer manipulation and memory handling using arrays and strings in C.

6. **exercise2_74_combine_leds_buttons**  
   Combined LEDs and buttons with external interrupts to control flashing behavior.

7. **exercise3_51_scrolling_numbers**  
   Built a scrolling display that continuously shows changing numbers on a 7-segment LED.

8. **exercise3_52_alphabet_display**  
   Expanded the display library to support displaying alphabet letters using segment mapping.

9. **exercise3_53_potentiometer_display**  
   Practiced reading values from a potentiometer using ADC and displaying the results. Also experimented with ADC readings from buttons.

10. **exercise4_6_1_arduino_synthesizer**  
    Built a basic synthesizer that plays tones based on potentiometer input and displays the frequency.

11. **exercise4.6.2_wolfgang_arduino_mozard**
   Programmed an Arduino to play a Mozart melody using buzzer output with random timing seeded by a push button.    

## Libraries Created
1. **Button Library**  
   Provides easy setup and use of button interrupts with enableButtonInterrupt and enableAllButtonInterrupts functions.

2. **Buzzer Library**  
   Developed reusable functions to enable, disable, and play tones with specific frequencies and durations.

3. **USART Library**  
   Set up basic USART communication (serial communication) with initialization and send/receive functions.

4. **LED Library**  
   Modular LED control library allowing easy LED ON/OFF and blinking functionalities.

## My Final Project — Reaction Speedometer
For the final embedded systems project, I built a **Reaction Speedometer** game.
The Reaction Speedometer is a multi-level embedded game developed using C and PlatformIO for Arduino Uno.
It tests human reaction time across 7 challenging levels, incorporating visual, auditory, and cognitive distractions. 
Players respond to randomized signals via buttons, and the system tracks and calculates precise reaction times using Timer1 with interrupt-based input.
At the end, it estimates a “reaction age” based on the average response time. 
Final results are displayed both on the 7-segment display (e.g., 042Y) and visually through a JavaFX app using serial communication.


### Main Features:
•	7-Level Game Design: Includes dot position, letter recognition, LED flash, buzzer sound, and memory sequences.
	•	Accurate Timing: Hardware-based stopwatch using Timer1 with microsecond precision.
	•	Modular Architecture: Custom C libraries for buzzer, LED, timer, button, display, USART, and random seeding.
	•	Interrupt-Driven Input: Pin Change Interrupts for real-time response tracking.
	•	Reaction Age Estimation: Maps final average time to an age scale (18–80 years).
	•	JavaFX Integration: Displays level-wise reaction time in a bar chart via serial input.

- Level Selection: Seven levels with increasing difficulty and distractions.
- Timer Measurement: Used hardware timers to accurately measure human reaction time.
- Interrupt Handling: Buttons connected with external interrupts to start/stop reaction tests.
- Display Output: 7-segment LED display shows test number, level, and final reaction time.
- Distractions: Higher levels included LED flashes and buzzer sounds to simulate real-world distractions.
- Serial Monitor: Full serial output with detailed results.
- Memory Handling: Used dynamic memory (malloc/free) to store and calculate averages.
- Modular Code: Reused self-created libraries for buttons, display, buzzer, and USART.

Technologies Used:
	•	AVR C (PlatformIO)
	•	Arduino Uno
	•	JSerialComm (JavaFX BarChart)
	•	Hardware: Buttons, 7-segment display, LEDs, buzzer

This project demonstrates complete embedded system design — from hardware input handling to real-time feedback and external data visualization. 

An Arduino Uno-based game that tests reaction speed using LED, buzzer, button input, and 7-segment display. Written in modular C with serial output to a JavaFX app for visual analysis.

## Game Flow
	•	7 levels, 10 tests per level
	•	Visual, audio, and memory-based challenges
	•	Reaction time shown after each test
	•	Final reaction age shown on 7-segment (e.g., 042Y)
	•	Data sent to JavaFX bar chart

## Features
	•	Timer1 for microsecond precision
	•	Interrupt-based input (A1–A3)
	•	Randomized signals
	•	Modular C structure (lib/)
	•	JavaFX visualization via serial

## Components
	•	Buttons: A1–A3
	•	LEDs: D2–D4
	•	Buzzer: D5
	•	Display: Trainer 7-segment

## Run Instructions
	•	Open with PlatformIO
	•	Flash to Arduino Uno
	•	Use serial monitor (9600 baud)
	•	Play → View results → See age estimation

## Skills and Knowledge Gained
- Programming embedded C for AVR microcontrollers (Arduino).
- Configuring and using:
  - Timers
  - ADC (Analog-to-Digital Converter)
  - Interrupts (External, Timer)
- Building modular and reusable C libraries.
- Structuring real-world embedded projects.
- Display control (7-segment LED displays).
- Serial communication via USART.
- Debugging and testing hardware with PlatformIO and Git.
- Efficient use of Git and GitLab for code versioning and project management.

---

## GitLab Portfolio Repository
**GitLab Repository Link:**  
https://gitlab.com/kdg-ti/infrastructure2/2024-2025/acs102/tanmoy-das

---

## Declaration
I hereby declare that this portfolio is my own work and represents my individual learning and practice throughout the Infrastructure 2 course. All exercises and projects were done following the guidelines provided by the course instructors.

---

**Author:** Tanmoy Das  
**Course:** ACS-102A  
**Student ID:** 0166044-77