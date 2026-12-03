// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#ifndef MOVE_H
#define MOVE_H

#include <string>
#include <vector>
#include <array>

using namespace std;

enum Promotion { PROMOTION_NONE, PROMOTION_BISHOP, PROMOTION_KNIGHT, PROMOTION_ROOK, PROMOTION_QUEEN };

class Piece;
class Square;
class Board;

struct AffectedSquares {
	std::array<Square*, 4> squares;
	std::size_t count = 0;

	void push_back(Square* s) {
		squares[count++] = s;
	}

	auto begin() const {
		return squares.cbegin();
	}

	auto end() const {
		return squares.cbegin() + count;
	}

	std::size_t size() const {
		return count;
	}
};

class Move {
public:
	Move(Square* oldSquare, Square* newSquare);
	Move(Square* oldSquare, Square* newSquare, Promotion promotion);
	Move(Board* board, string movestr);
	Move(Board* board, unsigned short id);

	Move() = default;

	bool operator < (Move*& m);

	static Square* getOldSquare(Board* b, unsigned int moveId);
	static Square* getNewSquare(Board* b, unsigned int moveId);
	static string getString(unsigned int moveId);

	Piece* makeMove();
	void undoMove();

	Promotion getPromotion();
	void setPromotion(Promotion promotion);

	Piece* getPiece();
	void setPiece(Piece* piece);

	Piece* getCaptured();
	void setCaptured(Piece* piece);

	Square* getEnPassant();
	void setEnPassant(Square* square);

	bool isEnPassantCapture();
	bool isCastling();
	AffectedSquares getAffectedSquares();

	Piece* getPromoted();
	void setPromoted(Piece* piece);

	bool getConsumed();
	void setConsumed(bool consumed);

	int getEval();
	void setEval(int eval);

	Square* getOldSquare();
	void setOldSquare(Square* square);

	Square* getNewSquare();
	void setNewSquare(Square* square);

	unsigned int getId();
	void setId(unsigned int id);

	string getString();

private:
	Promotion promotion;
	Piece* piece;
	Piece* captured;
	Piece* promoted;
	bool consumed;
	Square* oldSquare;
	Square* newSquare;
	Square* enPassant;
	unsigned int id;
	int eval;
};



#endif

