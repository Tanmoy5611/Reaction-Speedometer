## 🕹️ Reaction Speedometer – Final Embedded Systems Project
**👤 Author: Tanmoy Das (0016604477 – ACS102A)**
## 🎓 Course: Infrastructure 2 – Embedded Programming
## 🏫 Institution: Karel de Grote University of Applied Sciences and Arts

## 📋 Project Overview
The Reaction Speedometer is a multi-level embedded game that tests a player’s reaction speed using:
- Button input
- Visual (LED, 7-segment dot)
- Auditory (Buzzer)
- Cognitive (Letter recognition & memorization) cues

It is designed and coded in C using PlatformIO on Arduino Uno.
After each level, the program calculates average reaction time and at the end estimates your reaction age.

**🎮 Game Structure & Levels**
- There are **7 Levels**, each with 10 tests. Each level introduces a new challenge or distraction.
- Each test shows `T00x` (e.g., T005) and then randomly waits 0.3–0.7s before showing the stimulus
- After signal, timer starts and waits for the correct button press
- Reaction time is displayed via serial
- After `10 tests`, shows `CNT?`
- Press button to continue to next level
- Wait 5s to end

## 📊 Reaction Age Estimation
- At the end of the game, the system calculates the final average reaction time (in microseconds) across all 7 levels.
This average is used to estimate a realistic “reaction age” based on the following scale:

If average < 10000 → Age: 18 years
If average < 15000 → Age: 20 years
If average < 17000 → Age: 25 years
If average < 19000 → Age: 30 years
If average < 21000 → Age: 35 years
If average < 23000 → Age: 42 years
If average < 25000 → Age: 48 years
If average < 28000 → Age: 50 years
If average < 32000 → Age: 55 years
If average < 40000 → Age: 60 years
If average < 45000 → Age: 65 years
If average < 50000 → Age: 70 years
If average < 55000 → Age: 75 years
Else (55000 or more) → Age: 80 years

- The final estimated age is shown on the 7-segment display as a value like 018Y, 042Y, 080Y, etc.
- This adds a fun and informative twist to the game, letting players reflect on how their brain’s reaction time compares to different age groups.


🧠 The final age is displayed on 7-segment as 042Y or similar.

## 🛠️ Hardware Setup

- Component          Pin / Port            Description
- 3 Push Buttons     A1, A2, A3       For input (Left, Center, Right)
- 3 LEDs             D2, D3, D4       Flash to indicate position (Level 3)
- Buzzer             D5               Beeps once/twice/thrice (Level 4)
- 7-Segment Display  Trainer board    Used for signals and messages

## 🧾 Software Features
- Written in modular C
- Interrupt-based input using Pin Change on A1/A2/A3
- Timer1 used for high-res time tracking
- Randomized delays for fairness
- USART Serial Output at 9600 baud
- All logic handled in main.c, helpers in lib/ folders

## 🗂️ Project Folder Structure

reaction_speedometer_final_august/
├── include/                     # Global headers (if used)
├── lib/                         # Custom driver libraries
│   ├── button/                  # Button detection + interrupts (S1–S3)
│   │   ├── button.c
│   │   └── button.h
│   ├── buzzer/                  # Buzzer beep logic (Level 4, Level 5)
│   │   ├── buzzer.c
│   │   └── buzzer.h
│   ├── display/                 # 7-segment display control (numbers, dots, chars)
│   │   ├── display.c
│   │   └── display.h
│   ├── distraction/             # Distraction patterns for Level 5
│   │   ├── distraction.c
│   │   └── distraction.h
│   ├── interrupts/              # Pin change interrupt handling
│   │   ├── interrupts.c
│   │   └── interrupts.h
│   ├── led/                     # LED signals (Left: D2, Center: D3, Right: D4)
│   │   ├── led.c
│   │   └── led.h
│   ├── seed/                    # Random seed generator using millis()
│   │   ├── seed.c
│   │   └── seed.h
│   ├── structs/                 # Struct definitions for storing game data
│   │   ├── structs.c
│   │   └── structs.h
│   ├── timer/                   # Timer1 setup + stopwatch calculation
│   │   ├── timer.c
│   │   └── timer.h
│   └── usart/                   # Serial communication
│       ├── usart.c
│       └── usart.h
├── src/
│   └── main.c                   # Central game loop logic + level handling
├── platformio.ini               # PlatformIO config (board = uno, monitor_speed = 9600)
├── README.md                    # Project report and user guide (this file)


## 🧪 Levels Description

There are **7 levels** in total. Each level has **10 tests**, and each test collects the player's reaction time based on different sensory challenges:

| Level | Name                      | Description |
|-------|---------------------------|-------------|
| **1** | Dot Location              | A dot appears on the 7-segment display corresponding to **Left**, **Center**, or **Right**. 
                                    Player must  press the correct button as quickly as possible. |
| **2** | Character Signal          | Displays `'L'`, `'C'`, or `'R'` on screen. React by pressing matching button. |
| **3** | LED Flash Reaction        | Flashes the LED corresponding to the correct button. Player must press matching button. |
| **4** | Directional Sound         | Buzzer sounds from one direction (Left, Center, Right). React using the correct button. |
| **5** | Character Signal + Distraction | Same as Level 2, but with **visual distractions** (blinking lights, noise). 
                                           Tests focus under stress. |
| **6** | Memory Sequence Challenge | Displays a **random 3-letter sequence** (e.g., `LCR`). Player must **memorize and enter** 
                                      correct button order. 3 attempts allowed. |
| **7** | Random Pattern Signal     | Displays either a **dot**, **LED blink**, or **letter signal**, randomly. 
                                     Player must detect and react correctly. |


## 🔁 Game Flow

1. Welcome message 
- `HI`
- `PRES`
- `LETS`
- `S2GO`
- **Melody Tune to Start the Ganme**
- **LED dot animation Twice**
2. Player scrolls between levels using S1/S3.
3. Press S2 to select level.
4. Ten rounds per level (`TEST_COUNT = 10`).
5. After finishing, player is shown a **continue prompt** (`CNT?`).
6. Final **summary** Shows `SUMM` of each level + **reaction age estimation** is shown at the end.
7. Data is sent to `JavaFX App` via JSerialComm:


## 📊 Summary + Reaction Age Logic

After all levels are played:
- Each level's **average reaction time** is shown on:
- 7-segment display (`L001`, `T123`)
- JavaFX app (Bar chart)
- Overall average is calculated.
- Based on total average, an **estimated reaction age** is displayed:
- `< 15000ms` → **Excellent** Shows `EXCL`
- `15000–22000ms` → **Good** Shows `GJOB`
- `22000–28000ms` → **Practice needed**  Shows `PRAC`
- `> 28000ms` → **Too slow**   Shows `SLOW`


## 📡 JavaFX Serial Visualization For Showing Graph

- Launch `ReactionLiveChartApp.java`
- Wait for `"BEGIN_STATS"` and `"END_STATS"` block
`BEGIN_STATS`
Level 1 avg: 1234 ms
Level 2 avg: 1100 ms
…
`END_STATS` 
- App auto-detects levels and updates a **Bar Chart** with average times per level
- Port name is configured in code (`/dev/tty.usbmodem111101`) → can be changed if needed.


## 🛠 Dependencies & Build

- AVR Toolchain (e.g., `avr-gcc`, `avrdude`)
- Java 17+ (for JavaFX)
- `jSerialComm` library (for USART communication)
- Connect Arduino via USB and flash compiled hex

## 🔧 Buttons Setup (AVR Pin Mapping)

| Button | Port Pin | Description |
|--------|----------|-------------|
| S1     | PB2      | Left        |
| S2     | PB3      | Center      |
| S3     | PB4      | Right       |

Interrupts are enabled for these pins to detect user input during all test scenarios.

## 🧠 Special Notes

- `LEVEL 6` is a **sequence memory test** that requires both recognition and input order.
- `LEVEL 7` randomly switches **display modes** (dot/LED/signal) to simulate distraction.
- Game estimates player age **based on average reaction time** using thresholds.
- Each level has **2 attempts**. Some allow up to **3 retries** (e.g., Level 6).
  **When the player is done**:
- Display shows `"BYE"`
- Console prints the full result
- JavaFX app stores visual results

**▶️ How to Run**
- Open in VS Code with PlatformIO extension
- Connect Arduino Uno board to USB
- Make sure port and board = uno is set in platformio.ini
- Click Upload
- Open Serial Monitor (9600 baud)
- Play the game! Press the correct buttons during each test.
- After each level, press button again when `CNT?` appears to continue.
- Final age result shown via USART and on `7-segment.`

## 🧠 Learning Outcomes
Through this project, I’ve practiced:
- Hardware interrupt programming
- Accurate timing with `Timer1`
- Random signal generation
- Button input with debouncing logic
- `J Serial communication` via USART
- Modular programming with self-made libraries
- Game logic design in `C`
- Cross-connecting hardware + software logic
- JavaFX data visualization (Bonus part via serial port)

**Projct Status**
- Game logic fully implemented (`7 Levels` **EXTRA - 2 Levels(6, 7)**)
- Buzzer, LED, Segment, Button logic complete
- Interrupt-based fast input
- Real-time age calculator
- JavaFX connection & graph works
- Tested on hardware

## 🧾 License & Credits

Made by Tanmoy Das (ACS 2024–25)  
Inspired by KdG Infrastructure 2 Term 4 Project  
Teacher: [Carlos da Cunha e Silva]  
All code written from scratch with modular libraries and Java integration.

**Final Note**
This was one of the most exciting projects of my 1st year! It helped me understand real-time systems, human interaction simulation, and full-stack embedded logic. Every level brought something new — from dot blinks to cognitive memory.
Thank you to the **Teachers**!
Proud to build this from scratch. **Har Har Mahadev 🔱**
– **Tanmoy Das**
Infrastructure 2 – Final Project – KdG