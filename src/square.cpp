// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <bit>

#include "square.h"
#include "board.h"
#include "gamestate.h"
#include "constants.h"

using namespace std;

Square::Square(int x, int y) {
	setPiece(nullptr);
	setX(x);
	setY(y);
	minAttPiece[COLOR_WHITE] = nullptr;
	minAttPiece[COLOR_BLACK] = nullptr;
	index = y * 8 + x;
	bitMask = uint64_t{1} << index;
}

Square::Square(Board* board, int x, int y) {
	setPiece(nullptr);
	setBoard(board);
	setX(x);
	setY(y);
	minAttPiece[COLOR_WHITE] = nullptr;
	minAttPiece[COLOR_BLACK] = nullptr;
	index = y * 8 + x;
	bitMask = uint64_t{1} << index;
}

Square::~Square() = default;

Square::Square(const Square& sSource) {
	// Swallow copy
	x = sSource.x;
	y = sSource.y;
	positionalValue = sSource.positionalValue;
	minAttPiece[COLOR_WHITE] = nullptr;
	minAttPiece[COLOR_BLACK] = nullptr;
	index = y * 8 + x;
	bitMask = uint64_t{1} << index;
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
	index = y * 8 + x;
	bitMask = uint64_t{1} << index;
}

int Square::getY() {
	return y;
}

void Square::setY(int y) {
	this->y = y;
	index = y * 8 + x;
	bitMask = uint64_t{1} << index;
}

void Square::setCoordinates(int x, int y) {
	this->x = x;
	this->y = y;

	index = y * 8 + x;
	bitMask = uint64_t{1} << index;
}

uint64_t Square::getBitMask() const {
    return bitMask;
}

bool Square::getEnPassant() {
    return getBoard()->getGameState()->getSquareEnPassant() == this;
}

void Square::addAttackingPiece(Piece* piece) {
	if(!piece)
		return;

	const auto color = piece->getColor();
	auto& pieces = attackingPieces[color];
    auto& minPiece = minAttPiece[color];

	pieces |= piece->getBitMask();

	if (has_single_bit(pieces) || (minPiece && piece->getAbsoluteValue() < minPiece->getAbsoluteValue())) {
		minPiece = piece;
    }
}

void Square::removeAttackingPiece(Piece* piece) {
	if(!piece)
		return;

	const auto color = piece->getColor();

	attackingPieces[color] &= ~piece->getBitMask();

	if (minAttPiece[color] == piece)
        minAttPiece[color] = nullptr;
}

uint32_t Square::getAttackingPieces(Color color) {
    return attackingPieces[color];
}

void Square::displayAttackingPieces(Color color) {
	cout << (color == COLOR_WHITE ? "#AttackingWhitePieces=[ " : "#AttackingBlackPieces=[ ");

	uint32_t mask = attackingPieces[color];

	while (mask) {
        auto id = countr_zero(mask);
        mask &= mask - 1;

        Piece* p = board->getPieceById(id);
        cout << p->getLongString() << " ";
    }

    cout << "]" << endl;
}

void Square::clearAttackingPieces() {
	attackingPieces[COLOR_WHITE] = 0;
	attackingPieces[COLOR_BLACK] = 0;

	minAttPiece[COLOR_WHITE] = nullptr;
    minAttPiece[COLOR_BLACK] = nullptr;
}

string Square::getString() {
	string str = "";
	stringstream s_str;

	char c = 'a' + getX();
	s_str << c << (getY()+1); 

	return s_str.str();
}

Piece* Square::getMinAttackingPiece(Color color) {
	auto& minPiece = minAttPiece[color];

	if (minPiece)
        return minPiece;

	uint32_t mask = attackingPieces[color];

	while (mask) {
        auto id = countr_zero(mask);
        mask &= mask - 1;

        Piece* p = board->getPieceById(id);

        if (!minPiece || p->getAbsoluteValue() < minPiece->getAbsoluteValue()) {
            minPiece = p;
        }
    }

    return minPiece;
}
 
void Square::setMinAttackingPiece(Color color, Piece* piece) {
	auto& minPiece = minAttPiece[color];

	if(!piece) {
		minPiece = nullptr;
	} else if(!minPiece || piece->getAbsoluteValue() < minPiece->getAbsoluteValue()) {
		minPiece = piece;
	}
}

uint8_t Square::getIndex() const {
    return index;
}
