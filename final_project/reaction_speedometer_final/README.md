# Reaction Speedometer – Final Embedded Systems Project

##  Author: Tanmoy Das  **(0016604477-ACS102A)**
##  Course: Infrastructure 2 – Embedded Programming  
##  Institution: Karel de Grote University of Applied Sciences and Arts  


##  Project Overview

The **Reaction Speedometer** is an embedded project built for the final Infrastructure 2 course assessment.  
It measures human **reaction time** using button input, LED/Buzzer signals, and a 7-segment display.

The goal is to:
- Test how fast the user responds to different stimuli
- Show reaction time after each test
- Estimate the user’s "reaction age" based on their average timing
- Simulate real-world distractions at higher levels


## 🎮 How It Works

The game runs in **up to 5 levels**, each with **10 reaction tests**.

### Per Level:
1. The display shows the level number (e.g., `LVL1`)
2. For each test:
   - It shows the test number (e.g., `T003`)
   - Waits 1–3 seconds
   - Shows a signal (LED, buzzer, or both depending on level)
   - Starts timer
   - Waits for the user to **press button S1 (A1)** to stop timer
   - Displays the reaction time on Serial Monitor

3. After completing 10 tests, it shows `CNT?`  
   - If the user **presses the button**, the next level starts  
   - If the user **does nothing for 5 seconds**, the game ends


## 💡 Level-Based Signals

| Level | Signal Type             |
|-------|--------------------------|
| 1–2   | No signal (just test)    |
| 3     | LED flash (D6)           |
| 4     | Buzzer (D7)              |
| 5     | Random distraction (LED/Buzzer/Both) |


## 📊 Final Result

After playing, the program:
- Calculates the average reaction time per level
- Calculates total average
- Converts this into a **realistic reaction age**:

| Avg Time (ms)     | Estimated Age |
|-------------------|----------------|
| < 300             | 5 Yr           |
| 300–499           | 10 Yr          |
| 500–799           | 15 Yr          |
| 800–1199          | 25 Yr          |
| 1200–1999         | 35 Yr          |
| 2000–2999         | 45 Yr          |
| ≥ 3000            | 60 Yr          |

It then shows your age as `042Y` on the 7-segment display.


## 💻 Hardware Setup

| Component        | Pin          |
|------------------|--------------|
| 7-Segment Display| Already connected (trainer board)  
| S1 Button        | A1 (PC1) – used for reaction input  
| LED              | D6 (PD6)  
| Buzzer           | D7 (PD7)  



##  Software Details

- **Language:** ANSI C (AVR-GCC)
- **Platform:** PlatformIO
- **Board:** Arduino Uno
- **Framework:** Arduino
- **Interrupts:** Pin Change Interrupt on A1 (PC1) for S1 button
- **Timer:** Timer1 (16-bit), prescaler 8, 0.5µs tick resolution
- **Serial Output:** via `printf()` at 9600 baud


## ▶️ How to Run

1. Open the project folder in **VS Code with PlatformIO**
2. Connect your Arduino Uno
3. Make sure `platformio.ini` is set for `board = uno`
4. Click **Upload** → wait for successful build
5. Open **Monitor** (9600 baud) to view test results
6. **Press S1 (A1)** during each test to record reaction time
7. After `CNT?`, press again to go to the next level or wait to finish


## ✅ Key Features

-  Real reaction time with **interrupt-based input**
-  LED and Buzzer signals for stimulus/distraction
-  Fully dynamic: you can stop after any level
-  Reaction age calculated based on real-world benchmarks
-  Clean modular code (usart, timer, display, structs, interrupts)
-  Fully meets all university project requirements

---

## 📁 Project Structure
reaction_speedometer_final/
├── src/
│   └── main.c
├── lib/
│   ├── display/
│   ├── timer/
│   ├── usart/
│   ├── structs/
│   └── interrupts/
├── platformio.ini
└── README.md


## Status

**Project Fully Complete**  
**Tested on real hardware**  
**Ready to submit and present**


## 🧑‍🎓 Thank You!

This project helped me understand:
- Interrupt-driven programming
- Timer-based measurements
- Signal-response games
- Memory management with structs

Built with effort, test, and a lot of learning
Tanmoy Das **(ACS102A)** – Infrastructure 2 – Final 1st Year Project