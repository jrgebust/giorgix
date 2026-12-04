// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#ifndef SQUARE_H
#define SQUARE_H

#include <vector>

#include "piece.h"

using namespace std;

class Board;
class Piece;

class Square {
public:
	Square() = default;
	Square(int x, int y);
	Square(Board* board, int x, int y);
	Square(const Square& sSource);
	~Square();

	Board* getBoard();
	void setBoard(Board* board);

	Piece* getPiece() const;
	void setPiece(Piece* piece);

	int getPositionalValue();
	void setPositionalValue(int value);

	int getX();
	void setX(int x);

	int getY();
	void setY(int y);

	void setCoordinates(int x, int y);

	bool getEnPassant();

	void addAttackingPiece(Piece* piece);
	void removeAttackingPiece(Piece* piece);
	void clearAttackingPieces();
	uint32_t getAttackingPieces(Color color);
	void displayAttackingPieces(Color color);

	Piece* getMinAttackingPiece(Color color);
	void setMinAttackingPiece(Color color, Piece* piece);

	string getString();

	uint8_t getIndex() const;
	uint64_t getBitMask() const;

private:
	Board* board = nullptr;
	Piece* piece = nullptr;
	uint8_t index;
	uint64_t bitMask;
	uint32_t attackingPieces[2]{};
	int positionalValue;
	int x = 0;
	int y = 0;
	Piece* minAttPiece[2]{};
};

#endif
