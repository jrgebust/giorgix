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
