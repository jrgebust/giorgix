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

//extern bool debugflag;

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

int main(int argc, char *argv[]) {
	string line;

	cout.flush();

	//debugflag = false;

	GameState* game = NULL;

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

	clock_t t1, t2;

	t1 = clock();
	for(int i=0;i < 100000;i++) {
		//cout << "i" << endl;
		GameState gs = *game;
	}
	t2 = clock();
	double copyTime = ((double)t2-(double)t1)/(CLOCKS_PER_SEC*100);
	cout << "Time per new GameState = " << copyTime << "msec" << endl;

	t1 = clock();
	for(int i=0;i < 100000;i++) {
		game->calculateOptions();
	}
	t2 = clock();
	double fullcalctime = ((double)t2-(double)t1)/(CLOCKS_PER_SEC*100);
	cout << "Time for calculateOptions() = " << fullcalctime << "msec" << endl;

	t1 = clock();
	for(int i=0;i < 100000;i++) {
		GameState gs = *game;
		GameState* newState = &gs;
		newState->calculateOptions();
		Move* m = new Move(newState->getBoard(), "h5g3");
		Square* s1 = m->getOldSquare();
		Square* s2 = m->getNewSquare();
		newState->makeBlindMove(m);
		game->calculatePartialOptions(s1, s2);
	}
	t2 = clock();
	double parcalctime = ((double)t2-(double)t1)/(CLOCKS_PER_SEC*100) - (fullcalctime + copyTime);
	cout << "Time for calculatePartialOptions() = " << parcalctime << "msec" << endl;

}
