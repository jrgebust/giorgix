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
    cout << "SEGFAULT!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    signal(SIGSEGV, my_signal_handler); // reset the signal handler for SIGSEGV
    abort();
    //exit(0);
}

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

	signal(SIGSEGV, my_signal_handler);
	cout.flush();
	
	//debugflag = false;

	GameState* game = NULL;

	stringstream s_str;

	/*s_str << "d2d3 g8f6 g2g3 f6d5 f1g2 d5b4 g1f3 b4a6 e1g1 a6b4 c2c4 c7c6 b1c3 d7d5 c4d5 b4d5 e2e4 d5b4 a2a3 b4d3 d1c2 d3c1 a1c1 d8a5 f1d1 a5c5 b2b4 c5b6 c2b3 b6c7 f3d4 c7b6 c3d5 b6d8 d5f4 d8b6 a3a4 e7e5 a4a5 b6b4 b3b4 f8b4 d4c2 b4a5 f4d3 c8g4 f2f3 g4e6 d3e5 a5b6 g1h1 b6c7 e5d3 e6c8 c2d4 e8g8 d4f5 c7d8 d3e5 d8f6 e5g4 f6g5 f3f4 b7b6 f4g5 f8e8 f5d6 c8g4 d6e8 b8a6 d1f1 a8e8 c1c6 g4e2 f1e1 e2d3 e4e5 d3b5 c6d6 a6c5 e5e6 c5e6 g2d5 e6g5 e1e8 b5e8 d6d8 g5e6 d5e6 f7e6 d8e8 g8f7 e8a8 a7a5 a8a7 f7f6 a7b7 g7g5 b7b6 h7h5 b6b5 f6g6 b5a5 g6f6 a5a6 f6e7 h1g1 e7f6 g1f2 h5h4 f2f3 h4g3 f3g4 g3h2 a6a7 h2h1q a7a5 h1g2 g4h5 g2h1 h5g4 h1g2 g4h5 g2h1 h5g4 h1g2 g4h5 g2h1";*/

	s_str << "d2d4 g8f6 c2c4 f6e4 b1d2 e4d2 c1d2 b8a6 a1c1 a6b8 e2e4 b8a6 d4d5 h7h6 g1f3 a6c5 f1e2 c5e4 d2e3 e4d6 e1g1 d6e4 d1d4 e4f6 e3f4 f6g8 e2d3 g8f6 f1e1 h6h5 f3e5 h5h4 h2h3 f6g8 e5f7 e8f7 d4e4 g8f6 e4g6 f7g8 e1e5 d7d6 e5g5 d8d7 c1e1 h8h7 f4d2 h7h8 d2c3 d7d8 f2f4 c8d7 b2b4 d7a4 b4b5 a8b8 g6f5 d8d7 f5g6 d7d8 d3f5 h8h5";

	game = new GameState();
	game->getRandomBitStrings();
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

	while (getline(cin, line)){
		if(line.find("protover")==0) {
			cout << "feature myname=\"Jorchess 2011.09.18\"" << endl;
			cout << "feature sigint=0" << endl;
			cout << "feature usermove=1" << endl;
			cout << "feature variants=\"normal\"" << endl;
			cout << "feature colors=0" << endl;
			cout << "feature setboard=1" << endl;
			cout << "feature analyze=0" << endl;
			cout << "feature debug=1" << endl;
			cout << "feature memory=1" << endl;
			cout << "feature option=\"Use opening book -check 1\"" << endl;
			cout << "feature done=1" << endl;
			//debugflag = true;
		}	
		else if(line.find("usermove")==0) {
			string omove;
			unsigned int m = 0;
			omove = line.substr(9);
			if(!playMove(game, omove)) {
				game->calculateOptions();
				game->displayBoard();
				game->getBoard()->displayWhitePieces();
				game->getBoard()->displayBlackPieces();			
				game->displayPastMoves();
				game->displayMoveOptions();
				game->getBoard()->calculateEval();
				cout << "#Eval=" << game->getBoard()->getEval() << endl;
				cout << ((game->getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
				m = game->makeBestMove();
				if(m) {
					Move move(game->getBoard(), m);
					cout << "move " << move.getString() << endl;
				}
				else {
					cout << "checkmated!!!" << endl;
					continue;
				}
				cout << "#calculate options" << endl;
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
			else {
				cout << "Illegal move!!!" << endl; 
				cout << "#Illegal move!!!" << endl; 
			}
			
		}
		else if(line.find("new")==0) {
			if(game) {
				delete game;
				game = NULL;	
			}
			game = new GameState();
			game->calculateOptions();
			game->displayBoard();
			game->getBoard()->displayWhitePieces();
			game->getBoard()->displayBlackPieces();			
			game->displayPastMoves();
			game->displayMoveOptions();
			game->getBoard()->calculateEval();
		}
		else {
			
		}

		cout.flush();
		fflush(stdout);
	}
}
