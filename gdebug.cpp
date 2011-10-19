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

	s_str << "g2g3 g8f6 f1g2 f6g4 g1f3 b8a6 h2h3 g4h6 e1g1 a6b4 c2c3 b4d5 e2e4 d5f6 f1e1 f6h5 d2d4 h6g8 e4e5 g7g6 b1d2 f8h6 d2e4 h6c1 d1c1 h5g7 c1e3 g7f5 e3d3 g8h6 g3g4 f5g7 a1d1 g7e6 d4d5 e6f4 d3d2 g6g5 e4g5 f4g2 g1g2 h6g8 d2d3 h7h6 g5e4 h6h5 g4h5 h8h5 e4g3 h5h8 d3f5 d7d6 f5g5 c8h3 g2g1 e8f8 e5e6 f7f6 g5f4 f8g7 f3h4 h8h7 g1h2 h3e6 d5e6 g7f8 h2g2 h7g7 h4f5 g7g6 e1h1 d8e8 f4h6 g8h6 f5h6 e8a4 d1d4 a4a2 d4b4 a2e6 h1h3 c7c5 b4h4 e6b3 h6f5 b3d5";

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
