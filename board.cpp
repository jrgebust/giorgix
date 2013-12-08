#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <vector>
#include "board.h"
#include "square.h"
#include "piece.h"
#include "gamestate.h"

using namespace std;

Board::Board() {
	//set Squares;
	for(int i=0;i<MAX_WIDTH;i++)
		for(int j=0;j<MAX_HEIGHT;j++)
			setSquare(new Square(i,j), i, j);
	setEval(0);
}

Board::~Board() {
	for(int i=0;i<MAX_WIDTH;i++)
		for(int j=0;j<MAX_HEIGHT;j++) 
			if(getSquare(i,j)) 
				delete getSquare(i,j);
}

void Board::addPiece(Piece* piece) {
	if(piece && piece->getColor() == COLOR_WHITE)
		whitePieces.push_back(piece);
	if(piece && piece->getColor() == COLOR_BLACK)
		blackPieces.push_back(piece);
}

void Board::removePiece(Piece* piece) {
	if(piece && piece->getColor() == COLOR_WHITE) {
		for(auto I = whitePieces.begin(); I != whitePieces.end(); I++)
			if(*I == piece) {
				whitePieces.erase(I);
				break;
			}
		//whitePieces.remove(piece);
	}
	if(piece && piece->getColor() == COLOR_BLACK) {
		for(auto I = blackPieces.begin(); I != blackPieces.end(); I++)
			if(*I == piece) {
				blackPieces.erase(I);
				break;
			}
		//blackPieces.remove(piece);
	}
}

void Board::displayWhitePieces() {
	cout << "#WhitePieces=[ ";
	for(auto I = whitePieces.begin(); I != whitePieces.end(); I++) {
		Piece *p = *I;
		cout << p->getString() << " "; 
	}
	cout << "]" << endl; 
}

void Board::displayBlackPieces() {
	cout << "#BlackPieces=[ ";
	for(auto I = blackPieces.begin(); I != blackPieces.end(); I++) {
		Piece *p = *I;
		cout << p->getString() << " "; 
	}
	cout << "]" << endl; 
}

vector<Piece *>* Board::getPieces(Color color) {
	if(color == COLOR_WHITE)
		return &whitePieces;
	if(color == COLOR_BLACK)
		return &blackPieces;
	return NULL;
}

Piece* Board::getKing(Color color) {
	if(color == COLOR_WHITE)
		return this->whiteKing;
	else
		return this->blackKing;
}

void Board::setKing(Color color, Piece* king) {
	if(color == COLOR_WHITE)
		whiteKing = king;
	else
		blackKing = king;
}


GameState* Board::getGameState() {
	return gameState;
}

void Board::setGameState(GameState* gameState) {
	this->gameState = gameState;
}

int Board::getEval() {
	return eval;
}

void Board::setEval(int eval) {
	this->eval = eval;
}

int Board::calculateEval() {
	int centipawns = 0;
	
	if(getCheckMate()) {
		setEval(-MAX_EVAL);
		return getEval();
	}
	else if(getDraw()) {
		setEval(0);
		return getEval();
	}
	else {

		if(getGameState()->getShortCastle(getGameState()->getTurn())) {
			centipawns+=6;
		}
		if(getGameState()->getLongCastle(getGameState()->getTurn())) {
			centipawns+=5;
		}

		if(getGameState()->getShortCastle(getGameState()->getOppTurn())) {
			centipawns-=6;
		}
		if(getGameState()->getLongCastle(getGameState()->getOppTurn())) {
			centipawns-=5;
		}

		/*Piece* king = NULL;
		int kingx, kingy;

		king = getKing(COLOR_WHITE);
		kingx = king->getSquare()->getX();
		kingy = king->getSquare()->getY();

		if(king->getMoves() > 0) {
			int kingsafety = 0;
			if(getSquare(kingx,kingy+1) && getSquare(kingx,kingy+1)->getPiece() && getSquare(kingx,kingy+1)->getPiece()->getType() == TYPE_PAWN)
				kingsafety+= 30;
			if(getSquare(kingx-1,kingy+1) && getSquare(kingx-1,kingy+1)->getPiece() && getSquare(kingx-1,kingy+1)->getPiece()->getType() == TYPE_PAWN)
				kingsafety+= 25;
			if(getSquare(kingx+1,kingy+1) && getSquare(kingx+1,kingy+1)->getPiece() && getSquare(kingx+1,kingy+1)->getPiece()->getType() == TYPE_PAWN)
				kingsafety+= 25;

			if(getGameState()->getTurn() == COLOR_WHITE) {
				centipawns+=kingsafety;
			}
			else {
				centipawns-=kingsafety;
			}
		}
	
		king = getKing(COLOR_BLACK);
		kingx = king->getSquare()->getX();
		kingy = king->getSquare()->getY();

		if(king->getMoves() > 0) {
			int kingsafety = 0;
			if(getSquare(kingx,kingy-1) && getSquare(kingx,kingy-1)->getPiece() && getSquare(kingx,kingy-1)->getPiece()->getType() == TYPE_PAWN)
				centipawns-= 30;
			if(getSquare(kingx-1,kingy-1) && getSquare(kingx-1,kingy-1)->getPiece() && getSquare(kingx-1,kingy-1)->getPiece()->getType() == TYPE_PAWN)
				centipawns-= 25;
			if(getSquare(kingx+1,kingy-1) && getSquare(kingx+1,kingy-1)->getPiece() && getSquare(kingx+1,kingy-1)->getPiece()->getType() == TYPE_PAWN)
				centipawns-= 25;

			if(getGameState()->getTurn() == COLOR_BLACK) {
				centipawns+=kingsafety;
			}
			else {
				centipawns-=kingsafety;
			}
		}*/
		
		int bishops=0;

		for(auto I = whitePieces.begin(); I != whitePieces.end(); I++) {
			Piece *p = *I;
			//material
			if(getGameState()->getTurn() == COLOR_WHITE) {
				centipawns+= p->getAbsoluteValue();
				centipawns+= p->getPond();
			}
			else {
				centipawns-= p->getAbsoluteValue();
				centipawns-= p->getPond();
			}

			if(p->getType() == TYPE_BISHOP)
				bishops++;
		}
		if(bishops == 2 && getGameState()->getTurn() == COLOR_WHITE)
			centipawns+=20;
		else if (bishops == 2 && getGameState()->getOppTurn() == COLOR_WHITE)
			centipawns-=20;

		bishops = 0;
		
		for(auto I = blackPieces.begin(); I != blackPieces.end(); I++) {
			Piece *p = *I;
			//material
			if(getGameState()->getTurn() == COLOR_BLACK) {
				centipawns+= p->getAbsoluteValue();
				centipawns+= p->getPond();
			}
			else {
				centipawns-= p->getAbsoluteValue();
				centipawns-= p->getPond();
			}

			if(p->getType() == TYPE_BISHOP)
				bishops++;
		}
		
		if(bishops == 2 && getGameState()->getTurn() == COLOR_BLACK)
			centipawns+=20;
		else if (bishops == 2 && getGameState()->getOppTurn() == COLOR_BLACK)
			centipawns-=20;
			
		setEval(centipawns);
		return getEval();
	}
}

bool Board::getCheckMate() {
	if(getGameState()->getMoveOptions()->empty()) {
		if(!getKing(getGameState()->getTurn())->getSquare()->getAttackingPieces(getGameState()->getOppTurn())->empty()) {
			return true;
		}
	}
	return false;
}

bool Board::getDraw() {
	if(getGameState()->getMoveOptions()->empty()) {
		if(getKing(getGameState()->getTurn())->getSquare()->getAttackingPieces(getGameState()->getOppTurn())->empty()) {
			return true;
		}
	}
	return false;
}

Square* Board::getSquare(int x, int y) {
	if (x >= 0 && x < MAX_WIDTH && y >= 0 && y < MAX_HEIGHT) {
		return square[x][y];
	}
	else {
		return NULL;
	}
}

void Board::setSquare(Square* s, int x, int y) {
	if(s)
		s->setBoard(this);
	square[x][y] = s;	
}

int Board::getHash() {
	//TODO: implement
	return 0;
}

void Board::display() {
	cout << "#  --------------------------------" << endl;

	for(int j=MAX_HEIGHT-1;j>=0;j--) {
		const char c = (char)(j+0x31);
		cout << "#" << c << " ";
		for(int i=0;i<MAX_WIDTH;i++) {			
			if(getSquare(i,j)->getPiece() != NULL) {
				cout << "|" << getSquare(i,j)->getPiece()->getString() << "|";
			}
			else {
				cout << "|--|";
			}
		}
		cout << endl;
	}

	cout << "#  --------------------------------" << endl;
	cout << "#    a   b   c   d   e   f   g   h" << endl;
}

void Board::setInitialPosition() {

	//set Pawns
	for(int i=0;i<MAX_WIDTH;i++) {
		getSquare(i, 1)->setPiece(new Pawn(getSquare(i, 1), COLOR_WHITE));
	}
	for(int i=0;i<MAX_WIDTH;i++) {
		getSquare(i, 6)->setPiece(new Pawn(getSquare(i, 6), COLOR_BLACK));
	}

	//Get Kings
	setKing(COLOR_WHITE, new King(getSquare(4, 0), COLOR_WHITE));
	setKing(COLOR_BLACK, new King(getSquare(4, 7), COLOR_BLACK));

	//Rest of pieces
	getSquare(0, 0)->setPiece(new Rook(getSquare(0, 0), COLOR_WHITE));
	getSquare(1, 0)->setPiece(new Knight(getSquare(1, 0), COLOR_WHITE));
	getSquare(2, 0)->setPiece(new Bishop(getSquare(2, 0), COLOR_WHITE));
	getSquare(3, 0)->setPiece(new Queen(getSquare(3, 0), COLOR_WHITE));
	getSquare(4, 0)->setPiece(getKing(COLOR_WHITE));
	getSquare(5, 0)->setPiece(new Bishop(getSquare(5, 0), COLOR_WHITE));
	getSquare(6, 0)->setPiece(new Knight(getSquare(6, 0), COLOR_WHITE));
	getSquare(7, 0)->setPiece(new Rook(getSquare(7, 0), COLOR_WHITE));

	getSquare(0, 7)->setPiece(new Rook(getSquare(0, 7), COLOR_BLACK));
	getSquare(1, 7)->setPiece(new Knight(getSquare(1, 7), COLOR_BLACK));
	getSquare(2, 7)->setPiece(new Bishop(getSquare(2, 7), COLOR_BLACK));
	getSquare(3, 7)->setPiece(new Queen(getSquare(3, 7), COLOR_BLACK));
	getSquare(4, 7)->setPiece(getKing(COLOR_BLACK));
	getSquare(5, 7)->setPiece(new Bishop(getSquare(5, 7), COLOR_BLACK));
	getSquare(6, 7)->setPiece(new Knight(getSquare(6, 7), COLOR_BLACK));
	getSquare(7, 7)->setPiece(new Rook(getSquare(7, 7), COLOR_BLACK));


/*	setKing(COLOR_WHITE, new King(getSquare(0, 0), COLOR_WHITE));
	setKing(COLOR_BLACK, new King(getSquare(7, 7), COLOR_BLACK));
	getSquare(0, 0)->setPiece(getKing(COLOR_WHITE));
	getSquare(7, 7)->setPiece(getKing(COLOR_BLACK));
	getSquare(1, 3)->setPiece(new Queen(getSquare(1, 3), COLOR_BLACK));
	getSquare(2, 5)->setPiece(new Queen(getSquare(2, 5), COLOR_BLACK));*/
}

void Board::setRandomPosition() {
	int rx, ry;
	
	//set White Rook
	do {
		rx = rand() % MAX_WIDTH;
		ry = rand() % MAX_HEIGHT;
		getSquare(rx, ry)->setPiece(new Rook(getSquare(rx, ry), COLOR_WHITE));
	} while (getSquare(rx, ry)->getPiece());
	
	//set Black Knight
	do {
		rx = rand() % MAX_WIDTH;
		ry = rand() % MAX_HEIGHT;
		getSquare(rx, ry)->setPiece(new Knight(getSquare(rx, ry), COLOR_BLACK));
	} while (getSquare(rx, ry)->getPiece());
	
	//set Black Pawn
	do {
		rx = rand() % MAX_WIDTH;
		ry = (rand() % (MAX_HEIGHT-2)) + 1;
		getSquare(rx, ry)->setPiece(new Pawn(getSquare(rx, ry), COLOR_BLACK));
	} while (getSquare(rx, ry)->getPiece());

	//set White King
	do {
		rx = rand() % MAX_WIDTH;
		ry = rand() % MAX_HEIGHT;
		setKing(COLOR_WHITE, new King(getSquare(rx, ry), COLOR_WHITE));
		getSquare(rx, ry)->setPiece(getKing(COLOR_WHITE));
	} while (getSquare(rx, ry)->getPiece());
	
	//set Black King
	do {
		rx = rand() % MAX_WIDTH;
		ry = rand() % MAX_HEIGHT;
		setKing(COLOR_BLACK, new King(getSquare(rx, ry), COLOR_BLACK));
		getSquare(rx, ry)->setPiece(getKing(COLOR_BLACK));
	} while (getSquare(rx, ry)->getPiece());
}
