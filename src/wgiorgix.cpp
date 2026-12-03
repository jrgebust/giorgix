// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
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

bool playMove(GameState& game, Move& move) {
	return game.makeMove(&move);
}

void setPosition(GameState& game, const string& moveList, bool display=true) {
	string move;
	stringstream moveListStream(moveList);

	game.calculateOptions();
	if(display) {
		game.displayBoard();
		game.getBoard()->displayWhitePieces();
		game.getBoard()->displayBlackPieces();
		game.displayPastMoves();
		game.displayMoveOptions();
	}

	game.getBoard()->calculateEval();

	while (getline(moveListStream, move, ' ')) {
		Move m(game.getBoard(), move);
		if(playMove(game, m)) {
			game.addPastMoves(m.getId());
			game.calculateOptions();
			if(display) {
				game.displayBoard();
				game.getBoard()->displayWhitePieces();
				game.getBoard()->displayBlackPieces();
				game.displayPastMoves();
				game.displayMoveOptions();
			}

			game.getBoard()->calculateEval();

			if(display) {
				cout << "# Eval=" << game.getBoard()->getEval() << endl;
				cout << ((game.getTurn() == COLOR_WHITE) ? "# White" : "# Black") << " to move" << endl;
			}
		}
	}
}

int updateGameInfo(GameState& game) {
	game.calculateOptions();
	game.displayBoard();
	game.getBoard()->displayWhitePieces();
	game.getBoard()->displayBlackPieces();
	game.displayPastMoves();
	if(game.getMoveOptions()->empty()) {
		if(game.getBoard()->getCheckMate()) {
			cout << "CHECKMATED!" << endl;
		}
		else
			cout << "DRAW!" << endl;
	}
	else {
		game.displayMoveOptions();
		game.getBoard()->calculateEval();
		float eval = game.getTurn() == COLOR_WHITE ? game.getBoard()->getEval() : -game.getBoard()->getEval();
		cout << "# Eval=" << showpos << fixed << setprecision(2) << eval / 100.0 << noshowpos << defaultfloat << endl;		cout << "#Hash=" << game.getHashKey() << endl;
		cout << ((game.getTurn() == COLOR_WHITE) ? "# White" : "# Black") << " to move" << endl;
	}
	return 0;
}

int main() {
	string move;

	cout.flush();

	GameState game;

	game.getRandomBitStrings();
	cout << "***********************************************************" << endl;
	updateGameInfo(game);
	cout << "***********************************************************" << endl;
	cout << "It's your turn!... type your move..." << endl;

	while(getline(cin, move)){
		if((move.length() <=5) && (move.length() >=4)) {
			Move m(game.getBoard(), move);
			if(playMove(game, m)) {
				game.addPastMoves(m.getId());
				cout << endl << "You moved: " << move << endl;
				cout << "***********************************************************" << endl;
				updateGameInfo(game);
				cout << "***********************************************************" << endl;		
				cout << "The engine is thinking............" << endl << endl;
				auto moveEngId = game.makeBestMove();
				if(moveEngId) {
					game.addPastMoves(moveEngId);
					cout << endl << "The engine moved: " << Move::getString(moveEngId) << endl;
				}
				cout << "***********************************************************" << endl;
				updateGameInfo(game);
				cout << "***********************************************************" << endl;
				cout << "It's your turn!... type your move..." << endl;
			} else {
				cout << "Illegal move!!!" << endl;
			}
		}
	}
}
