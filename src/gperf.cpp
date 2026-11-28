#include <iostream>
#include <string>
#include <sstream>
#include <ctime>
#include <map>
#include <iomanip>
#include <algorithm>

#include "board.h"
#include "piece.h"
#include "gamestate.h"
#include "move.h"

using namespace std;

map<unsigned int, uint64_t> perft_expected_nodes = {
	{ 1, 20},
	{ 2, 400},
	{ 3, 8'902},
	{ 4, 197'281},
	{ 5, 4'865'609},
	{ 6, 119'060'324},
	{ 7, 3'195'901'860},
	{ 8, 84'998'978'956},
	{ 9, 2'439'530'234'167},
	{10, 69'352'859'712'417},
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

int main(int, char **) {
	GameState game;
	clock_t t1, t2;
	constexpr int iterations = 100000;
	constexpr int correctness_depth = 5;

	cout.flush();
	cout << fixed << setprecision(3);

	cout << "Starting correctness and performance tests..." << endl << endl;

	cout << "Starting move generation tests..." << endl;
	cout << "------------------" << endl;
	bool perft_pass = true;
	for(int i = 1; i <= correctness_depth; i++) {
		t1 = clock();
		auto nodes = perft(game, i);
		t2 = clock();
		double time_elapsed = 1000.0 * (t2 - t1) / CLOCKS_PER_SEC;
		cout << "Depth: " << i << endl;
		cout << "Expected nodes: " << perft_expected_nodes[i] << endl;
		cout << "Nodes visited: " << nodes << endl;
		cout << "Time elapsed: " << time_elapsed << " ms" << endl;
		cout << "Speed: " << (nodes/time_elapsed) << " kN/s" << endl;
		if(perft_expected_nodes[i] != nodes) {
			cout << "Nodes visited don't match the expected result" << endl;
			perft_pass = false;
			break;
		}
		cout << "------------------" << endl;
	}

	cout << "Correctness test up to depth " << correctness_depth << "... ";
	if(perft_pass) {
		cout << "PASSED" << endl;
	} else {
		cout << "FAILED" << endl;
	}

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
		gs.calculateRawOptions();

		gs.undoMove(&m);
		gs.calculateRawOptions();
	}
	t2 = clock();
	double fullrawcalctime = 1000000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	fullrawcalctime-= moveundotime;
	fullrawcalctime/= 2;
	cout << "Time for calculateRawOptions() = " << fullrawcalctime << "usec" << endl;
	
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
