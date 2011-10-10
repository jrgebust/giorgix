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

	s_str << "d2d4 e7e6 c2c4 f8b4 b1d2 g8h6 a2a3 b4d2 c1d2 h8f8 d2h6 g7h6 e2e4 d8f6 g1f3 f6g6 f3h4 g6e4 d1e2 e4h4 e1c1 f8h8 g2g3 h4d8 f1g2 h8f8 h1e1 f8h8 d4d5 h8f8 d5e6 f7e6 e2h5 f8f7 h5h6 f7f2 g2e4 d8f6 h6f6 f2f6 e4h7 f6h6 h7e4 h6h2 e1g1 h2h8 g3g4 h8h2 g4g5 h2h8 g5g6 h8f8 g6g7 f8g8 e4h7 g8g7 g1g7 b8c6 d1f1 c6e7 f1f7 e7f5 h7g6 f5g7 f7g7 e8f8 g7h7 f8g8 h7e7 a8b8 b2b4 b8a8 c4c5 a8b8 b4b5 b8a8 a3a4 a8b8 c1c2 b8a8 c2c3 a8b8 c3d4 e6e5 d4e5 d7d6 c5d6 c7d6 e5f6 c8h3 e7g7 g8f8 g7h7 f8g8 h7h3 b8f8 f6e7 f8f1 e7d6 f1f6 d6c7 f6g6 c7b7 g6g7 b7a6 g7h7 h3h7 g8h7 a6a7 h7h8 a7b7 h8h7 a4a5 h7h8 a5a6 h8h7 a6a7 h7h8 a7a8q h8g7 a8e8 g7f6 b7c6 f6g5 b5b6 g5g4 b6b7 g4g5 b7b8q g5g4 b8b4 g4f3 b4c3 f3g4";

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
