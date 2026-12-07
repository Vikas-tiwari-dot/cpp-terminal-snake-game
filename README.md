# Console Snake — Vikas Tiwari

A polished terminal-based Snake game built with **C++11** and **ncurses**. This edition keeps the original project's classic Snake gameplay while removing the unavailable third-party audio submodule, fixing build and gameplay issues, and adding a cleaner interface with a persistent high-score table.

<p align="center">
  <strong>Developer: Vikas Tiwari</strong><br>
  <a href="https://github.com/Vikas-tiwari-dot">GitHub Profile</a> ·
  <a href="https://linkedin.com/in/vikas-tiwari-4226a03a4">LinkedIn</a>
</p>

## Features

- Classic Snake gameplay in the terminal
- Arrow keys or `W`, `A`, `S`, `D` controls
- Score increases whenever the snake eats food
- Speed increases every five points
- Pause with `P`; quit the current game with `Q`
- Game-over menu with Play Again and Quit
- Persistent top-five leaderboard saved in `record.dat`
- Safe food placement (food never spawns on the snake)
- No external audio player or Git submodules required
- CMake-based build for macOS and Linux

## Preview

The `demo/` directory contains the original project's demo media. The current edition has a refreshed terminal interface and controls.

## Requirements

- C++ compiler with C++11 support
- CMake 3.13 or newer
- ncurses development headers and library

### macOS

Install the dependencies with Homebrew:

```bash
brew install cmake ncurses
```

### Ubuntu / Debian

```bash
sudo apt update
sudo apt install build-essential cmake libncurses-dev
```

## Build and run

### Recommended: one command

From the project directory:

```bash
./run.sh
```

The script configures the project, builds it, and launches the game. On macOS it also checks the Homebrew ncurses location.

If macOS blocks the script because of its executable permission, run:

```bash
chmod +x run.sh
./run.sh
```

### Manual build

```bash
cmake -S . -B build
cmake --build build --parallel
./build/snake
```

Run the included Snake logic tests after building:

```bash
ctest --test-dir build --output-on-failure
```

If CMake cannot locate Homebrew's ncurses on an Apple Silicon Mac:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix ncurses)"
cmake --build build --parallel
./build/snake
```

### Optional: Docker

```bash
docker build -f docker/snake.Dockerfile -t vikas-console-snake .
docker run --rm -it vikas-console-snake
```

## Controls

| Key | Action |
|---|---|
| `W` / `↑` | Move up |
| `S` / `↓` | Move down |
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `P` | Pause / resume |
| `Q` | Quit the current game |
| `Enter` / `Space` | Confirm a game-over menu selection |

Use a terminal window at least **55 columns wide and 24 rows high**.

## High scores

The top five scores are stored in `record.dat` in the directory from which the game is launched. The file is created automatically. It is ignored by Git and can be deleted to reset the leaderboard.

## Project structure

```text
Console-Snake/
├── CMakeLists.txt
├── run.sh
├── README.md
├── LICENSE.md
├── demo/
│   ├── console_snake_demo.gif
│   ├── console_snake_demo.mp4
│   └── mp42gif.sh
├── src/
│   ├── game.cpp
│   ├── game.h
│   ├── main.cpp
│   ├── snake.cpp
│   └── snake.h
└── tests/
    └── snake_tests.cpp
```

## Technical notes

- The project uses only the C++ standard library and ncurses at runtime.
- The former `Console-Player` submodule and audio playback dependency have been removed. This avoids the original ZIP-download failure caused by a missing Git submodule.
- The game is built as a single executable named `snake`.
- The leaderboard uses a simple text file so scores remain readable and portable.

## Credits and license

This project is an enhanced and customized edition based on **Console Snake by Lei Mao**. The original project and its demo assets are credited to their respective author.

Original repository: https://github.com/leimao/Console-Snake

The original `LICENSE.md` is retained in this distribution. Please review it before redistributing modified copies.
