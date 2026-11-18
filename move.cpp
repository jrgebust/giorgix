
#include <iostream>
#include <string>
#include <cstdlib>
#include <cassert>
#include "move.h"
#include "board.h"
#include "square.h"

using namespace std;

Move::Move(Square* oldSquare, Square* newSquare) {
	setOldSquare(oldSquare);
	setNewSquare(newSquare);
	setPromotion(PROMOTION_NONE);
	setConsumed(false);
	setCaptured(NULL);
	setEnPassant(NULL);
	setPromoted(NULL);
	setEval(0);
}

Move::Move(Square* oldSquare, Square* newSquare, Promotion promotion) {
	setOldSquare(oldSquare);
	setNewSquare(newSquare);
	setPromotion(promotion);
	setConsumed(false);
	setCaptured(NULL);
	setEnPassant(NULL);
	setPromoted(NULL);
	setEval(0);
}

Move::Move(Board* board, string movestr) {
	int x1,y1,x2,y2;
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
	setConsumed(false);
	setCaptured(NULL);
	setPromoted(NULL);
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
	setOldSquare(board->getSquare(x1,y1));
	setNewSquare(board->getSquare(x2,y2));
	setConsumed(false);
	setCaptured(NULL);
	setPromoted(NULL);
	setEval(0);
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
		return NULL;

	if(getConsumed())
		return NULL;

	Piece* p = getOldSquare()->getPiece();
	Piece* captured = getNewSquare()->getPiece();
	Board* b = getOldSquare()->getBoard();
	int oldx = getOldSquare()->getX();
	int oldy = getOldSquare()->getY();
	int newx = getNewSquare()->getX();
	int newy = getNewSquare()->getY();

	if(p) {
		/* check en_passant capture */
		if(p->getType() == TYPE_PAWN &&
			newy != oldy &&
			newx != oldx &&
			!captured) {

			Square* ep = b->getGameState()->getSquareEnPassant();

			std::cerr << "Invalid en passant attempt:"
					  << "\n  From: " << oldx << ", " << oldy
					  << "\n  To: " << newx << ", " << newy
					  << "\n  Color: " << p->getColor()
					  << "\n  Destination: " << getNewSquare()
					  << "\n  En passant: " << ep;

			if (ep) {
				std::cerr << " (" << ep->getX()
						  << ", " << ep->getY() << ")"
						  << "\n  EP board: " << ep->getBoard();
			}

			std::cerr << "\n  Current board: " << b
					  << std::endl;

			assert(getNewSquare() == ep);


			assert(getNewSquare() == b->getGameState()->getSquareEnPassant());

			/* get piece captured and clear that square */
			Square* s_captured = b->getSquare(newx, oldy);
			assert(s_captured != nullptr);
			captured = s_captured->getPiece();

			assert(captured != nullptr);
			assert(captured->getType() == TYPE_PAWN);
			assert(captured->getColor() != p->getColor());

			/* clear the old attacked squares.and implicity remove
			 * captured as attacking piece from those squares
			 */
			captured->clearAttackedSquares();
			
			s_captured->setPiece(NULL);

			/* remove captured from piece vector */
			b->removePiece(captured);
			
			/* move my piece */
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(NULL);

			/* clear the old attacked squares.and implicity remove
			 * myself as attacking piece from those squares */
			p->clearAttackedSquares();
		}
		/* check promotion */
		else if(p->getType() == TYPE_PAWN &&
			((newy == (MAX_HEIGHT - 1) && p->getColor() == COLOR_WHITE) ||
			(newy == 0 && p->getColor() == COLOR_BLACK))) {

			/* create new piece and assign it to the new square */
			switch(getPromotion()) {
				case PROMOTION_BISHOP:			
					getNewSquare()->setPiece(new Bishop(getNewSquare(), p->getColor()));
					break;
				case PROMOTION_KNIGHT:			
					getNewSquare()->setPiece(new Knight(getNewSquare(), p->getColor()));
					break;
				case PROMOTION_ROOK:			
					getNewSquare()->setPiece(new Rook(getNewSquare(), p->getColor()));
					break;
				case PROMOTION_QUEEN:
				default:			
					getNewSquare()->setPiece(new Queen(getNewSquare(), p->getColor()));
					break;
			}

			/* if captured, remove captured as attacking piece from corresponding squares
			 * and remove from board */
			if(captured) {
				captured->clearAttackedSquares();
				b->removePiece(captured);
			}

			/* we will have nothing on old square */
			getOldSquare()->setPiece(NULL);

			/* clear the old attacked squares.and implicity remove
			 * myself as attacking piece from those squares
			 */
			p->clearAttackedSquares();
					
			/* remove this from piece vector as we have a
			 * new one that replaced this
			 */
			b->removePiece(p);

			/* save pawn as promoted */
			setPromoted(p);

			/* update p with new promoted piece */
			p = getNewSquare()->getPiece();
		}
		/* check castle */
		else if(p->getType() == TYPE_KING && abs(newx - oldx) == 2) {

			/* move the king to the new position */
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(NULL);

			/* clear the old attacked squares.and implicity remove
			 * myself as attacking piece from those squares
			 */
			p->clearAttackedSquares();
			
			if((newx - oldx) > 0) {
				/* get the new square for the corresponding rook */
				Square* newRookSquare = b->getSquare(oldx+1,oldy);
				Square* oldRookSquare = b->getSquare(MAX_WIDTH-1, oldy);

				/* get the rook to move */
				Piece* rook = oldRookSquare->getPiece();
				
				/* move rook */
				newRookSquare->setPiece(rook);
				oldRookSquare->setPiece(NULL);
			}
			else {
				/* get the new square for the corresponding rook */
				Square* newRookSquare = b->getSquare(oldx-1,oldy);
				Square* oldRookSquare = b->getSquare(0, oldy);

				/* get the rook to move */
				Piece* rook = oldRookSquare->getPiece();
				
				/* move rook */
				newRookSquare->setPiece(rook);
				oldRookSquare->setPiece(NULL);
			}
		}
		/* any other move or capture */
		else {
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(NULL);

			/* if captured, remove captured as attacking piece from corresponding squares
			 * and remove from board
			 */
			if(captured) {
				captured->clearAttackedSquares();
				b->removePiece(captured);
			}

			/* clear the old attacked squares.and implicity remove
			 * myself as attacking piece from those squares
			 */
			p->clearAttackedSquares();
		}

		p->setMoves(p->getMoves()+1);

		setCaptured(captured);
		setEnPassant(b->getGameState()->getSquareEnPassant());
		setConsumed(true);
		
		return captured;
	}
	/* wrong move as there should be a piece to move */
	else {
		setCaptured(NULL);
		return NULL;
	}
}

/* assume that move has been done already */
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

	/* move Piece */
	getOldSquare()->setPiece(p);

	b->getGameState()->setSquareEnPassant(nullptr);

	if(getPromoted()) {
		/* promotion */

		/* remove promoted piece from board */
		p->clearAttackedSquares();
		b->removePiece(p);
		
		/* restore captured if any */
		if(captured) {
			getNewSquare()->setPiece(captured);
			b->addPiece(captured);
		}
		else {
			getNewSquare()->setPiece(NULL);
		}

		/* restore promoted pawn */
		getPromoted()->getSquare()->setPiece(getPromoted());
		b->addPiece(getPromoted());

		/* update piece pointer with pawn */
		p = getPromoted();
		
	}
	else if (p->getType() == TYPE_PAWN && captured && oldx != newx && oldy != newy && captured->getSquare()->getY() != newy) {
		/* en passant capture */

		/* move back piece */
		getOldSquare()->setPiece(p);
		getNewSquare()->setPiece(NULL);

		/* restore captured */
		captured->getSquare()->setPiece(captured);
		b->addPiece(captured);

	}
	else if (p->getType() == TYPE_KING && (abs(newx - oldx) > 1)){
		/* castle */

		/* move the king to the new position */
		getOldSquare()->setPiece(p);
		getNewSquare()->setPiece(NULL);
		
		if((newx - oldx) > 0) {
			/* get the new square for the corresponding rook */
			Square* newRookSquare = b->getSquare(oldx+1,oldy);
			Square* oldRookSquare = b->getSquare(MAX_WIDTH-1, oldy);

			/* get the rook to move */
			Piece* rook = newRookSquare->getPiece();

			/* move rook */
			oldRookSquare->setPiece(rook);
			newRookSquare->setPiece(NULL);
			rook->calculate();
		}
		else {
			/* get the new square for the corresponding rook */
			Square* newRookSquare = b->getSquare(oldx-1,oldy);
			Square* oldRookSquare = b->getSquare(0, oldy);

			/* get the rook to move */
			Piece* rook = newRookSquare->getPiece();

			/* move rook */
			oldRookSquare->setPiece(rook);
			newRookSquare->setPiece(NULL);
			rook->calculate();
		}
	}
	else {
		/* any move */

		/* move back piece */
		getOldSquare()->setPiece(p);

		/* restore captured if any */
		if(captured) {
			getNewSquare()->setPiece(captured);
			b->addPiece(captured);
		}
		else {
			getNewSquare()->setPiece(NULL);
		}
	}

	/* make sure the attacked squares are back */
	b->getGameState()->setSquareEnPassant(getEnPassant());
	
	assert(p != nullptr);
	p->setMoves(p->getMoves()-1);
	
	/* recalculate using restored game state */
	if(p)
		p->calculate();
	
	if(captured)
		captured->calculate();
	
	/* reset move information */
	setConsumed(false);
	setPromoted(nullptr);
	setCaptured(nullptr);
}

bool Move::operator < (Move*& m)
{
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

