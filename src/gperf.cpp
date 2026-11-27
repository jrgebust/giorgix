#include <iostream>
#include <string>
#include <sstream>
#include <ctime>

#include "board.h"
#include "piece.h"
#include "gamestate.h"
#include "move.h"

using namespace std;

/******************
 * INTERFACE
 ******************/

int playMove(GameState& game, const string& move) {

	Move m(game.getBoard(), move);
	
	if(game.makeMove(&m)) {
		return -1;	
	}
	return 0;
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
		if(!playMove(game, move)) {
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

int main(int, char **) {

	cout.flush();

	GameState game;

	setPosition(game, "f2f4 g8f6 e2e4 e7e5 f4e5 d7d6 f1c4 c8g4 d1e2 g7g5 e2f3 f6h5 g1e2 g4c8 e2g3 g5g4 a2a3", false);

	cout << "started calculating" << endl;

	constexpr int iterations = 100000;
	clock_t t1, t2;

	GameState gs = game;
	gs.calculateOptions();
	Move m(gs.getBoard(), "h5g3");

	t1 = clock();
	for(int i=0; i < iterations; i++) {
		GameState gs = game;
	}
	t2 = clock();
	double copyTime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	cout << "Time per new GameState(copy constructor) = " << copyTime << "msec" << endl;

	t1 = clock();	
	for(int i=0; i < iterations; i++) {
		gs.makeBlindMove(&m);
		gs.undoMove(&m);
	}
	t2 = clock();
	double moveundotime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	cout << "Time for makeBlindMove() + undoMove() = " << moveundotime << "msec" << endl;

	t1 = clock();
	for(int i=0; i < iterations; i++) {
		gs.makeBlindMove(&m);
		gs.calculateOptions();

		gs.undoMove(&m);
		gs.calculateOptions();
	}
	t2 = clock();
	double fullcalctime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	fullcalctime-= moveundotime;
	fullcalctime/= 2;
	cout << "Time for calculateOptions() = " << fullcalctime << "msec" << endl;

	t1 = clock();
	for(int i=0; i < iterations; i++) {
		gs.makeBlindMove(&m);
		gs.calculateRawOptions();

		gs.undoMove(&m);
		gs.calculateRawOptions();
	}
	t2 = clock();
	double fullrawcalctime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	fullrawcalctime-= moveundotime;
	fullrawcalctime/= 2;
	cout << "Time for calculateRawOptions() = " << fullrawcalctime << "msec" << endl;
	
	t1 = clock();	
	for(int i=0; i < iterations; i++) {
		gs.makeBlindMove(&m);
		gs.calculatePartialOptions(&m);

		gs.undoMove(&m);
    	gs.calculatePartialOptions(&m);
	}
	t2 = clock();
	double parcalctime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	parcalctime-= moveundotime;
	parcalctime/= 2;
	cout << "Time for calculatePartialOptions() = " << parcalctime << "msec" << endl;
}
