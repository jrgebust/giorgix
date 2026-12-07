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
|     1 |             20 |           20 |       0.026 |       769.23 | PASS |
|     2 |            400 |          400 |       0.414 |       966.18 | PASS |
|     3 |          8,902 |        8,902 |       6.991 |     1,273.35 | PASS |
|     4 |        197,281 |      197,281 |     143.154 |     1,378.10 | PASS |
|     5 |      4,865,609 |    4,865,609 |   1,378.103 |     1,307.89 | PASS |

#### Kiwipete Position

**FEN:** `r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |             48 |           48 |       0.125 |       384.00 | PASS |
|     2 |          2,039 |        2,039 |       2.573 |       792.46 | PASS |
|     3 |         97,862 |       97,862 |     116.809 |       837.80 | PASS |
|     4 |      4,085,603 |    4,085,603 |   4,570.882 |       893.83 | PASS |
|     5 |    193,690,890 |  193,690,890 | 227,091.214 |       852.92 | PASS |

#### Rook and Pawn Endgame Position

**FEN:** `8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |             14 |           14 |       0.020 |       700.00 | PASS |
|     2 |            191 |          191 |       0.235 |       812.77 | PASS |
|     3 |          2,812 |        2,812 |       2.264 |     1,242.05 | PASS |
|     4 |         43,238 |       43,238 |      32.984 |     1,310.88 | PASS |
|     5 |        674,624 |      674,624 |     470.230 |     1,434.67 | PASS |

#### Promotions and Check Evasions Position

**FEN:** `r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |              6 |            6 |       0.025 |       240.00 | PASS |
|     2 |            264 |          264 |       0.618 |       427.18 | PASS |
|     3 |          9,467 |        9,467 |      12.488 |       758.09 | PASS |
|     4 |        422,333 |      422,333 |     478.870 |       881.94 | PASS |
|     5 |     15,833,292 |   15,833,292 |  17,939.105 |       882.61 | PASS |

#### Promotions and Check Evasions Mirrored Position

**FEN:** `r2q1rk1/pP1p2pp/Q4n2/bbp1p3/Np6/1B3NBn/pPPP1PPP/R3K2R b KQ - 0 1`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |              6 |            6 |       0.044 |       136.36 | PASS |
|     2 |            264 |          264 |       0.836 |       315.79 | PASS |
|     3 |          9,467 |        9,467 |      26.998 |       350.66 | PASS |
|     4 |        422,333 |      422,333 |     468.034 |       902.36 | PASS |
|     5 |     15,833,292 |   15,833,292 |  17,847.355 |       887.15 | PASS |

#### Tactical Middlegame Position

**FEN:** `rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |           44 |             44 |       0.103 |       427.18 | PASS |
|     2 |        1,486 |          1,486 |       1.863 |       797.64 | PASS |
|     3 |       62,379 |         62,379 |      66.185 |       942.50 | PASS |
|     4 |    2,103,487 |      2,103,487 |   2,122.366 |       991.10 | PASS |
|     5 |   89,941,194 |     89,941,194 | 101,631.119 |       884.98 | PASS |

#### Complex Middlegame Position

**FEN:** `r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10`

| Depth | Expected Nodes | Actual Nodes |   Time (ms) | Speed (kN/s) | Result |
| ----: | -------------: | -----------: | ----------: | -----------: | :----: |
|     1 |           46 |             46 |       0.083 |       554.21 | PASS |
|     2 |        2,079 |          2,079 |       2.296 |       905.49 | PASS |
|     3 |       89,890 |         89,890 |     109.775 |       818.86 | PASS |
|     4 |    3,894,594 |      3,894,594 |   4,205.253 |       926.13 | PASS |
|     5 |  164,075,551 |    164,075,551 | 169,348.593 |       968.86 | PASS |

### Core Engine Microbenchmarks

The following microbenchmarks measure the execution time of fundamental engine operations, including game state management and move generation.

|                   Operation |                           Method | Avg. Time (µs) |
|                        :--- |                             :--- |           ---: |
|             Game state copy |     `GameState` copy constructor |           1.70 |
| Move execution and reversal | `makeBlindMove()` + `undoMove()` |           0.82 |
|        Full move generation |             `calculateOptions()` |           1.70 |
| Incremental move generation |      `calculatePartialOptions()` |       **0.72** |

Incremental move generation selectively recalculates move options for affected pieces rather than recomputing the
entire board.

This approach achieves a **2.36× speedup** over full move generation, representing a **57.6% reduction in execution
time**.

### Search Optimization Effectiveness

The following benchmarks evaluate the cumulative impact of search optimizations using the Kiwipete position at depth 5,
with iterative deepening enabled.

| Search Configuration  | Nodes       | Time (ms)    | Node Reduction |   Speedup |
|                  :--- |        ---: |         ---: |           ---: |      ---: |
| Alpha-beta baseline   | 471,414,018 | 1,714,194.65 |              — |     1.00× |
| + Move ordering       |     175,110 |       677.45 |        99.963% | 2,530.36× |
| + Transposition table |     104,383 |       427.18 |        99.978% | 4,012.82× |
| + History heuristic   |     104,459 |       424.03 |        99.978% | 4,042.63× |
| + PVS                 |      95,840 |       397.16 |        99.980% | 4,316.13× |

All configurations use the same evaluation function and quiescence search algorithm.

All configurations produced the same evaluation (+0.30) and principal variation:

`e2a6 e6d5 c3d5 e7e5 d5f6`

Node reduction and speedup are calculated relative to the alpha-beta baseline.

Move ordering, transposition table, history heuristic and principal variation search optimizations reduced the search time from approximately 28 minutes to less than one second, achieving a speedup of over 4,000× in this benchmark.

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
