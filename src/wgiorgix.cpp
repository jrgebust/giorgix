#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>

#include "board.h"
#include "square.h"
#include "piece.h"
#include "gamestate.h"
#include "move.h"

using namespace std;

/******************
 * INTERFACE
 ******************/

//TODO: implement play function
int play(string &omove, string &move) {
	char t;
	stringstream s,r;
	string ts;
	move = omove;
	t = move.at(1);
	s << (9 - atoi(&t));
	ts = s.str();	
	move.replace(1,1,ts);
	t = move.at(3);
	r << (9 - atoi(&t));
	ts = r.str();
	move.replace(3,1,ts);
	return 0;
}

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
		cout << "#Hash=" << game->getHashKey() << endl;
		cout << ((game->getTurn() == COLOR_WHITE) ? "#White" : "#Black") << " to move" << endl;
	}
	return 0;
}

int main() {
	string line;

	cout.flush();


	GameState* game = new GameState();
	game->getRandomBitStrings();
	cout << "***********************************************************" << endl;
	updateGameInfo(game);
	cout << "***********************************************************" << endl;
	cout << "It's your turn!... type your move..." << endl;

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
