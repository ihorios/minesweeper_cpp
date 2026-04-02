# Minesweeper C++

A simple console-based Minesweeper game implemented in C++.

## Features

- **Dynamic Grid:** Default 8x8 grid (expandable via constants).
- **First-Click Safety:** The first cell you open is guaranteed not to be a mine.
- **Recursive Clearing:** Automatically opens adjacent empty cells when a cell with zero neighboring mines is clicked.
- **Flagging System:** Ability to mark potential mines with a 'P' flag.
- **Win/Loss Conditions:** Detects when all mines are flagged or when a mine is detonated.

## How to Play

1.  **Run the application.**
2.  **Enter coordinates:** Use the format `[Column Letter] [Row Number]` (e.g., `A 1`).
3.  **Choose Action:**
    -   `0`: Press (Open the cell).
    -   `1`: Check (Flag/Unflag the cell).
4.  **Symbols:**
    -   `.`: Unopened cell.
    -   `P`: Flagged cell.
    -   `*`: Border.
    -   `@`: Mine (revealed on loss).
    -   `0-8`: Number of adjacent mines.

## Implementation Details

The game is built using a primary `App` class that encapsulates the game state and logic:

- **Maps:** Uses two 2D arrays: `userMap` (what the player sees) and `minesMap` (the hidden layout).
- **Initialization:** `initUserMap()` and `initMinesMap()` set up the initial grid boundaries and placeholders.
- **Mine Generation:** `genMines()` uses `srand(time(NULL))` for randomness and ensures the starting coordinates are avoided.
- **Logic:**
    -   `stepPress()`: Handles the main interaction, triggering game over if a mine is hit or `empty()` for recursive clearing.
    -   `stepCheck()`: Tracks flagged mines to determine the win condition.
    -   `mineCount()`: Pre-calculates adjacent mine counts for every empty cell.

## Requirements

- C++ Compiler (e.g., MSVC, GCC, Clang)
- Standard Library (`iostream`, `iomanip`, `stdlib.h`, `time.h`)

## Building and Running

### Using Visual Studio
1. Open `Minesweeper.vcxproj`.
2. Build the solution (Ctrl+Shift+B).
3. Run (F5).

### Using CLI (e.g., g++)
```bash
g++ Minesweeper.cpp -o Minesweeper
./Minesweeper
```
