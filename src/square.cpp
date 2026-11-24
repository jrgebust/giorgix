#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <vector>
#include "square.h"
#include "board.h"
#include "gamestate.h"

#include "constants.h"

using namespace std;

Square::Square(int x, int y) {
	setPiece(nullptr);
	setX(x);
	setY(y);
	minAttWhitePiece = nullptr;
	minAttBlackPiece = nullptr;
}

Square::Square(Board* board, int x, int y) {
	setPiece(nullptr);
	setBoard(board);
	setX(x);
	setY(y);
	minAttWhitePiece = nullptr;
	minAttBlackPiece = nullptr;
}

Square::~Square() = default;

Square::Square(const Square& sSource) {
	/* Swallow copy */	
	x = sSource.x;
	y = sSource.y;
	positionalValue = sSource.positionalValue;
	minAttWhitePiece = nullptr;
	minAttBlackPiece = nullptr;
}

Board* Square::getBoard() {
	return board;
}

void Square::setBoard(Board* board) {
	this->board = board;
}

Piece* Square::getPiece() const {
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
    return getBoard()->getGameState()->getSquareEnPassant() == this;
}

void Square::addAttackingPiece(Piece* piece) {
	if(!piece)
		return;

	const bool white = piece->getColor() == COLOR_WHITE;

	auto& pieces = white ? attackingWhitePieces : attackingBlackPieces;
	auto& minPiece = white ? minAttWhitePiece : minAttBlackPiece;

	pieces.push_back(piece);

	if (pieces.size() == 1 || (minPiece && piece->getAbsoluteValue() < minPiece->getAbsoluteValue())) {
        minPiece = piece;
    }
}

void Square::removeAttackingPiece(Piece* piece) {
	if(!piece)
		return;

	const bool white = piece->getColor() == COLOR_WHITE;

	auto& pieces = white ? attackingWhitePieces : attackingBlackPieces;
    auto& minPiece = white ? minAttWhitePiece : minAttBlackPiece;

	std::erase(pieces, piece);

	if (minPiece == piece)
        minPiece = nullptr;
}

vector<Piece *>* Square::getAttackingPieces(Color color) {
	if(color == COLOR_WHITE)
		return &attackingWhitePieces;
	if(color == COLOR_BLACK)
		return &attackingBlackPieces;
	return nullptr;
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
	const bool white = c == COLOR_WHITE;

    auto& minPiece = white ? minAttWhitePiece : minAttBlackPiece;

	if (minPiece)
        return minPiece;

    const auto& pieces = white ? attackingWhitePieces : attackingBlackPieces;

    for (auto p : pieces) {
        if (!minPiece || p->getAbsoluteValue() < minPiece->getAbsoluteValue()) {
            minPiece = p;
        }
    }

    return minPiece;
}
 
void Square::setMinAttackingPiece(Color c, Piece* piece) {
	Piece*& minPiece = (c == COLOR_WHITE) ? minAttWhitePiece : minAttBlackPiece;
	if(!piece) {
		minPiece = nullptr;
	} else if(!minPiece || piece->getAbsoluteValue() < minPiece->getAbsoluteValue()) {
		minPiece = piece;
	}
}
