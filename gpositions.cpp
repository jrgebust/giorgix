#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <ctime>
#include <signal.h>
#include <execinfo.h>

#include "board.h"
#include "square.h"
#include "piece.h"
#include "gamestate.h"
#include "move.h"

using namespace std;

void my_signal_handler(int sig)
{
	if(sig == SIGSEGV)
    	cout << "SEGFAULT!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    if(sig == SIGABRT) {
   		cout << "SEGABORT!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
   		abort();
    }
    signal(sig, my_signal_handler); // reset the signal handler
}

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

int updateGameInfo(GameState* game) {
	cout << "#calculate options" << endl;
	game->calculateOptions();
	game->displayBoard();
	game->getBoard()->displayWhitePieces();
	game->getBoard()->displayBlackPieces();
	game->displayPastMoves();
	if(game->getMoveOptions()->empty()) {
		if(game->getBoard()->getCheckMate()) {
			cout << "checkmated!!!" << endl;
		}
		else
			cout << "draw!!!" << endl;
	}
	else {
		game->displayMoveOptions();
		cout << "#FEN=" << game->getFEN() << endl;
		game->getBoard()->calculateEval();
		cout << "#Eval=" << ((game->getTurn() == COLOR_WHITE) ? game->getBoard()->getEval() : -game->getBoard()->getEval()) << endl;
		cout << "#Hash=" << game->getHashKey() << endl;
		cout << ((game->getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
	}
	return 0;
}

int main(int argc, char *argv[]) {
	string line;

	signal(SIGSEGV, my_signal_handler);
	cout.flush();

	GameState* game = NULL;

	stringstream s_str;

	s_str << "";

	//s_str << "d2d4 b8c6 d4d5 c6b4 a2a3 b4a6 c2c4 e7e6 b1c3 e6d5 c4d5 f8d6 e2e4 a6c5 b2b4 d6e5 c1b2 c5e4 c3e4 e5b2 a1a2 b2e5 g1f3 e5f4 g2g3 f4h6 f1g2 f7f5 e4c5 b7b6 c5d3 g8f6 e1g1 f6d5";

	game = new GameState();
	game->getRandomBitStrings();
	updateGameInfo(game);

	while (getline(s_str, line, ' ')) {
		if(!playMove(game, line)) {
			updateGameInfo(game);
		}
	}

	while(getline(cin, line)){
		if((line.length() <=5) && (line.length() >=4)) {	
			if(!playMove(game, line)) {
				cout << endl << "You moved: " << line << endl;
				cout << "***********************************************************" << endl;
				updateGameInfo(game);
				cout << "***********************************************************" << endl;		
				cout << "The engine is thinking............" << endl << endl;
				unsigned int m = game->makeBestMove();
				if(m) {
					Move move(game->getBoard(), m);
					cout << endl << "The engine moved: " << move.getString() << endl;
				}
				cout << "***********************************************************" << endl;
				updateGameInfo(game);
				cout << "***********************************************************" << endl;
				cout << "It's your turn!... type your move..." << endl;
			}
			else cout << "Illegal move!!!" << endl;
		}
	}
}
