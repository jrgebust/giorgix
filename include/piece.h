// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#ifndef PIECE_H
#define PIECE_H

#include <string>
#include <vector>
#include <cstdint>

#include "constants.h"

using namespace std;

enum Color { COLOR_WHITE, COLOR_BLACK };
enum PieceType { TYPE_PAWN, TYPE_KNIGHT, TYPE_BISHOP, TYPE_ROOK, TYPE_QUEEN, TYPE_KING };

class Square;
class Move;

class Piece {
public:

	Piece(Color color, PieceType type);
	Piece(Square* square, Color color, PieceType type);

	virtual ~Piece() = default;

	Color getColor() const;
	void setColor(Color color);
	Color getOppColor() const;

	int getMoves();
	void setMoves(int moves);

	PieceType getType() const;
	void setType(PieceType type);

	int	getAbsoluteValue() const;
	void setAbsoluteValue(int value);

	int getPositionalValue() const;
	void setPositionalValue(int value);

	Square* getSquare() const;
	void setSquare(Square* square);

	void addAttackedSquares(Square* square);
	void removeAttackedSquares(Square* square);
	void clearAttackedSquares();
	uint64_t getAttackedSquares();

	void addMoveOptions(unsigned int move);
	void removeMoveOptions(unsigned int move);
	void clearMoveOptions();
	vector<unsigned int>* getMoveOptions();

	void displayMoveOptions();
	void displayAttackedSquares();

	virtual void calculate() = 0;
	virtual void update(Move* m) = 0;
	int getPond() const;
	int getPond(int x, int y) const;

	uint8_t getId() const;
	void setId(uint8_t id);
	uint32_t getBitMask() const;

	string getString();
	string getFENString();
	string getLongString();

protected:
	const int (*pondTable)[MAX_WIDTH];

private:
	Color color;
	PieceType type;
	int absoluteValue;
	int positionalValue;
	Square* currentSquare;
	uint8_t id;
	uint32_t bitMask;
	uint64_t attackedSquares = 0;
	vector<unsigned int> moveOptions;
	int moves;
};

class Pawn : public Piece {
public:
	Pawn(Color color);
	Pawn(Square* square, Color color);
	void calculate();
	void calculateInternal(bool rebuildAttacks);
	void update(Move* m);
	int getPond();
	int getPond(int x, int y);
};

class Knight : public Piece {
public:
	Knight(Color color);
	Knight(Square* square, Color color);
	void calculate();
	void update(Move* m);
};

class Bishop : public Piece {
public:
	Bishop(Color color);
	Bishop(Square* square, Color color);
	void calculate();
	void update(Move* m);
};

class Rook : public Piece {
public:
	Rook(Color color);
	Rook(Square* square, Color color);
	void calculate();
	void update(Move* m);
};

class Queen : public Piece {
public:
	Queen(Color color);
	Queen(Square* square, Color color);
	void calculate();
	void update(Move* m);
};

class King : public Piece {
public:
	King(Color color);
	King(Square* square, Color color);
	void calculate();
	void update(Move* m);
};

#endif
