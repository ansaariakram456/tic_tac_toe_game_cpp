# Tic-Tac-Toe (C++ Console Game)

A console-based Tic-Tac-Toe mini game built in C++, demonstrating core
programming concepts: loops, arrays, and conditional logic.

## Features

- 3x3 board stored as a 2D array, redrawn dynamically after every move
- Input validation (range checks + already-taken-cell checks)
- Win detection across all rows, columns, and both diagonals
- Draw detection
- Replay option with a running scoreboard
- Two versions included:
  - **`tic_tac_toe.cpp`** — two human players (X vs O)
  - **`tic_tac_toe_vs_computer.cpp`** — single player vs. a rule-based
    computer opponent (win > block > center > corner > any free cell)

## Tech Stack

- C++17, standard library only — no external dependencies

## Project Structure

```
tic-tac-toe/
├── tic_tac_toe.cpp                 # two-player version
├── tic_tac_toe_vs_computer.cpp     # single-player vs. computer
├── .gitignore
└── README.md
```

## Build & Run

Two-player version:
```bash
g++ -std=c++17 -o tictactoe tic_tac_toe.cpp
./tictactoe
```

Vs. computer version:
```bash
g++ -std=c++17 -o tictactoe_vs_computer tic_tac_toe_vs_computer.cpp
./tictactoe_vs_computer
```

On Windows (MinGW), append `.exe` to the output name and drop the `./`
when running.

## How to Play

Enter a number 1-9 to place your mark on the corresponding cell:

```
  1 | 2 | 3
 ---+---+---
  4 | 5 | 6
 ---+---+---
  7 | 8 | 9
```

First to align three marks in a row, column, or diagonal wins. If all
nine cells fill up with no winner, the game ends in a draw.

## Design Overview

- `initBoard` — fills the board with placeholder digits 1-9
- `displayBoard` — renders the board after every move
- `checkWin` — scans rows, columns, and diagonals for three matching symbols
- `isBoardFull` — detects a draw
- `getMove` / `getHumanMove` — validates and applies player input
- `getComputerMove` / `findWinningMove` (vs-computer version) — implements
  the rule-based AI opponent

## Possible Extensions

- Unbeatable AI using the minimax algorithm
- Adjustable board size (4x4, 5x5, ...)
- Colored terminal output
- GUI version (SFML / Qt)
