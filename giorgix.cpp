#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <signal.h>

#include "board.h"
#include "square.h"
#include "piece.h"
#include "gamestate.h"
#include "move.h"

using namespace std;

bool go;
bool force;

void my_signal_handler(int sig)
{
	if(sig == SIGSEGV)
    	cout << "SEGFAULT!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    if(sig == SIGABRT)
   		cout << "SEGABORT!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    signal(sig, my_signal_handler); // reset the signal handler for SIGSEGV
    abort();
    //exit(0);
}

//extern bool debugflag;

/******************
 * INTERFACE
 ******************/
Move* moveplayed;

int playMove(GameState* game, string move) {

	moveplayed = new Move(game->getBoard(), move);
	
	if(game->makeMove(moveplayed)) {
		//delete m;
		return -1;	
	}
	//delete m;
	return 0;
}

int main() {
	string line;

	cout.flush();

	go = true;
	force = false;

	signal(SIGSEGV, my_signal_handler);
	signal(SIGABRT, my_signal_handler);
	//debugflag = false;

	GameState* game = NULL;

	while (getline(cin, line)){
		if(line.find("protover")==0) {
			cout << "feature myname=\"Giorgix 2011.09.18\"" << endl;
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
				cout << "#Eval=" << ((game->getTurn() == COLOR_WHITE) ? game->getBoard()->getEval() : -game->getBoard()->getEval()) << endl;
				cout << "#Hash=" << game->getHash() << endl;
				cout << ((game->getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
				if(go) {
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
					if(game->getMoveOptions()->empty()) {
						if(game->getBoard()->getCheckMate()) {
							cout << "checkmated!!!" << endl;
						}
						else
							cout << "draw!!!" << endl;
					}
					else {
						game->displayMoveOptions();
						game->getBoard()->calculateEval();
						cout << "#Eval=" << ((game->getTurn() == COLOR_WHITE) ? game->getBoard()->getEval() : -game->getBoard()->getEval()) << endl;
						cout << "#Hash=" << game->getHash() << endl;
						cout << ((game->getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
					}
				}
			}
			else {
				cout << "Illegal move!!!" << endl;
				cout << "#Illegal move!!!" << endl;
			}
			
		}
		else if(line.find("force")==0) {
			force = true;
			go = false;
		}
		else if(line.find("go")==0) {
			go = true;
			force = false;
			unsigned int m = 0;
			game->calculateOptions();
			game->displayBoard();
			game->getBoard()->displayWhitePieces();
			game->getBoard()->displayBlackPieces();
			game->displayPastMoves();
			game->displayMoveOptions();
			game->getBoard()->calculateEval();
			cout << "#Eval=" << ((game->getTurn() == COLOR_WHITE) ? game->getBoard()->getEval() : -game->getBoard()->getEval()) << endl;
			cout << "#Hash=" << game->getHash() << endl;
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
			if(game->getMoveOptions()->empty()) {
				if(game->getBoard()->getCheckMate()) {
					cout << "checkmated!!!" << endl;
				}
				else
					cout << "draw!!!" << endl;
			}
			else {
				game->displayMoveOptions();
				game->getBoard()->calculateEval();
				cout << "#Eval=" << ((game->getTurn() == COLOR_WHITE) ? game->getBoard()->getEval() : -game->getBoard()->getEval()) << endl;
				cout << "#Hash=" << game->getHash() << endl;
				cout << ((game->getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
			}
		}
		else if(line.find("new")==0) {
			force = false;
			go = true;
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
			game->getRandomBitStrings();
		}
		else if(line.find("quit")==0) { 
			cout.flush();
			fflush(stdout);
			exit(0);
		}
		else if(line.find("undo")==0) {
			game->undoMove(moveplayed);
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
			
		}
		cout.flush();
		fflush(stdout);
	}
}
