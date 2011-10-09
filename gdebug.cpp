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

	s_str << "f2f3 g8h6 g2g4 h6g8 g4g5 e7e5 h2h4 f8c5 g1h3 g8e7 e2e3 e7g6 h3f2 h8f8 f2e4 c5e7 d2d4 f7f5 g5f6 g7f6 d4e5 g6e5 f1g2 f8h8 e1f2 h8f8 b1c3 f8h8 c3d5 e5f7 d5e7 d8e7 d1d5 f7d8 b2b3 d8e6 c1b2 h8f8 a1d1 f6f5 e4g5 e6g5 h4g5 c7c6 d5d6 e7d6 d1d6 f8g8 b2f6 g8g6 h1h7 g6g8 f3f4 g8f8 g2f3 f8g8";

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

	/*GameState gs = *game;
	GameState* newgamestate = &gs;

	cout << "New Game State!!!!!!!!!!!" << endl;
	//newgamestate->calculateOptions();
	newgamestate->displayBoard();
	newgamestate->getBoard()->displayWhitePieces();
	newgamestate->getBoard()->displayBlackPieces();			
	newgamestate->displayPastMoves();
	newgamestate->displayMoveOptions();
	newgamestate->getBoard()->calculateEval();
	cout << "#Eval=" << newgamestate->getBoard()->getEval() << endl;
	cout << ((newgamestate->getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
*/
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
