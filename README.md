# Reversi 20×20

A C++17 implementation of Reversi on a 400-cell board, developed as a bachelor's degree software project. It includes a terminal interface, a computer opponent based on minimax with alpha–beta pruning, and decision-time measurements for different search depths.

## Features

- 20×20 board, legal move detection and disc flipping in all eight directions.
- Local two-player play and human-versus-computer play.
- Automatic turn passing and end-of-game detection.
- Depth-limited minimax with alpha–beta pruning and positional evaluation (corners: 50, other edge cells: 5, interior: 1).
- Computer-versus-computer benchmark mode with CSV output for search depth, occupied cells and decision time.

The original academic contribution is the game implementation and the search/measurement experiment. This portfolio edition preserves the original identifiers and Polish terminal interface, adds a portable CMake build and automated checks, and makes a small file-logging portability fix. It does not claim optimal play or measured speedups from pruning.

## Build and run

Requirements: a C++17 compiler (MSVC, GCC or Clang) and CMake 3.20+. No third-party libraries are required.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Run `build/Release/reversi.exe` with a Windows Visual Studio generator, `build/reversi.exe` with MinGW, or `./build/reversi` on a Unix-like system. Run from a writable working directory; the application generates local logs and may overwrite its own `pomiary_czasu.csv` when benchmarking.

At the first prompt, enter `kontynuuj` to skip the Polish rules or `tak` to display them. Menu options:

| Input | Meaning |
| --- | --- |
| `1` | Two human players |
| `2` | Human versus minimax AI (default search depth 3) |
| `3` | Exit |
| `4` | Run computer-versus-computer benchmarks for depths 1 through the requested maximum |

Choose `bialy` (white) or `czerwony` (red/black). A move uses a column `a`–`t` and row `1`–`20`, for example `i 10`. Use a short non-personal nickname for demos; the program writes local player logs. The board uses ANSI escape sequences for red discs.

Start benchmarking with depth 1. Larger search depths can become expensive on the expanded board. Each benchmark runs a complete game for each depth, unless interrupted. The depth parameter is the remaining recursive depth after a candidate root move.

## Source layout

| Files | Responsibility |
| --- | --- |
| `src/Main.cpp` | Menu, player creation and benchmark orchestration |
| `src/plansza.*` | Board representation, move checking and disc flipping |
| `src/gra.*` | Game loop, legal move availability, turn passing and outcome |
| `src/Gracz.*`, `src/czlowiek.*` | Player abstraction and human input |
| `src/PC.*` | AI opponent, positional evaluation and minimax |
| `src/zapis_do_pliku.*` | Local log and measurement file output |
| `tests/` | Regression checks for board rules, passing, terminal positions and AI decisions |
| `benchmarks/` | Anonymized historical measurement snapshots and methodology notes |

## Evaluation and limitations

The portfolio build was verified in Release configuration on Windows with GCC 15.2 (MinGW) and MSVC 19.51: both builds and their CTest suites passed. A complete depth-1 AI-versus-AI game generated 396 fresh measurement rows in a separate validation directory. The MSVC build reported five narrowing-conversion warnings in legacy move-coordinate expressions; these are left visible to preserve the original algorithm implementation. Other toolchains have not been tested.

The historical measurements were collected before the final source packaging. They are descriptive records of an academic experiment, not a reproducible cross-machine comparison. See [benchmark notes](benchmarks/README.md) for what is known about their provenance and units.

The legacy implementation uses strings for board cells and copies the board at recursive search nodes. It does not implement a transposition table, move ordering or parallel search. The terminal evaluator uses positional weights rather than an explicit win/loss utility; the interface expects interactive input and does not provide polished EOF handling. Tests cover selected behaviors, not exhaustive game-state correctness or high-depth performance.

## Distribution

The underlying academic source was supplied without an explicit software license. This portfolio edition is provided for review and does not assign a new license or grant additional redistribution rights. The thesis document, personal files, IDE-specific configuration, binaries and raw player logs are excluded.
