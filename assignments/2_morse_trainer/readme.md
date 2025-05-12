# Morse Trainer – Week 2.1 Project

##  Project Goal
Build a Morse code trainer using ANSI-C with PlatformIO. The trainer flashes Morse code using LEDs and allows the user to guess the correct letter using buttons.



##  Key Concepts Applied
- Digital input via buttons (with pull-up)
- LED control using bit manipulation
- Serial communication using USART and `printf()`
- Macros, pointers, and call-by-reference
- Random letter generation and string comparison
- C arrays and functions
- Basic ISR-ready structure


##  How It Works

1. Shows countdown using LEDs (4 → 0)
2. Flashes a random Morse letter using LED (dot/dash = short/long)
3. Displays 3 answer choices on Serial Monitor
4. User presses button 1, 2, or 3 to select answer
5. Score is updated and shown
6. After 5 rounds, a Knight Rider–style LED dance plays

## Controls
- Button 1 = Answer A (PC1)
- Button 2 = Answer B (PC2)
- Button 3 = Answer C (PC3)


##  Future Improvements
- Add interrupts for button reading
- Add timer to limit answer time
- Use 7-segment display to show score visually


## Status
Completed and tested with PlatformIO and Arduino Uno.  
Pushed to GitLab with step-by-step commits.



## Author
Tanmoy Das  
ACS – KdG  
Week 2.1 Embedded C Project