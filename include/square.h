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

	bool getEnPassant();

	void addAttackingPiece(Piece* piece);
	void removeAttackingPiece(Piece* piece);
	vector<Piece*>& getAttackingPieces(Color color);
	void displayAttackingPieces(Color color);

	Piece* getMinAttackingPiece(Color c);
	void setMinAttackingPiece(Color c, Piece* piece);

	string getString();


private:
	Board* board = nullptr;
	Piece* piece = nullptr;
	vector<Piece*> attackingWhitePieces;
	vector<Piece*> attackingBlackPieces;
	int positionalValue;
	int x = 0;
	int y = 0;
	Piece* minAttWhitePiece = nullptr;
	Piece* minAttBlackPiece = nullptr;

};

#endif
