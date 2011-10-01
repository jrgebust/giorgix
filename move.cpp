
#include <iostream>
#include <string>
#include <cstdlib>
#include "move.h"
#include "board.h"
#include "square.h"

using namespace std;


Move::Move(Square* oldSquare, Square* newSquare) {
	setOldSquare(oldSquare);
	setNewSquare(newSquare);
	setPromotion(PROMOTION_NONE);
}

Move::Move(Square* oldSquare, Square* newSquare, Promotion promotion) {
	setOldSquare(oldSquare);
	setNewSquare(newSquare);
	setPromotion(promotion);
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
		(getOldSquare()->getPiece()->getType() == TYPE_PAWN) && 
		(getPromotion() != PROMOTION_NONE)) {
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
	Piece* p;
	Piece* d = getNewSquare()->getPiece();

	if(getOldSquare() == getNewSquare()) 
		return NULL;

	p = getOldSquare()->getPiece();
	Board* b	 = getOldSquare()->getBoard();

	if(p) {
		//check en_passant capture
		if((p->getType() == TYPE_PAWN) && 
			(getNewSquare()->getY() != getOldSquare()->getY()) && 
			(getNewSquare()->getX() != getOldSquare()->getX()) &&
			!getNewSquare()->getPiece()) {
			Piece* ep = getOldSquare()->getBoard()->getSquare(getNewSquare()->getX(), getOldSquare()->getY())->getPiece();
			getOldSquare()->getBoard()->getSquare(getNewSquare()->getX(), getOldSquare()->getY())->setPiece(NULL);
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(NULL);
			if(d) {
				d->clearAttackedSquares();
				d->getSquare()->removeAttackingPiece(d);
			}
			p->clearAttackedSquares();	
			return ep;
		}

		//check promotion
		if((p->getType() == TYPE_PAWN) &&
			((getNewSquare()->getY() == (MAX_HEIGHT - 1) && p->getColor() == COLOR_WHITE) || 
			(getNewSquare()->getY() == 0 && p->getColor() == COLOR_BLACK))) {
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
			getNewSquare()->removeAttackingPiece(p);			
			getOldSquare()->getBoard()->removePiece(p);
			delete p;
			p = NULL;
			
		}
		else if(p->getType() == TYPE_KING && abs(getNewSquare()->getX()-getOldSquare()->getX()) == 2) {
			getNewSquare()->setPiece(p);
			if((getNewSquare()->getX()-getOldSquare()->getX()) > 0) {
				b->getSquare(getOldSquare()->getX()+1, getOldSquare()->getY())->setPiece(b->getSquare(MAX_WIDTH-1,getOldSquare()->getY())->getPiece());
				b->getSquare(MAX_WIDTH-1,getOldSquare()->getY())->setPiece(NULL);
				
			}
			else {
				b->getSquare(getOldSquare()->getX()-1, getOldSquare()->getY())->setPiece(b->getSquare(0,getOldSquare()->getY())->getPiece());
				b->getSquare(0,getOldSquare()->getY())->setPiece(NULL);
				}
		}
		else {			
			getNewSquare()->setPiece(p);
		}

		
		getOldSquare()->setPiece(NULL);

		if(d) {
			d->clearAttackedSquares();
			d->getSquare()->removeAttackingPiece(d);
		}

		if(p)
			p->clearAttackedSquares();

		getNewSquare()->getPiece()->setHasMoved(true);
		
		return d;
	}
	else {
		return NULL;
	}
}






