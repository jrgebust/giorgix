// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#ifndef BOARD_H
#define BOARD_H

#include "square.h"
#include "piece.h"

#include <memory>
#include <vector>
#include <array>

#include "constants.h"

using namespace std;

class GameState;	
class Piece;
class King;

class Board {
public:
	template<typename T> T& createPiece(int x, int y, Color color, int id = -1);

	Board();
	~Board();
	void reset();
	void addPiece(Piece* piece);
	void removePiece(Piece* piece);
	void displayWhitePieces() const;
	void displayBlackPieces() const;

	King* getKing(Color color) const;
	void setKing(Color color, King& king);

	const std::vector<Piece*>& getPieces(Color color) const;
	Piece* getPieceById(uint8_t id) const;
	void setPieceById(Piece* piece);

	GameState* getGameState() const;
	void setGameState(GameState& gameState);
	int getEval() const;
	void setEval(int eval);
	int calculateEval();
	Square* getSquare(int x, int y);
	const Square* getSquare(int x, int y) const;
	Square* getSquareByIndex(uint8_t index) const;
	int getHash() const;
	void display() const;
	void setInitialPosition();

	bool getCheckMate();
	bool getDraw();
private:
	Square square[MAX_WIDTH][MAX_HEIGHT];

	vector<unique_ptr<Piece>> ownedPieces;

	vector<Piece*> whitePieces;
	vector<Piece*> blackPieces;
	GameState* gameState = nullptr;
	int eval;
	King* whiteKing = nullptr;
	King* blackKing = nullptr;

	uint8_t nextPieceId = 0;
	std::array<Square*, 64> squaresByIndex{};
	std::array<Piece*, 32> piecesById{};
};

#endif
