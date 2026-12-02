// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#include <iostream>
#include <string>
#include <sstream>
#include <ctime>
#include <map>
#include <iomanip>
#include <algorithm>
#include <span>
#include <chrono>
#include <charconv>
#include <string_view>
#include <cstdlib>

#include "board.h"
#include "piece.h"
#include "gamestate.h"
#include "move.h"

using namespace std;

constexpr uint64_t startingpos_expected[] = {
	1,
	20,
	400,
	8'902,
	197'281,
	4'865'609,
	119'060'324,
	3'195'901'860,
	84'998'978'956,
	2'439'530'234'167,
	69'352'859'712'417,
};

constexpr uint64_t kiwipete_expected[] = {
	1,
	48,
	2'039,
	97'862,
	4'085'603,
	193'690'690,
	8'031'647'685,
	374'190'009'323,
	15'493'944'087'984,
	708'027'759'953'502,
	29'344'805'396'643'919,
};

constexpr uint64_t rookpawn_expected[] = {
	1,
	14,
	191,
	2'812,
	43'238,
	674'624,
	11'030'083,
	178'633'661,
};

constexpr uint64_t promotionAndCheckEvasions_expected[] = {
	1,
	6,
	264,
	9'467,
	422'333,
	15'833'292,
	706'045'033,
};

constexpr uint64_t tacticalMiddlegame_expected[] = {
	1,
	44,
	1'486,
	62'379,
	2'103'487,
	89'941'194,
};

constexpr uint64_t complexMiddlegame_expected[] = {
	1,
	46,
	2'079,
	89'890,
	3'894'594,
	164'075'551,
	6'923'051'137,
};

const SearchConfig baseline {
    .moveOrdering = false,
    .transpositionTable = false,
    .historyHeuristic = false
};

const SearchConfig moveOrdering {
    .moveOrdering = true,
    .transpositionTable = false,
    .historyHeuristic = false
};

const SearchConfig transpositionTable {
    .moveOrdering = true,
    .transpositionTable = true,
    .historyHeuristic = false
};

const SearchConfig historyHeuristic {
    .moveOrdering = true,
    .transpositionTable = true,
    .historyHeuristic = true
};

/******************
 * INTERFACE
 ******************/

bool playMove(GameState& game, const string& move) {

	Move m(game.getBoard(), move);
	
	return game.makeMove(&m);
}

void setPosition(GameState& game, const string& moveList, bool display=true) {
	string move;
	stringstream moveListStream(moveList);

	game.calculateOptions();
	if(display) {
		game.displayBoard();
		game.getBoard()->displayWhitePieces();
		game.getBoard()->displayBlackPieces();
		game.displayPastMoves();
		game.displayMoveOptions();
	}

	game.getBoard()->calculateEval();

	while (getline(moveListStream, move, ' ')) {
		if(playMove(game, move)) {
			game.calculateOptions();
			if(display) {
				game.displayBoard();
				game.getBoard()->displayWhitePieces();
				game.getBoard()->displayBlackPieces();
				game.displayPastMoves();
				game.displayMoveOptions();
			}

			game.getBoard()->calculateEval();

			if(display) {
				cout << "#Eval=" << game.getBoard()->getEval() << endl;
				cout << ((game.getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
			}
		}
	}
}

uint64_t perft(GameState& game, int remainingDepth, Move* previousMove = nullptr, bool bulkCount = false) {
    if (remainingDepth == 0)
        return 1;

    uint64_t nodes = 0;

	if (previousMove) {
		game.calculatePartialOptions(previousMove);
	} else {
		game.calculateOptions();
	}

	// Bulk counting
    if (bulkCount && remainingDepth == 1)
        return game.getMoveOptions()->size();

    auto moves = *game.getMoveOptions();

    for (auto moveId : moves) {
        Move move(game.getBoard(), moveId);

        game.makeMove(&move, false);
        nodes += perft(game, remainingDepth - 1, &move);
        game.undoMove(&move);
    }

    return nodes;
}

uint64_t perftDivide(GameState& game, int depth) {
    if (depth == 0)
        return 1;

    uint64_t totalNodes = 0;

    game.calculateOptions();

    auto moves = *game.getMoveOptions();

    for (auto moveId : moves) {
        Move move(game.getBoard(), moveId);

        auto moveStr = move.getString();

        game.makeMove(&move, false);

        uint64_t nodes = perft(game, depth - 1, &move);

        game.undoMove(&move);

        cout << moveStr << ": " << nodes << endl;

        totalNodes += nodes;
    }

    cout << endl;
    cout << "Nodes searched: " << totalNodes << endl;

    return totalNodes;
}

bool iterativePerft(GameState& game, int maxdepth, std::span<const uint64_t> expectedNodes_table) {
	clock_t t1, t2;
	for(int i = 1; i <= maxdepth; i++) {
		t1 = clock();
		auto nodes = perft(game, i);
		t2 = clock();
		double time_elapsed = 1000.0 * (t2 - t1) / CLOCKS_PER_SEC;
		uint64_t expected = expectedNodes_table[i];
		cout << "Depth: " << i << endl;
		cout << "Expected nodes: " << expected << endl;
		cout << "Nodes visited: " << nodes << endl;
		cout << "Time elapsed: " << time_elapsed << " ms" << endl;
		cout << "Speed: " << (nodes/time_elapsed) << " kN/s" << endl;
		if(expected != nodes) {
			cout << "Nodes visited don't match the expected result" << endl;
			return false;
		}
		cout << "------------------" << endl;
	}

	return true;
}

void benchmarkSearch(unsigned int maxDepth = 5) {
    const std::string fen = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";

	const struct {
        const char* name;
        SearchConfig config;
    } configurations[] = {
        {"Alpha-beta baseline", {false, false, false, false}},
        {"+ Move ordering", {true,  false, false, false}},
        {"+ Transposition table", {true, true, false, false}},
        {"+ History heuristic", {true,  true,  true, false}},
		{"+ PVS", {true,  true,  true, true}},
    };

    for (const auto& benchmark : configurations) {
        GameState game;
		game.getRandomBitStrings();

		game.setFEN(fen);

        game.setSearchConfig(benchmark.config);
		game.clearTranspositionTable();
        game.calculateOptions();

        std::cout << "\n================================\n";
        std::cout << benchmark.name << '\n';
        std::cout << "================================\n";

		if(&benchmark == &configurations[0])
			game.makeBestMove(2);
		else
			game.makeBestMove(maxDepth);
    }
}

bool benchmarkMoveGeneration(int maxDepth = 5) {
    const struct {
        const char* name;
        const char* fen;
        std::span<const uint64_t> expected;
    } positions[] = {
        {"Starting Position",
         "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
         startingpos_expected},
        {"2. KiwiPete Position",
         "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
         kiwipete_expected},
        {"3. Rook&Pawn Endgame Position",
         "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
         rookpawn_expected},
        {"4. Promotions and check evasions Position",
         "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1",
         promotionAndCheckEvasions_expected},
        {"4.B. Promotions and check evasions Position (Mirrored)",
         "r2q1rk1/pP1p2pp/Q4n2/bbp1p3/Np6/1B3NBn/pPPP1PPP/R3K2R b KQ - 0 1",
         promotionAndCheckEvasions_expected},
        {"5. Tactical middlegame Position",
         "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8",
         tacticalMiddlegame_expected},
        {"6. Complex middlegame Position",
         "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10",
         complexMiddlegame_expected},
    };

    for (const auto& position : positions) {
        if (maxDepth < 1 || static_cast<size_t>(maxDepth) >= position.expected.size()) {
            cerr << "Unsupported perft depth for " << position.name << endl;
            return false;
        }
    }

    bool allPassed = true;
    for (const auto& position : positions) {
        GameState game;
        game.setFEN(position.fen);
        cout << "=======================================\n";
        cout << "Starting perft test for " << position.name << endl;
        const bool passed = iterativePerft(game, maxDepth, position.expected);
        cout << position.name << ": " << (passed ? "PASSED" : "FAILED") << endl;
        allPassed = allPassed && passed;
    }
    cout << "Overall correctness: " << (allPassed ? "PASSED" : "FAILED") << endl;
    return allPassed;
}

void benchmarkComponents(int iterations = 100000) {
    GameState game;
    clock_t t1, t2;
	game.setFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
	setPosition(game, "f2f4 g8f6 e2e4 e7e5 f4e5 d7d6 f1c4 c8g4 d1e2 g7g5 e2f3 f6h5 g1e2 g4c8 e2g3 g5g4 a2a3", false);

	GameState gs = game;
	gs.calculateOptions();
	Move m(gs.getBoard(), "h5g3");

	if(!m.getOldSquare() || !m.getOldSquare()->getPiece()) {
		cerr << "Move is invalid, aborting tests" << endl;
		abort();
	}

	t1 = clock();
	for(int i=0; i < iterations; i++) {
		GameState gs = game;
	}
	t2 = clock();
	double copyTime = 1000000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	cout << "Time per new GameState(copy constructor) = " << copyTime << "usec" << endl;

	t1 = clock();	
	for(int i=0; i < iterations; i++) {
		gs.makeBlindMove(&m);
		gs.undoMove(&m);
	}
	t2 = clock();
	double moveundotime = 1000000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	cout << "Time for makeBlindMove() + undoMove() = " << moveundotime << "usec" << endl;

	t1 = clock();
	for(int i=0; i < iterations; i++) {
		gs.makeBlindMove(&m);
		gs.calculateOptions();

		gs.undoMove(&m);
		gs.calculateOptions();
	}
	t2 = clock();
	double fullcalctime = 1000000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	fullcalctime-= moveundotime;
	fullcalctime/= 2;
	cout << "Time for calculateOptions() = " << fullcalctime << "usec" << endl;

	t1 = clock();	
	for(int i=0; i < iterations; i++) {
		gs.makeBlindMove(&m);
		gs.calculatePartialOptions(&m);

		gs.undoMove(&m);
    	gs.calculatePartialOptions(&m);
	}
	t2 = clock();
	double parcalctime = 1000000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	parcalctime-= moveundotime;
	parcalctime/= 2;
	cout << "Time for calculatePartialOptions() = " << parcalctime << "usec" << endl;
}

void printUsage(const char* programName) {
    cout << "Usage: " << programName << " [suite...] [options]\n"
         << "  --correctness   Run perft correctness tests\n"
         << "  --movegen       Run perft move generation benchmarks\n"
         << "  --search        Run search benchmarks\n"
         << "  --components    Run component microbenchmarks\n"
         << "  --all           Run all suites\n"
         << "  --depth N       Search/perft depth (default: 5; perft max: 5)\n"
         << "  --iterations N  Component iterations (default: 100000)\n"
         << "  --help          Show this help\n";
}

bool parsePositiveInt(std::string_view text, int& value) {
    const auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
    return ec == std::errc{} && ptr == text.data() + text.size() && value > 0;
}

int main(int argc, char* argv[]) {
    bool movegen = false;
    bool search = false;
    bool components = false;
    int depth = 5;
    int iterations = 100000;

    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--correctness" || arg == "--movegen") {
            movegen = true;
        } else if (arg == "--search") {
            search = true;
        } else if (arg == "--components") {
            components = true;
        } else if (arg == "--all") {
            movegen = search = components = true;
        } else if (arg == "--depth" || arg == "--iterations") {
            int& value = (arg == "--depth") ? depth : iterations;
            if (++i >= argc || !parsePositiveInt(argv[i], value)) {
                cerr << "Expected a positive integer after " << arg << endl;
                return EXIT_FAILURE;
            }
        } else if (arg == "--help") {
            printUsage(argv[0]);
            return EXIT_SUCCESS;
        } else {
            cerr << "Unknown argument: " << arg << endl;
            printUsage(argv[0]);
            return EXIT_FAILURE;
        }
    }

	// Run all benchmark suites if none was explicitly selected.
	if (!movegen && !search && !components) {
		movegen = true;
		search = true;
		components = true;
	}

    if (movegen && depth > 7) {
        cerr << "Perft depth must be between 1 and 5 for the full suite." << endl;
        return EXIT_FAILURE;
    }

    cout << fixed << setprecision(3);
    bool passed = true;
    if (movegen)
        passed = benchmarkMoveGeneration(depth);
    if (search)
        benchmarkSearch(depth);
    if (components)
        benchmarkComponents(iterations);

    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
