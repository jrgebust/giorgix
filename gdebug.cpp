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

	s_str << "g2g3 g8f6 f1g2 f6g4 g1f3 b8a6 h2h3 g4h6 e1g1 a6b4 c2c3 b4d5 e2e4 d5f6 e4e5 f6g8 d2d4 g7g6 f1e1 h6f5 b1d2 f8h6 d2e4 h6c1 a1c1 g8h6 d1d3 f5g7 g3g4 g7e6 e4g5 e6f4 d3e4 f4g2 g1g2 d7d6 e5d6 d8d6 f3e5 f7f6 e5g6 h7g6 e4g6 e8d8 g6g7 d6c6 g2g1 h8e8 g7h6 f6g5 h6g5 c6f3";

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
			Move* m = NULL;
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
					cout << "move " << m->getString() << endl;	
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
