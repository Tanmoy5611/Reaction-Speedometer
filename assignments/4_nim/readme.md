# Week Project: Nim Game vs Arduino

## Goal:
This project is a digital version of the classic Nim game, where you play against the Arduino using buttons, a 7-segment display, and internal game logic. The project implements concepts from Week 1–4 including button handling, ADC input, timers, struct usage, dynamic memory, and serial output.


## Game Rules:
- Start with 21 matches.
- Take turns removing 1 to 3 matches.
- Whoever takes the **last match loses**.

##  Hardware Interface:
- **Leftmost digit**: Number of matches to remove (1–maxTake)
- **2nd digit**: 'P' (your turn) or 'C' (computer’s turn)
- **Rightmost two digits**: Total remaining matches (01–99)


##  Implementation Features:
- `struct NimGame` holds match history, move count, settings
-  Uses `malloc()` to dynamically store data on the heap
-  All game logic handled using custom libraries
-  ADC input used for seeding random generator
-  Computer strategy:

  (availableMatches - 1) % (maxTake + 1)