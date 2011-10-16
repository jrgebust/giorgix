#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <forward_list>
#include "square.h"

using namespace std;

Square::Square(int x, int y) {
	setPiece(NULL);
	setX(x);
	setY(y);
	setEnPassant(false);
}

Square::Square(Board* board, int x, int y) {
	setPiece(NULL);
	setBoard(board);
	setX(x);
	setY(y);
	setEnPassant(false);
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
	if(piece && piece->getColor() == COLOR_WHITE)
		attackingWhitePieces.push_front(piece);
	if(piece && piece->getColor() == COLOR_BLACK)
		attackingBlackPieces.push_front(piece);
}

void Square::removeAttackingPiece(Piece* piece) {
	if(piece && piece->getColor() == COLOR_WHITE)
		attackingWhitePieces.remove(piece);
	if(piece && piece->getColor() == COLOR_BLACK)
		attackingBlackPieces.remove(piece);
}

forward_list<Piece *>* Square::getAttackingPieces(Color color) {
	if(color == COLOR_WHITE)
		return &attackingWhitePieces;
	if(color == COLOR_BLACK)
		return &attackingBlackPieces;
	return NULL;
}

void Square::displayAttackingPieces(Color color) {
	if(color == COLOR_WHITE) {
		forward_list<Piece *>::iterator i;
		cout << "#AttackingWhitePieces=[ ";
		for(i=attackingWhitePieces.begin(); i != attackingWhitePieces.end(); i++) {
			Piece *p = *i;
			cout << p->getLongString() << " "; 
		}
		cout << "]" << endl;
	}
	if(color == COLOR_BLACK) {
		forward_list<Piece *>::iterator i;
		cout << "#AttackingBlackPieces=[ ";
		for(i=attackingBlackPieces.begin(); i != attackingBlackPieces.end(); i++) {
			Piece *p = *i;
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



