// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cassert>
#include <algorithm>

#include "board.h"
#include "square.h"
#include "piece.h"
#include "gamestate.h"

using namespace std;

Board::Board() {
    for (int x = 0; x < MAX_WIDTH; ++x) {
        for (int y = 0; y < MAX_HEIGHT; ++y) {
            square[x][y].setBoard(this);
            square[x][y].setX(x);
            square[x][y].setY(y);
        }
    }

	setEval(0);
}

Board::~Board() = default;

void Board::reset() {
    for (int x = 0; x < MAX_WIDTH; ++x) {
        for (int y = 0; y < MAX_HEIGHT; ++y) {
            Square* s = getSquare(x, y);

            // Remove piece occupancy
            s->setPiece(nullptr);

            // Clear cached attacking pieces
            s->getAttackingPieces(COLOR_WHITE).clear();
            s->getAttackingPieces(COLOR_BLACK).clear();

            // Clear cached minimum attackers
            s->setMinAttackingPiece(COLOR_WHITE, nullptr);
            s->setMinAttackingPiece(COLOR_BLACK, nullptr);
        }
    }

    whitePieces.clear();
    blackPieces.clear();

    whiteKing = nullptr;
    blackKing = nullptr;

    // Destroy all pieces after clearing references
    ownedPieces.clear();

    eval = 0;
}

void Board::addPiece(Piece* piece) {
	assert(piece != nullptr);

	auto& pieces = (piece->getColor() == COLOR_WHITE) ? whitePieces : blackPieces;
	pieces.push_back(piece);
}

void Board::removePiece(Piece* piece) {
	if(!piece)
		return;

	auto& pieces = (piece->getColor() == COLOR_WHITE) ? whitePieces : blackPieces;

	std::erase(pieces, piece);
}

void Board::displayWhitePieces() const {
	cout << "# WhitePieces=[ ";
	for(const auto& piece : whitePieces) {
		cout << piece->getString() << " "; 
	}
	cout << "]" << endl; 
}

void Board::displayBlackPieces() const {
	cout << "# BlackPieces=[ ";
	for(const auto& piece : blackPieces) {
		cout << piece->getString() << " "; 
	}
	cout << "]" << endl; 
}

const std::vector<Piece*>& Board::getPieces(Color color) const {
	return color == COLOR_WHITE ? whitePieces : blackPieces;
}

King* Board::getKing(Color color) const {
	return color == COLOR_WHITE ? whiteKing : blackKing;
}

void Board::setKing(Color color, King& king) {
	if(color == COLOR_WHITE)
		whiteKing = &king;
	else
		blackKing = &king;
}

GameState* Board::getGameState() const {
	return gameState;
}

void Board::setGameState(GameState& gameState) {
	this->gameState = &gameState;
}

int Board::getEval() const {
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
	} else if(getDraw()) {
		setEval(0);
		return getEval();
	}
	else {

		// Evaluate castle rights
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
		
		int bishops=0;

		// Evaluate white pieces values and their position values
		for(const auto& p : whitePieces) {
			//Material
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

		// Evaluate white bishop pair if exists
		if(bishops == 2) {
			if(getGameState()->getTurn() == COLOR_WHITE)
				centipawns+=20;
			else if(getGameState()->getOppTurn() == COLOR_WHITE)
				centipawns-=20;
		}

		bishops = 0;
		
		// Evaluate white pieces values and their position values
		for(const auto& p : blackPieces) {
			//Material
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
		
		// Evaluate black bishop pair if exists
		if(bishops == 2) {
			if(getGameState()->getTurn() == COLOR_BLACK)
				centipawns+=20;
			else if(getGameState()->getOppTurn() == COLOR_BLACK)
				centipawns-=20;
		}
			
		setEval(centipawns);

		return centipawns;
	}
}

bool Board::getCheckMate() {
	return getGameState()->getMoveOptions()->empty() &&
		!getKing(getGameState()->getTurn())->getSquare()->getAttackingPieces(getGameState()->getOppTurn()).empty();
}

bool Board::getDraw() {
	return getGameState()->getMoveOptions()->empty() &&
		getKing(getGameState()->getTurn())->getSquare()->getAttackingPieces(getGameState()->getOppTurn()).empty();
}

Square* Board::getSquare(int x, int y) {
	if (x >= 0 && x < MAX_WIDTH && y >= 0 && y < MAX_HEIGHT)
		return &square[x][y];

	return nullptr;
}

const Square* Board::getSquare(int x, int y) const {
	if (x >= 0 && x < MAX_WIDTH && y >= 0 && y < MAX_HEIGHT)
		return &square[x][y];

	return nullptr;
}

int Board::getHash() const {
	// TODO: implement
	return 0;
}

void Board::display() const {
	cout << "#   --------------------------------" << endl;

	for(int j = MAX_HEIGHT-1; j >= 0; j--) {
		const char c = (char)(j+0x31);
		cout << "# " << c << " ";
		for(int i = 0; i < MAX_WIDTH; i++) {	
			if(getSquare(i, j)->getPiece()) {
				cout << "|" << getSquare(i, j)->getPiece()->getString() << "|";
			}
			else {
				cout << "|--|";
			}
		}
		cout << endl;
	}

	cout << "#   --------------------------------" << endl;
	cout << "#     a   b   c   d   e   f   g   h" << endl;
}

template<typename T> T& Board::createPiece(int x, int y, Color color) {
	Square* sq = getSquare(x, y);

	auto piece = std::make_unique<T>(sq, color);
    T* ptr = piece.get();

    // Transfer ownership to Board
	ownedPieces.push_back(std::move(piece));

	// Register as an active piece
    addPiece(ptr);

	// Associate piece with square
	sq->setPiece(ptr);

	if constexpr (is_same_v<T, King>) {
        setKing(color, *ptr);
    }

	return *ptr;
}

template King&   Board::createPiece<King>(int, int, Color);
template Queen&  Board::createPiece<Queen>(int, int, Color);
template Rook&   Board::createPiece<Rook>(int, int, Color);
template Bishop& Board::createPiece<Bishop>(int, int, Color);
template Knight& Board::createPiece<Knight>(int, int, Color);
template Pawn&   Board::createPiece<Pawn>(int, int, Color);

void Board::setInitialPosition() {
	// Pawns
	for(int i=0;i<MAX_WIDTH;i++) {
		createPiece<Pawn>(i, 1, COLOR_WHITE);
		createPiece<Pawn>(i, 6, COLOR_BLACK);	
	}

	// White pieces
	createPiece<Rook>(0, 0, COLOR_WHITE);
	createPiece<Knight>(1, 0, COLOR_WHITE);
	createPiece<Bishop>(2, 0, COLOR_WHITE);
	createPiece<Queen>(3, 0, COLOR_WHITE);
	createPiece<King>(4, 0, COLOR_WHITE);
	createPiece<Bishop>(5, 0, COLOR_WHITE);
	createPiece<Knight>(6, 0, COLOR_WHITE);
	createPiece<Rook>(7, 0, COLOR_WHITE);

	// Black pieces
	createPiece<Rook>(0, 7, COLOR_BLACK);
	createPiece<Knight>(1, 7, COLOR_BLACK);
	createPiece<Bishop>(2, 7, COLOR_BLACK);
	createPiece<Queen>(3, 7, COLOR_BLACK);
	createPiece<King>(4, 7, COLOR_BLACK);
	createPiece<Bishop>(5, 7, COLOR_BLACK);
	createPiece<Knight>(6, 7, COLOR_BLACK);
	createPiece<Rook>(7, 7, COLOR_BLACK);
}
