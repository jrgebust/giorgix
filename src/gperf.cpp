#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <ctime>

#include "board.h"
#include "square.h"
#include "piece.h"
#include "gamestate.h"
#include "move.h"

using namespace std;

/******************
 * INTERFACE
 ******************/

int playMove(GameState* game, string move) {

	Move *m = new Move(game->getBoard(), move);
	
	if(game->makeMove(m)) {
		delete m;
		return -1;	
	}
	delete m;
	return 0;
}

int main(int, char **) {
	string line;

	cout.flush();

	GameState* game = nullptr;

	stringstream s_str;

	s_str << "f2f4 g8f6 e2e4 e7e5 f4e5 d7d6 f1c4 c8g4 d1e2 g7g5 e2f3 f6h5 g1e2 g4c8 e2g3 g5g4 a2a3";

	game = new GameState();
	game->calculateOptions();
	game->displayBoard();
	game->getBoard()->displayWhitePieces();
	game->getBoard()->displayBlackPieces();			
	game->displayPastMoves();
	game->displayMoveOptions();
	game->getBoard()->calculateEval();

	while (getline(s_str, line, ' ')) {
		if(!playMove(game, line)) {
			game->calculateOptions();
			game->displayBoard();
			game->getBoard()->displayWhitePieces();
			game->getBoard()->displayBlackPieces();			
			game->displayPastMoves();
			game->displayMoveOptions();
			game->getBoard()->calculateEval();
			cout << "#Eval=" << game->getBoard()->getEval() << endl;
			cout << ((game->getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
		}
	}

	cout << "started calculating" << endl;	

	constexpr int iterations = 1000000;
	clock_t t1, t2;

	GameState gs = *game;
	GameState* newState = &gs;
	newState->calculateOptions();
	Move m(newState->getBoard(), "h5g3");

	t1 = clock();
	for(int i=0; i < iterations; i++) {
		GameState gs = *game;
	}
	t2 = clock();
	double copyTime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	cout << "Time per new GameState(copy constructor) = " << copyTime << "msec" << endl;

	t1 = clock();	
	for(int i=0; i < iterations; i++) {
		newState->makeBlindMove(&m);
		newState->undoMove(&m);
	}
	t2 = clock();
	double moveundotime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	cout << "Time for makeBlindMove() + undoMove() = " << moveundotime << "msec" << endl;

	t1 = clock();
	for(int i=0; i < iterations; i++) {
		newState->makeBlindMove(&m);
		newState->calculateOptions();

		newState->undoMove(&m);
		newState->calculateOptions();
	}
	t2 = clock();
	double fullcalctime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	fullcalctime-= moveundotime;
	fullcalctime/= 2;
	cout << "Time for calculateOptions() = " << fullcalctime << "msec" << endl;

	t1 = clock();
	for(int i=0; i < iterations; i++) {
		newState->makeBlindMove(&m);
		newState->calculateRawOptions();

		newState->undoMove(&m);
		newState->calculateRawOptions();
	}
	t2 = clock();
	double fullrawcalctime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	fullrawcalctime-= moveundotime;
	fullrawcalctime/= 2;
	cout << "Time for calculateRawOptions() = " << fullrawcalctime << "msec" << endl;
	
	t1 = clock();	
	for(int i=0; i < iterations; i++) {
		newState->makeBlindMove(&m);
		newState->calculatePartialOptions(&m);

		newState->undoMove(&m);
    	newState->calculatePartialOptions(&m);
	}
	t2 = clock();
	double parcalctime = 1000.0 * (t2-t1) / (CLOCKS_PER_SEC * double(iterations));
	parcalctime-= moveundotime;
	parcalctime/= 2;
	cout << "Time for calculatePartialOptions() = " << parcalctime << "msec" << endl;

	delete game;

}
