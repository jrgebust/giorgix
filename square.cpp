#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <vector>
#include "square.h"

using namespace std;

Square::Square(int x, int y) {
	setPiece(NULL);
	setX(x);
	setY(y);
	setEnPassant(false);
	minAttWhitePiece = NULL;
	minAttBlackPiece = NULL;
}

Square::Square(Board* board, int x, int y) {
	setPiece(NULL);
	setBoard(board);
	setX(x);
	setY(y);
	setEnPassant(false);
	minAttWhitePiece = NULL;
	minAttBlackPiece = NULL;
}

Square::~Square() {
	if(getPiece()) {
		delete getPiece();
	}
}

Square::Square(const Square& sSource) {
	/* Swallow copy */	
	x = sSource.x;
	y = sSource.y;
	positionalValue = sSource.positionalValue;
	en_passant = sSource.en_passant;
	minAttWhitePiece = NULL;
	minAttBlackPiece = NULL;
}

Board* Square::getBoard() {
	return board;
}

void Square::setBoard(Board* board) {
	this->board = board;
}

Piece* Square::getPiece() {
	return piece;
}

void Square::setPiece(Piece* piece) {
	this->piece = piece;
	if(piece)
		piece->setSquare(this);
}

int Square::getPositionalValue() {
	return positionalValue;
}
void Square::setPositionalValue(int value) {
	positionalValue = value;
}

int Square::getX() {
	return x;
}

void Square::setX(int x) {
	this->x = x;
}

int Square::getY() {
	return y;
}

void Square::setY(int y) {
	this->y = y;
}

bool Square::getEnPassant() {
	return en_passant;
}

void Square::setEnPassant(bool en_passant) {
	this->en_passant = en_passant;
}

void Square::addAttackingPiece(Piece* piece) {
	if(piece) {
		if(piece->getColor() == COLOR_WHITE)
			attackingWhitePieces.push_back(piece);
		if(piece->getColor() == COLOR_BLACK)
			attackingBlackPieces.push_back(piece);
		setMinAttackingPiece(piece->getColor(), piece);
	}
}

void Square::removeAttackingPiece(Piece* piece) {
	if(piece) {
		if(piece->getColor() == COLOR_WHITE) {
			for(auto I = attackingWhitePieces.begin(); I != attackingWhitePieces.end(); I++)
				if(*I == piece) {
					attackingWhitePieces.erase(I);
					break;
				}
			//attackingWhitePieces.remove(piece);
			if(piece == minAttWhitePiece)
				setMinAttackingPiece(piece->getColor(), NULL);
		}
		if(piece->getColor() == COLOR_BLACK) {
			for(auto I = attackingBlackPieces.begin(); I != attackingBlackPieces.end(); I++)
				if(*I == piece) {
					attackingBlackPieces.erase(I);
					break;
				}
			//attackingBlackPieces.remove(piece);
			if(piece == minAttBlackPiece)
				setMinAttackingPiece(piece->getColor(), NULL);
		}
	}
}

vector<Piece *>* Square::getAttackingPieces(Color color) {
	if(color == COLOR_WHITE)
		return &attackingWhitePieces;
	if(color == COLOR_BLACK)
		return &attackingBlackPieces;
	return NULL;
}

void Square::displayAttackingPieces(Color color) {
	if(color == COLOR_WHITE) {
		cout << "#AttackingWhitePieces=[ ";
		for(auto I = attackingWhitePieces.begin(); I != attackingWhitePieces.end(); I++) {
			Piece *p = *I;
			cout << p->getLongString() << " "; 
		}
		cout << "]" << endl;
	}
	if(color == COLOR_BLACK) {
		cout << "#AttackingBlackPieces=[ ";
		for(auto I = attackingBlackPieces.begin(); I != attackingBlackPieces.end(); I++) {
			Piece *p = *I;
			cout << p->getLongString() << " "; 
		}
		cout << "]" << endl;
	}
}

string Square::getString() {
	string str = "";
	stringstream s_str;

	char c = 'a' + getX();
	s_str << c << (getY()+1); 

	return s_str.str();
}

Piece* Square::getMinAttackingPiece(Color c) {
	Piece* minPiece = (c == COLOR_WHITE) ? minAttWhitePiece : minAttBlackPiece;
	if(minPiece) {
		return minPiece;
	}
	else {
		int min = 100000;
		Piece* winner;
		vector<Piece *>* pieces =
				(c == COLOR_WHITE) ? &attackingWhitePieces : &attackingBlackPieces;
		for(auto I = pieces->begin(); I != pieces->end(); I++) {
			Piece* p = *I;
			if(p->getAbsoluteValue() < min) {
				winner = p;
				min = p->getAbsoluteValue();
			}
		}
		setMinAttackingPiece(c, winner);
		return winner;
	}
}
 
void Square::setMinAttackingPiece(Color c, Piece* piece) {
	Piece* minPiece = (c == COLOR_WHITE) ? minAttWhitePiece : minAttBlackPiece;
	if(!piece) {
		minPiece = NULL;
	}
	else if(!minPiece) {
		minPiece = piece;
	}
	else {
		if(piece->getAbsoluteValue() < minPiece->getAbsoluteValue())
			minPiece = piece;
	}
}
