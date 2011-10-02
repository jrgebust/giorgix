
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

Piece* Move::getCaptured(){
	return captured;
}

void Move::setCaptured(Piece* piece){
	captured = piece;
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

	if(getOldSquare() == getNewSquare()) 
		return NULL;

	Piece* p = getOldSquare()->getPiece();
	Piece* captured = getNewSquare()->getPiece();
	Board* b = getOldSquare()->getBoard();
	int oldx = getOldSquare()->getX();
	int oldy = getOldSquare()->getY();
	int newx = getNewSquare()->getX();
	int newy = getNewSquare()->getY();

	if(p) {
		//check en_passant capture
		if(p->getType() == TYPE_PAWN &&
			newy != oldy &&
			newx != oldx &&
			!captured) {
			// get piece captured and clear that square
			Square* s_captured = b->getSquare(newx, oldy);
			captured = s_captured->getPiece();
			s_captured->setPiece(NULL);

			//remove captured from piece list
			b->removePiece(captured);

			//remove me as attacking piece
			s_captured->removeAttackingPiece(captured);
			
			// move my piece
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(NULL);

			//clear the old attacked squares.and implicity remove myself as attacking piece from those squares
			p->clearAttackedSquares();
		}
		//check promotion
		else if(p->getType() == TYPE_PAWN &&
			((newy == (MAX_HEIGHT - 1) && p->getColor() == COLOR_WHITE) ||
			(newy == 0 && p->getColor() == COLOR_BLACK))) {

			// create new piece and assign it to the new square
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

			/* if captured, remove captured as attacking piece from corresponding square
			 * and remove from board */
			if(captured) {
				captured->getSquare()->removeAttackingPiece(captured);
				b->removePiece(captured);
			}

			//we will have nothing on old square
			getOldSquare()->setPiece(NULL);

			//clear the old attacked squares.and implicity remove myself as attacking piece from those squares
			p->clearAttackedSquares();
					
			//remove this from piece list as we have a new one that replaced this
			b->removePiece(p);

			//update p with new promoted piece
			p = getNewSquare()->getPiece();
		}
		//check castle
		else if(p->getType() == TYPE_KING && abs(newx - oldx) == 2) {
			//move the king to the new position
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(NULL);

			//clear the old attacked squares.and implicity remove myself as attacking piece from those squares
			p->clearAttackedSquares();
			
			if((newx - oldx) > 0) {
				//get the new square for the corresponding rook
				Square* newRookSquare = b->getSquare(oldx+1,oldy);
				Square* oldRookSquare = b->getSquare(MAX_WIDTH-1, oldy);

				//get the rook to move
				Piece* rook = oldRookSquare->getPiece();

				//move rook
				newRookSquare->setPiece(rook);
				oldRookSquare->setPiece(NULL);

				//clear the old attacked squares.and implicity remove myself as attacking piece from those squares
				rook->clearAttackedSquares();
			}
			else {
				//get the new square for the corresponding rook
				Square* newRookSquare = b->getSquare(oldx-1,oldy);
				Square* oldRookSquare = b->getSquare(0, oldy);

				//get the rook to move
				Piece* rook = oldRookSquare->getPiece();
				
				//move rook
				newRookSquare->setPiece(rook);
				oldRookSquare->setPiece(NULL);

				//clear the old attacked squares.and implicity remove myself as attacking piece from those squares
				rook->clearAttackedSquares();
			}
		}
		//a simple move or capture
		else {
			getNewSquare()->setPiece(p);
			getOldSquare()->setPiece(NULL);

			/* if captured, remove captured as attacking piece from corresponding square
			 * and remove from board */
			if(captured) {
				captured->getSquare()->removeAttackingPiece(captured);
				b->removePiece(captured);
			}

			//clear the old attacked squares.and implicity remove myself as attacking piece from those squares
			p->clearAttackedSquares();
		}

		p->setHasMoved(true);
		
		return captured;
	}
	// wrong move as there should be a piece to move
	else {
		return NULL;
	}
}






