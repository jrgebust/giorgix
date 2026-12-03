// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#include <iostream>
#include <string>
#include <cassert>
#include <array>
#include "move.h"
#include "board.h"
#include "square.h"
#include "gamestate.h"

#include "constants.h"

using namespace std;

Move::Move(Square* oldSquare, Square* newSquare) {
	setOldSquare(oldSquare);
	setNewSquare(newSquare);
	setPromotion(PROMOTION_NONE);
	setConsumed(false);
	setCaptured(nullptr);
	setEnPassant(nullptr);
	setPromoted(nullptr);
	setEval(0);
}

Move::Move(Square* oldSquare, Square* newSquare, Promotion promotion) {
	setOldSquare(oldSquare);
	setNewSquare(newSquare);
	setPromotion(promotion);
	setConsumed(false);
	setCaptured(nullptr);
	setEnPassant(nullptr);
	setPromoted(nullptr);
	setEval(0);
}

Move::Move(Board* board, string movestr) {
	int x1, y1, x2, y2;
	if(movestr.length() >  3) {
		x1 = movestr.at(0) - 'a';
		y1 = movestr.at(1) - 0x30 - 1;
		x2 = movestr.at(2) - 'a';
		y2 = movestr.at(3) - 0x30 - 1;
		if(movestr.length() >  4) { 
			switch(movestr.at(4)) {
				case 'b':
					setPromotion(PROMOTION_BISHOP);
					break;
				case 'n':
					setPromotion(PROMOTION_KNIGHT);
					break;
				case 'r':
					setPromotion(PROMOTION_ROOK);
					break;
				case 'q':
					setPromotion(PROMOTION_QUEEN);
					break;
				default:
					break;
			}
		}
		else {
			setPromotion(PROMOTION_NONE);
		}
		setOldSquare(board->getSquare(x1,y1));
		setNewSquare(board->getSquare(x2,y2));
	}
	/*const unsigned int id = static_cast<unsigned int>(getPromotion()) << 12 |
							static_cast<unsigned int>(x1) << 9 |
							static_cast<unsigned int>(y1) << 6 |
							static_cast<unsigned int>(x2) << 3 |
							static_cast<unsigned int>(y2);
	setId(id);*/
	setConsumed(false);
	setCaptured(nullptr);
	setPromoted(nullptr);
	setEval(0);
}

Move::Move(Board* board, unsigned short id) {
	int y2 = (id & 0x0007) >> 0;
	int x2 = (id & 0x0038) >> 3;
	int y1 = (id & 0x01C0) >> 6;
	int x1 = (id & 0x0E00) >> 9;
	int type = (id & 0xF000) >> 12;
	switch(type) {
		case 0:
			setPromotion(PROMOTION_NONE);
			break;
		case 1:
			setPromotion(PROMOTION_BISHOP);
			break;
		case 2:
			setPromotion(PROMOTION_KNIGHT);
			break;
		case 3:
			setPromotion(PROMOTION_ROOK);
			break;
		case 4:
			setPromotion(PROMOTION_QUEEN);
			break;
		default:
			setPromotion(PROMOTION_NONE);
			break;
	}
	//setId(id);
	setOldSquare(board->getSquare(x1,y1));
	setNewSquare(board->getSquare(x2,y2));
	setConsumed(false);
	setCaptured(nullptr);
	setPromoted(nullptr);
	setEval(0);
}

unsigned int Move::getId() {
	return id;
}

void Move::setId(unsigned int id) {
	this->id = id;
}

Square* Move::getOldSquare(Board* b, unsigned int moveId) {
	int y = (moveId & 0x01C0) >> 6;
	int x = (moveId & 0x0E00) >> 9;

	return b->getSquare(x, y);
}

Square* Move::getNewSquare(Board* b, unsigned int moveId) {
	int y = (moveId & 0x0007) >> 0;
	int x = (moveId & 0x0038) >> 3;

	return b->getSquare(x, y);
}

Promotion Move::getPromotion() {
	return promotion;
}

void Move::setPromotion(Promotion promotion){
	this->promotion = promotion;
}

Piece* Move::getPiece(){
	return piece;
}

void Move::setPiece(Piece* piece){
	this->piece = piece;
}

Piece* Move::getCaptured(){
	return captured;
}

void Move::setCaptured(Piece* piece){
	captured = piece;
}

Square* Move::getEnPassant(){
	return enPassant;
}

void Move::setEnPassant(Square* square){
	enPassant = square;
}

bool Move::isEnPassantCapture() {
    Square* oldS = getOldSquare();
    Square* newS = getNewSquare();

    if (newS != getEnPassant())
        return false;

    if (oldS->getX() == newS->getX())
        return false;

    Piece* p = getConsumed() ? newS->getPiece() : oldS->getPiece();

    return p && p->getType() == TYPE_PAWN;
}

bool Move::isCastling() {
    Square* oldS = getOldSquare();
    Square* newS = getNewSquare();

    if (oldS->getY() != newS->getY() || std::abs(newS->getX() - oldS->getX()) != 2)
        return false;

    Piece* p = getConsumed() ? newS->getPiece() : oldS->getPiece();

    return p && p->getType() == TYPE_KING;
}

AffectedSquares Move::getAffectedSquares() {
	Square* oldS = getOldSquare();
	Square* newS = getNewSquare();
	Board* b = oldS->getBoard();

	AffectedSquares affected;

	affected.push_back(oldS);
	affected.push_back(newS);

	if (isEnPassantCapture()) {
		affected.push_back(b->getSquare(newS->getX(), oldS->getY()));
	} else if (isCastling()) {
		const bool kingside = newS->getX() > oldS->getX();
		const int y = oldS->getY();

		affected.push_back(b->getSquare(kingside ? 7 : 0, y));
		affected.push_back(b->getSquare(kingside ? 5 : 3, y));
	}

	return affected;
}

Piece* Move::getPromoted(){
	return promoted;
}

void Move::setPromoted(Piece* piece){
	promoted = piece;
}

bool Move::getConsumed(){
	return consumed;
}

void Move::setConsumed(bool consumed){
	this->consumed = consumed;
}

int Move::getEval(){
	return eval;
}

void Move::setEval(int eval){
	this->eval = eval;
}

Square* Move::getOldSquare(){
	return oldSquare;
}

void Move::setOldSquare(Square* square){
	oldSquare = square;
}

Square* Move::getNewSquare(){
	return newSquare;
}

void Move::setNewSquare(Square* square){
	newSquare = square;
}

string Move::getString() {
	string str = "";
	stringstream s_str;

	char oldc = 'a' + getOldSquare()->getX();
	char newc = 'a' + getNewSquare()->getX();
	s_str << oldc << (getOldSquare()->getY()+1);
	s_str << newc << (getNewSquare()->getY()+1);
	
	if(getOldSquare()->getPiece() &&
		getOldSquare()->getPiece()->getType() == TYPE_PAWN &&
		getPromotion() != PROMOTION_NONE) {
		switch(getPromotion()) {
			case PROMOTION_BISHOP:
				s_str << "b";
				break;
			case PROMOTION_KNIGHT:
				s_str << "n";
				break;
			case PROMOTION_ROOK:
				s_str << "r";
				break;
			case PROMOTION_QUEEN:
			default:
				s_str << "q";
				break;
		}
	}
	
	return s_str.str();
}

Piece* Move::makeMove() {
	if(getOldSquare() == getNewSquare()) 
		return nullptr;

	if(getConsumed())
		return nullptr;

	Piece* p = getOldSquare()->getPiece();
	Piece* captured = getNewSquare()->getPiece();
	
	if (captured && captured->getType() == TYPE_KING) {
		std::cerr << "King capture: " << getString() << std::endl;

		assert(false);
	}

	Board* b = getOldSquare()->getBoard();
	int oldx = getOldSquare()->getX();
	int oldy = getOldSquare()->getY();
	int newx = getNewSquare()->getX();
	int newy = getNewSquare()->getY();

	if(p) {
		// Check en_passant capture
		if(p->getType() == TYPE_PAWN &&
			newy != oldy &&
			newx != oldx &&
			!captured) {

			assert(getNewSquare() == b->getGameState()->getSquareEnPassant());

			// Get piece captured and clear that square
			Square* s_captured = b->getSquare(newx, oldy);

			captured = s_captured->getPiece();

			// Clear the old attacked squares and implicity remove captured as attacking piece from those squares
			if(captured)
				captured->clearAttackedSquares();
			
			s_captured->setPiece(nullptr);

			// Remove captured from piece vector
			b->removePiece(captured);
			
			// Move my piece
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(nullptr);

			// Clear the old attacked squares and implicity remove myself as attacking piece from those squares
			p->clearAttackedSquares();
		}
		// Check promotion
		else if(p->getType() == TYPE_PAWN &&
			((newy == (MAX_HEIGHT - 1) && p->getColor() == COLOR_WHITE) ||
			(newy == 0 && p->getColor() == COLOR_BLACK))) {

			// Create new piece and assign it to the new square
			switch(getPromotion()) {
				case PROMOTION_BISHOP:
					b->createPiece<Bishop>(newx, newy, p->getColor());
					break;
				case PROMOTION_KNIGHT:
					b->createPiece<Knight>(newx, newy, p->getColor());
					break;
				case PROMOTION_ROOK:
					b->createPiece<Rook>(newx, newy, p->getColor());
					break;
				case PROMOTION_QUEEN:
				default:
					b->createPiece<Queen>(newx, newy, p->getColor());
					break;
			}

			// If captured, remove captured as attacking piece from corresponding squares and remove from board
			if(captured) {
				captured->clearAttackedSquares();
				b->removePiece(captured);
			}

			// We will have nothing on old square
			getOldSquare()->setPiece(nullptr);

			// Clear the old attacked squares and implicity remove myself as attacking piece from those squares
			p->clearAttackedSquares();
					
			// Remove this from piece vector as we have a new one that replaced this
			b->removePiece(p);

			// Set pawn as promoted
			setPromoted(p);

			// Update p with new promoted piece
			p = getNewSquare()->getPiece();
		}
		// Check castle
		else if(p->getType() == TYPE_KING && abs(newx - oldx) == 2) {
			// Move the king to the new position
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(nullptr);

			// Clear the old attacked squares and implicity remove myself as attacking piece from those squares
			p->clearAttackedSquares();
			
			if((newx - oldx) > 0) {
				// Get the new square for the corresponding rook
				Square* newRookSquare = b->getSquare(oldx+1,oldy);
				Square* oldRookSquare = b->getSquare(MAX_WIDTH-1, oldy);

				// Get the rook to move
				Piece* rook = oldRookSquare->getPiece();
				
				// Move rook
				newRookSquare->setPiece(rook);
				oldRookSquare->setPiece(nullptr);
			}
			else {
				// Get the new square for the corresponding rook
				Square* newRookSquare = b->getSquare(oldx-1,oldy);
				Square* oldRookSquare = b->getSquare(0, oldy);

				// Get the rook to move
				Piece* rook = oldRookSquare->getPiece();
				
				// Move rook
				newRookSquare->setPiece(rook);
				oldRookSquare->setPiece(nullptr);
			}
		}
		// Any other move or capture
		else {
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(nullptr);

			// If captured, remove captured as attacking piece from corresponding squares and remove from board
			if(captured) {
				captured->clearAttackedSquares();
				b->removePiece(captured);
			}

			// Clear the old attacked squaresand implicity remove myself as attacking piece from those squares
			p->clearAttackedSquares();
		}

		p->setMoves(p->getMoves()+1);

		setCaptured(captured);
		setEnPassant(b->getGameState()->getSquareEnPassant());
		setConsumed(true);
		
		return captured;
	}
	// Wrong move as there should be a piece to move
	else {
		setCaptured(nullptr);
		return nullptr;
	}
}

// Assume that move has been done already
void Move::undoMove() {
	if(getOldSquare() == getNewSquare())
		return;

	if(!getConsumed())
		return;

	Piece* p = getNewSquare()->getPiece();
	Piece* captured = getCaptured();
	Board* b = getOldSquare()->getBoard();
	int oldx = getOldSquare()->getX();
	int oldy = getOldSquare()->getY();
	int newx = getNewSquare()->getX();
	int newy = getNewSquare()->getY();

	// Move Piece
	getOldSquare()->setPiece(p);

	b->getGameState()->setSquareEnPassant(nullptr);

	if(getPromoted()) {
		// Promotion

		// Remove promoted piece from board
		p->clearAttackedSquares();
		b->removePiece(p);
		
		// Restore captured if any
		if(captured) {
			getNewSquare()->setPiece(captured);
			b->addPiece(captured);
		}
		else {
			getNewSquare()->setPiece(nullptr);
		}

		// Restore promoted pawn
		getPromoted()->getSquare()->setPiece(getPromoted());
		b->addPiece(getPromoted());

		// Update piece pointer with pawn
		p = getPromoted();
		
	}
	else if (p->getType() == TYPE_PAWN && captured && oldx != newx && oldy != newy && captured->getSquare()->getY() != newy) {
		// En passant capture

		// <ove back piece
		getOldSquare()->setPiece(p);
		getNewSquare()->setPiece(nullptr);

		// Restore captured
		captured->getSquare()->setPiece(captured);
		b->addPiece(captured);

	}
	else if (p->getType() == TYPE_KING && (abs(newx - oldx) > 1)){
		// Castle

		// Move the king to the new position
		getOldSquare()->setPiece(p);
		getNewSquare()->setPiece(nullptr);
		
		if((newx - oldx) > 0) {
			// Get the new square for the corresponding rook
			Square* newRookSquare = b->getSquare(oldx+1,oldy);
			Square* oldRookSquare = b->getSquare(MAX_WIDTH-1, oldy);

			// Get the rook to move
			Piece* rook = newRookSquare->getPiece();

			// Move rook
			oldRookSquare->setPiece(rook);
			newRookSquare->setPiece(nullptr);
			rook->calculate();
		}
		else {
			// Get the new square for the corresponding rook
			Square* newRookSquare = b->getSquare(oldx-1,oldy);
			Square* oldRookSquare = b->getSquare(0, oldy);

			// Get the rook to move
			Piece* rook = newRookSquare->getPiece();

			// Move rook
			oldRookSquare->setPiece(rook);
			newRookSquare->setPiece(NULL);
			rook->calculate();
		}
	}
	else {
		// Any move

		// Move back piece
		getOldSquare()->setPiece(p);

		// Restore captured if any
		if(captured) {
			getNewSquare()->setPiece(captured);
			b->addPiece(captured);
		}
		else {
			getNewSquare()->setPiece(NULL);
		}
	}

	// Make sure the attacked squares are back
	b->getGameState()->setSquareEnPassant(getEnPassant());
	
	assert(p != nullptr);
	p->setMoves(p->getMoves()-1);
	
	// Recalculate using restored game state
	if(p)
		p->calculate();
	
	if(captured)
		captured->calculate();
	
	// Reset move information
	setConsumed(false);
	setPromoted(nullptr);
	setCaptured(nullptr);
}

bool Move::operator < (Move*& m) {
	cout << "#comparing!!!" << endl;
	return getEval() < m->getEval();
}


unsigned int Move::getHash() {
	unsigned int hash = 0;
	int pos;
	pos = (getOldSquare()->getX() * MAX_WIDTH + getOldSquare()->getY()) * 13;
	Piece* p = getOldSquare()->getPiece();
	if(p != NULL) {
		if(p->getColor() == COLOR_BLACK)
			pos+=6;
		if(p->getType() == TYPE_PAWN)
			pos+=1;
		if(p->getType() == TYPE_BISHOP)
			pos+=2;
		if(p->getType() == TYPE_KNIGHT)
			pos+=3;
		if(p->getType() == TYPE_ROOK)
			pos+=4;
		if(p->getType() == TYPE_QUEEN)
			pos+=5;
		if(p->getType() == TYPE_KING)
			pos+=6;
	}
	hash = hash ^ GameState::keybitstrings[pos];
	
	pos = (getNewSquare()->getX() * MAX_WIDTH + getNewSquare()->getY()) * 13;
	
	hash = hash ^ GameState::keybitstrings[pos];

	return hash;
}

