# Tetris

A terminal-based Tetris game written in C++17. The game uses `ncurses` for terminal graphics, includes scoring and level progression, displays the next tetromino, tracks piece statistics, and stores highscores in a CSV file.

## Features

* Classic 10 × 20 Tetris grid
* Seven tetromino shapes: `I`, `J`, `L`, `S`, `Z`, `T`, and `O`
* Left and right rotation support
* Soft drop and hard drop controls
* Score calculation based on cleared lines and current level
* Automatic level progression after cleared lines
* Next-piece preview
* Piece statistics display
* Top-3 leaderboard loaded from `highscore.csv`
* Unit tests with GoogleTest
* Makefile-based build system

## Requirements

This project is intended to run in a Unix-like terminal environment.

You need:

* C++17 compiler
* `clang++-14` or another compatible C++17 compiler
* `make`
* `ncurses`
* GoogleTest, for running the tests
* `clang-format-14`, for style checking and formatting

On Ubuntu/Debian-based systems, the dependencies can usually be installed with:

```bash
sudo apt update
sudo apt install clang-14 clang-format-14 make libncurses-dev libgtest-dev
```

If your system does not provide `clang++-14`, either install it or edit the `CXX` variable in the `Makefile`.

## Build

Compile the game and the test binary with:

```bash
make compile
```

This creates:

* `TetrisMain` — the playable game
* `TetrisTest` — the test executable

To build everything, check formatting, and run tests:

```bash
make all
```

## Run the game

Start the game with the default settings:

```bash
./TetrisMain
```

You can also choose a starting level and custom rotation keys:

```bash
./TetrisMain <level> <left-rotation-key> <right-rotation-key>
```

Example:

```bash
./TetrisMain 1 a s
```

This starts the game at level `1`, uses `a` for left rotation, and `s` for right rotation.

## Controls

| Action       | Key              |
| ------------ | ---------------- |
| Move left    | Left arrow       |
| Move right   | Right arrow      |
| Soft drop    | Down arrow       |
| Hard drop    | Space            |
| Rotate left  | Configurable key |
| Rotate right | Configurable key |

The selected rotation keys are shown in the terminal when the game starts.

## Highscores

The game stores scores in:

```text
highscore.csv
```

Each finished game appends the player name and score to this file. When the game starts, it reads the file and displays the top three scores on the leaderboard.

If the file does not exist yet, the game may print a file-opening message on the first run. It will still create or update the file after a game finishes.

## Run tests

Run the unit tests with:

```bash
make test
```

The tests cover core game logic such as:

* Tetromino rotation
* Tetromino spawning
* Border collision
* Bottom collision
* Full-line detection and deletion
* Hard drop behavior
* Roof/game-over detection
* Score and level updates
* Random tetromino generation

## Formatting

Check formatting with:

```bash
make checkstyle
```

Automatically format the source files with:

```bash
make format
```

## Clean build files

Remove generated binaries and object files with:

```bash
make clean
```

## Project structure

```text
.
├── Game.cpp              # Game state, scoring, level logic, and main updates
├── Game.h
├── GameGrid.cpp          # Grid logic, drawing, collisions, line deletion
├── GameGrid.h
├── TerminalManager.cpp   # ncurses-based terminal drawing and input handling
├── TerminalManager.h
├── Tetromino.cpp         # Tetromino rotation logic
├── Tetromino.h           # Tetromino definitions and shapes
├── TetrisMain.cpp        # Program entry point and highscore handling
├── TetrisTest.cpp        # GoogleTest unit tests
├── Makefile              # Build, test, formatting, and cleanup commands
└── README.md
```

## Notes

* The terminal must support enough colors for the game display. If the game reports a color-related terminal error, try running:

```bash
export TERM=xterm-256color
```

* The game uses `ncurses`, so it should be run directly inside a terminal, not inside an output panel that does not support interactive keyboard input.
