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

	s_str << "e2e4 b8c6 f1c4 c6e5 c4b3 g8f6 f2f4 e5c6 e4e5 f6g8 g1f3 e7e6 e1g1 c6a5 b3a4 f8b4 c2c3 b4f8 d2d4 c7c5 d4d5 d8e7 d5d6 e7d8 b2b4 c5b4 c3b4 d8b6 g1h1 a5c6 a2a3 c6b4 a3b4 b6b4 c1d2 b4c4 b1c3 f7f6 e5f6 g8f6 a4b3 c4d3 f3e5 d3d6 c3b5 d6c5 b3c4 d7d6 e5d3 c5c4 d1b1 c8d7";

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
