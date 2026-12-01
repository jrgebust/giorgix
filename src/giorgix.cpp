// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <iomanip>
#include <signal.h>

#include "board.h"
#include "square.h"
#include "piece.h"
#include "gamestate.h"
#include "move.h"

using namespace std;

bool go;
bool force;
Move lastMove;

void my_signal_handler(int sig)
{
	if(sig == SIGSEGV)
		cout << "SEGFAULT!" << endl;
	else if(sig == SIGABRT) {
		cout << "SEGABORT!" << endl;
		abort();
	}

	// Reset the signal handler
	signal(sig, my_signal_handler); 
}

/******************
 * INTERFACE
 ******************/

bool playMove(GameState& game, const string& move) {

	Move movePlayed(game.getBoard(), move);
	lastMove = movePlayed;
	return game.makeMove(&movePlayed);
}

int updateGameInfo(GameState& game) {
	game.displayBoard();
	game.getBoard()->displayWhitePieces();
	game.getBoard()->displayBlackPieces();
	game.displayPastMoves();
	cout << "# Calculating options..." << endl;
	game.calculateOptions();
	if(game.getMoveOptions()->empty()) {
		if(game.getBoard()->getCheckMate()) {
			cout << "CHECKMATED!" << endl;
		}
		else
			cout << "DRAW!" << endl;
	} else {
		game.displayMoveOptions();
		game.getBoard()->calculateEval();
		game.calculateHashes();

		float eval = game.getTurn() == COLOR_WHITE ? game.getBoard()->getEval() : -game.getBoard()->getEval();
		cout << "# Eval=" << showpos << fixed << setprecision(2) << eval / 100.0 << noshowpos << defaultfloat << endl;
		cout << "# Hash=0x" << std::hex << game.getHashKey() << std::dec << endl;
		cout << ((game.getTurn() == COLOR_WHITE) ? "# White" : "# Black") << " to move" << endl;
	}
	return 0;
}

int main() {
	string move;

	cout.flush();

	go = true;
	force = false;

	signal(SIGSEGV, my_signal_handler);
	signal(SIGABRT, my_signal_handler);

	GameState game;

	while (getline(cin, move)){
		if(move.find("protover")==0) {
			cout << "feature myname=\"Giorgix 2026.11.30\"" << endl;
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
		}	
		else if(move.find("usermove")==0) {
			string omove;
			unsigned int moveId = 0;
			omove = move.substr(9);
			if(playMove(game, omove)) {
				updateGameInfo(game);
				if(go && !game.getMoveOptions()->empty()) {
					moveId = game.makeBestMove();
					if(moveId) {
						Move move(game.getBoard(), moveId);
						lastMove = move;
						cout << "move " << move.getString() << endl;
					}
					else {
						cout << "# Engine can't make any move!" << endl;
						continue;
					}
					updateGameInfo(game);
				}
			} else {
				cout << "# Illegal move: " << omove << endl;
			}
			
		} else if(move.find("force")==0) {
			force = true;
			go = false;
		} else if(move.find("go")==0) {
			go = true;
			force = false;
			unsigned int m = 0;
			updateGameInfo(game);
			if(!game.getMoveOptions()->empty()) {
				m = game.makeBestMove();
				if(m) {
					Move move(game.getBoard(), m);
					cout << "move " << move.getString() << endl;
				}
				else {
					cout << "# Engine can't make any move!" << endl;
					continue;
				}
				updateGameInfo(game);
			}
		} else if(move.find("new")==0) {
			force = false;
			go = true;
			game = GameState{};
			game.getRandomBitStrings();
			updateGameInfo(game);
		} else if(move.find("quit")==0) {
			cout.flush();
			fflush(stdout);
			exit(0);
		} else if(move.find("undo")==0) {
			game.undoMove(&lastMove);
			updateGameInfo(game);
		}

		cout.flush();
		fflush(stdout);
	}
}
