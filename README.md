# Giorgix Chess Engine

Giorgix is a chess engine written from scratch in modern C++ (C++23), focused on game-tree search, algorithmic efficiency, software design, and performance optimization.

Originally developed in 2011, the project was revisited in 2026 to modernize the codebase, improve search heuristics, and optimize engine performance.

Giorgix can be played directly in a terminal or integrated with graphical chess interfaces such as XBoard and WinBoard through the Chess Engine Communication Protocol (CECP).

## Giorgix in Action

![Giorgix Chess Engine](docs/images/giorgix.png)

*Giorgix running through XBoard, displaying real-time search diagnostics, principal variations, transposition table statistics, and performance metrics.*

## Features

-   Interactive command-line interface.
-   XBoard/WinBoard protocol support (CECP).
-   Principal variation reporting and search statistics.
-   FEN position support.
-   Dedicated debugging, profiling, and position-testing utilities.

## Algorithms and techniques

### Search

-   Minimax search with alpha-beta pruning.
-   Iterative deepening.
-   Quiescence search.
-   Null-move pruning.
-   Transposition tables.
-   Principal variation tracking.

### Move ordering and evaluation

-   History heuristic.
-   Capture prioritization.
-   Least valuable attacker tracking.
-   Material-based evaluation.
-   Piece-square tables.
-   Attack and defense tracking.

### Performance optimization

-   Zobrist hashing for efficient position identification.
-   Make/unmake move mechanism to avoid expensive game-state copies during recursive search.
-   Partial move generation to reduce redundant calculations.
-   Cached attack information.
-   Efficient game-state restoration during search.
-   Performance profiling and bottleneck analysis.

## Technologies

-   C++23 and the C++ Standard Library (STL).
-   Object-oriented design, RAII, and smart pointers.
-   GCC (G++).
-	GNU Make.
-   Linux.
-   Chess Engine Communication Protocol (CECP).
-	XBoard / WinBoard (optional graphical interfaces).

## Performance & Validation
### Move Generation Correctness
Giorgix uses Perft (Performance Test) to validate the correctness of its move-generation implementation by recursively enumerating legal move paths and comparing the resulting node counts against established reference values.

These tests help verify move legality, castling, en passant, pawn promotion, check evasion, and board state consistency during move execution and reversal.

#### Standard Starting Position

**FEN:** `rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |             20 |           20 |       0.398 |        50.25 | PASS |
|     2 |            400 |          400 |       1.034 |       386.85 | PASS |
|     3 |          8,902 |        8,902 |      23.708 |       375.49 | PASS |
|     4 |        197,281 |      197,281 |     455.188 |       433.40 | PASS |
|     5 |      4,865,609 |    4,865,609 |  13,689.142 |       355.44 | PASS |

#### Kiwipete Position

**FEN:** `r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |             48 |           48 |       0.406 |       118.23 | PASS |
|     2 |          2,039 |        2,039 |       8.493 |       240.08 | PASS |
|     3 |         97,862 |       97,862 |     384.525 |       254.50 | PASS |
|     4 |      4,085,603 |    4,085,603 |  15,086.890 |       270.80 | PASS |
|     5 |    193,690,890 |  193,690,890 | 803,057.390 |       241.19 | PASS |

#### Rook and Pawn Endgame Position

**FEN:** `8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |             14 |           14 |       0.090 |       155.56 | PASS |
|     2 |            191 |          191 |       0.665 |       287.22 | PASS |
|     3 |          2,812 |        2,812 |       5.971 |       470.94 | PASS |
|     4 |         43,238 |       43,238 |      97.305 |       444.36 | PASS |
|     5 |        674,624 |      674,624 |   1,325.308 |       509.03 | PASS |

#### Promotions and Check Evasions Position

**FEN:** `r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |              6 |            6 |       0.089 |        67.42 | PASS |
|     2 |            264 |          264 |       1.459 |       180.95 | PASS |
|     3 |          9,467 |        9,467 |      35.314 |       268.08 | PASS |
|     4 |        422,333 |      422,333 |   1,473.743 |       286.57 | PASS |
|     5 |     15,833,292 |   15,833,292 |  57,578.635 |       274.99 | PASS |

#### Promotions and Check Evasions Mirrored Position

**FEN:** `r2q1rk1/pP1p2pp/Q4n2/bbp1p3/Np6/1B3NBn/pPPP1PPP/R3K2R b KQ - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |              6 |            6 |       0.085 |        70.59 | PASS |
|     2 |            264 |          264 |       1.197 |       220.55 | PASS |
|     3 |          9,467 |        9,467 |      34.915 |       271.14 | PASS |
|     4 |        422,333 |      422,333 |   1,488.221 |       283.79 | PASS |
|     5 |     15,833,292 |   15,833,292 |  56,912.252 |       278.20 | PASS |

#### Tactical Middlegame Position

**FEN:** `rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |           44 |             44 |       0.296 |       148.65 | PASS |
|     2 |        1,486 |          1,486 |       5.826 |       255.06 | PASS |
|     3 |       62,379 |         62,379 |     223.082 |       279.62 | PASS |
|     4 |    2,103,487 |      2,103,487 |   6,820.963 |       308.39 | PASS |
|     5 |   89,941,194 |     89,941,194 | 329,986.699 |       272.56 | PASS |

#### Complex Middlegame Position

**FEN:** `r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |           46 |             46 |       0.345 |       133.33 | PASS |
|     2 |        2,079 |          2,079 |       8.456 |       245.86 | PASS |
|     3 |       89,890 |         89,890 |     311.901 |       288.20 | PASS |
|     4 |    3,894,594 |      3,894,594 |  13,574.400 |       286.90 | PASS |
|     5 |  164,075,551 |    164,075,551 | 561,386.357 |       292.27 | PASS |

### Core Engine Microbenchmarks

The following microbenchmarks measure the execution time of fundamental engine operations, including game state management and move generation.

|                   Operation |                           Method | Avg. Time (µs) |
|                        :--- |                             :--- |           ---: |
|             Game state copy |     `GameState` copy constructor |          4.215 |
| Move execution and reversal | `makeBlindMove()` + `undoMove()` |          4.130 |
|        Full move generation |             `calculateOptions()` |          5.335 |
| Incremental move generation |      `calculatePartialOptions()` |      **2.184** |

Incremental move generation selectively recalculates move options for affected pieces rather than recomputing the
entire board.

This approach achieves a **2.44× speedup** over full move generation, representing a **59.1% reduction in execution
time**.

### Search Optimization Effectiveness

The following benchmarks evaluate the cumulative impact of search optimizations using the Kiwipete position at depth 5,
with iterative deepening enabled.

| Search Configuration  | Nodes       | Time (ms)    | Node Reduction |   Speedup |
|                  :--- |        ---: |         ---: |           ---: |      ---: |
| Alpha-beta baseline   | 349,704,549 | 3,092,512.07 |              — |     1.00× |
| + Move ordering       |     157,165 |     2,019.31 |        99.955% | 1,531.47× |
| + Transposition table |      94,085 |       995.45 |        99.973% | 3,106.65× |
| + History heuristic   |      94,161 |     1,021.71 |        99.973% | 3,026.80× |

All configurations use the same evaluation function and quiescence search algorithm.

All configurations produced the same evaluation (+0.30) and principal variation:

`e2a6 e6d5 c3d5 e7e5 d5f6`

Node reduction and speedup are calculated relative to the alpha-beta baseline.

Move ordering and transposition table optimizations reduced the search time from approximately 51 minutes to less than
one second, achieving a speedup of over 3,100× in this benchmark.

The history heuristic did not provide a measurable improvement for this particular position and search depth.

### Benchmark Environment

- CPU: Intel Core i7-7820HQ CPU @ 2.90 Ghz, 4 cores.
- OS: Ubuntu 24.04 (WSL2)
- Compiler: GCC 13.3.0
- Language standard: C++23
- Optimization level: -O3
- Search threads: 1
- Build configuration: Release

## Building

### Requirements

-   A C++23-compatible compiler.
-   GNU Make.
-   XBoard (optional, for graphical gameplay).

From the repository root:

``` bash
make
```

## Running Giorgix

### Command-line interface

Run the standalone console executable:

``` bash
./bin/wgiorgix
```

### Graphical interface (XBoard)

On Ubuntu or Debian-based Linux distributions, install XBoard:

``` bash
sudo apt install xboard
```

Launch XBoard with Giorgix:

``` bash
xboard -fcp "./bin/giorgix"
```

Alternatively, use the XBoard launcher script, if included in the checkout:

``` bash
./giorgix_xboard.sh
```

### Other chess interfaces

Giorgix implements CECP and can be configured as an external engine in compatible chess interfaces. Select the `giorgix` executable when configuring the engine. XBoard is not required for protocol-based integration.

The examples above assume the executables are generated in `bin/`. Adjust the paths if your build places them in a different directory.

## Available executables

| Executable | Description |
|---|---|
| `giorgix` | CECP-compatible chess engine |
| `wgiorgix` | Standalone interactive console interface |
| `gperf` | Performance profiling build |
  
## Project Structure

```text
giorgix/
├── src/                 # C++ implementation
├── include/             # Header files
├── build/               # Generated object files
├── bin/                 # Generated executables
├── docs/                # Documentation files
├── Makefile             # Build configuration
├── giorgix-xboard.sh    # XBoard launcher script
└── README.md            # Project documentation
```

## Development

Giorgix is an ongoing personal project exploring artificial intelligence, game-tree search, modern C++ software design, and efficient data structures. Development focuses on improving playing strength, search efficiency, and code maintainability.

The project continues to evolve with an emphasis on improving playing strength, computational efficiency, portability, and code maintainability.

## History

-   **2011:** Initial development as a personal exploration of chess programming and clasic artificial intelligence.
-   **2026:** Development resumed, with an emphasis on modern C++, performance optimization, and search improvements.

## License

Copyright (C) 2011–2026 Jorge Bustamante.

Giorgix is licensed under the GNU General Public License v3.0.
See the [LICENSE](LICENSE) file for details.
