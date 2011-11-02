#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <sstream>
#include <iterator>
#include <cmath>
#include "piece.h"
#include "square.h"
#include "move.h"
#include "board.h"

using namespace std;

static int knightpond[MAX_WIDTH][MAX_HEIGHT] ={
{0,2,3,3,3,3,2,0},
{2,3,4,4,4,4,3,2},
{3,5,9,9,9,9,5,3},
{3,4,6,7,7,6,5,3},
{3,4,6,8,8,6,4,3},
{3,4,5,4,4,5,4,3},
{2,3,4,4,4,4,3,2},
{0,2,3,3,3,3,2,0}};

static int rookpond[MAX_WIDTH][MAX_HEIGHT] ={
{20,20,20,20,20,20,20,20},
{25,25,25,25,25,25,25,25},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{2,2,2,2,2,2,2,2},
{5,5,5,6,6,5,5,5}};

static int bishoppond[MAX_WIDTH][MAX_HEIGHT] ={
{5,6,6,6,6,6,6,5},
{6,7,7,7,7,7,7,6},
{6,7,8,8,8,8,7,6},
{6,9,8,9,9,8,9,6},
{6,7,8,9,9,8,7,6},
{6,7,8,8,8,8,7,6},
{6,7,7,7,7,7,7,6},
{5,6,6,6,6,6,6,5}};

static int queenpond[MAX_WIDTH][MAX_HEIGHT] ={
{25,25,25,25,25,25,25,25},
{20,20,20,20,20,20,20,20},
{10,10,10,10,10,10,10,10},
{0,0,0,5,5,0,0,0},
{4,0,0,5,5,0,0,0},
{0,4,0,0,0,0,0,0},
{0,0,4,3,4,0,0,0},
{0,0,0,4,0,0,0,0}};

static int pawnpond[MAX_WIDTH][MAX_HEIGHT] ={
{0,0,0,0,0,0,0,0},
{20,20,20,20,20,20,20,20},
{15,15,18,18,18,18,15,15},
{1,1,1,6,6,1,1,1},
{5,1,6,8,8,6,1,5},
{8,8,6,6,6,6,8,8},
{10,10,6,0,0,6,10,10},
{0,0,0,0,0,0,0,0}};

static int kingpond[MAX_WIDTH][MAX_HEIGHT] ={
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{8,6,6,2,2,6,6,8},
{15,15,10,1,3,8,15,15}};

Piece::Piece(Color color, PieceType type) {
	setColor(color);
	setType(type);
	setMoves(0);
}

Piece::Piece(Square* square, Color color, PieceType type) {
	setSquare(square);
	setColor(color);
	setType(type);
	setMoves(0);
	getSquare()->getBoard()->addPiece(this);
}

Piece::~Piece() {
	
}

int Piece::getMoves() {
	return moves; 
}

void Piece::setMoves(int moves) {
	this->moves = moves;
}

Color Piece::getColor() {
	return color;
}

void Piece::setColor(Color color) {
	this->color = color;
}

Color Piece::getOppColor() {
	return (color == COLOR_WHITE) ? COLOR_BLACK : COLOR_WHITE;
}

PieceType Piece::getType() {
	return type;
}
void Piece::setType(PieceType type) {
	this->type = type;
}

int	Piece::getAbsoluteValue() {
	return absoluteValue;
}

void Piece::setAbsoluteValue(int value) {
	absoluteValue = value;
}

int Piece::getPositionalValue() {
	return positionalValue;
}

void Piece::setPositionalValue(int value) {
	positionalValue = value;
}

Square* Piece::getSquare() {
	return currentSquare;
}

void Piece::setSquare(Square* square) {
	currentSquare = square;
}

void Piece::addAttackedSquares(Square* square) {
	attackedSquares.push_back(square);
	square->addAttackingPiece(this);
}

void Piece::removeAttackedSquares(Square* square) {
	for(auto I = attackedSquares.begin(); I != attackedSquares.end(); I++)
		if(*I == square) {
			attackedSquares.erase(I);
			break;
		}
	//attackedSquares.remove(square);
	square->removeAttackingPiece(this);
}

void Piece::clearAttackedSquares() {
	for(auto I = attackedSquares.begin(); I != attackedSquares.end(); I++) {
		Square* s = *I;
		s->removeAttackingPiece(this);	
	}
	attackedSquares.clear();
}

vector<Square *>* Piece::getAttackedSquares() {
	return &attackedSquares;
}

void Piece::addMoveOptions(unsigned int move) {
	moveOptions.push_back(move);
}

void Piece::removeMoveOptions(unsigned int move) {
	for(auto I = moveOptions.begin(); I != moveOptions.end(); I++)
		if(*I == move) {
			moveOptions.erase(I);
			break;
		}
}

void Piece::clearMoveOptions() {
	moveOptions.clear();
}

vector<unsigned int>* Piece::getMoveOptions() {
	return &moveOptions;
}


void Piece::displayMoveOptions() {
	cout << "#MoveOptions=[ ";
	for(auto I = moveOptions.begin(); I != moveOptions.end(); I++) {
		Move m(getSquare()->getBoard(), (*I));
		cout << m.getString() << " ";
	}
	cout << "]" << endl; 
}

void Piece::displayAttackedSquares() {
	cout << "#AttackedSquares=[ ";
	for(auto I = attackedSquares.begin(); I != attackedSquares.end(); I++) {
		Square *s = *I;
		cout << s->getString() << " "; 
	}
	cout << "]" << endl; 
}

string Piece::getString() {
	string s = (getColor() == COLOR_WHITE) ? "W" : "B";
	switch(getType()) {
		case TYPE_PAWN:
			s.append("P");
			break;
		case TYPE_KNIGHT:
			s.append("N");
			break;
		case TYPE_BISHOP:
			s.append("B");
			break;
		case TYPE_ROOK:
			s.append("R");
			break;
		case TYPE_KING:
			s.append("K");
			break;
		case TYPE_QUEEN:
			s.append("Q");
			break;		
		default:
			break;
	}
	return s;
}

string Piece::getLongString() {
	string s = getString();
	s.append("[");
	s.append(getSquare()->getString());
	s.append("]");
	return s;
}


/*********/
/* PAWN */
/*********/

Pawn::Pawn(Color color) : Piece(color, TYPE_PAWN) {
	setAbsoluteValue(100);
	setPositionalValue(100);
}

Pawn::Pawn(Square* square, Color color) : Piece(square, color, TYPE_PAWN) {
	setAbsoluteValue(100);
	setPositionalValue(100);
}

void Pawn::calculate() {
	Board* b = getSquare()->getBoard();
	int x = getSquare()->getX();
	int y = getSquare()->getY();

	clearMoveOptions();
	clearAttackedSquares();
	
	int j = (getColor() == COLOR_WHITE) ? 1 : -1;

	try {
		//capturing
		for(int i = -1; i < 2; i+= 2) {
			if(b->getSquare(x+i,y+j)) {
				addAttackedSquares(b->getSquare(x+i,y+j));
			}

			if(b->getSquare(x+i,y+j) && 
				((b->getSquare(x+i,y+j)->getPiece() && (b->getSquare(x+i,y+j)->getPiece()->getColor() != getColor())) ||
				(b->getSquare(x+i,y+j)->getEnPassant() && b->getGameState()->getTurn() == getColor()))) {
					unsigned int move = 0;
					move |= ((unsigned int)getSquare()->getX() << 9);
					move |= ((unsigned int)getSquare()->getY() << 6);
					move |= ((unsigned int)(x+i) << 3);
					move |= (unsigned int)(y+j);
					if(((getColor()==COLOR_WHITE)&&(y+j) == (MAX_HEIGHT - 1)) ||
					((getColor()==COLOR_BLACK) && ((y+j) == 0))) {
						addMoveOptions((move|(PROMOTION_BISHOP << 12)));
						addMoveOptions((move|(PROMOTION_KNIGHT << 12)));
						addMoveOptions((move|(PROMOTION_ROOK << 12)));
						addMoveOptions((move|(PROMOTION_QUEEN << 12)));
					}
					else {
						addMoveOptions(move);
					}
			}
		}

		//advancing
		if ((b->getSquare(x,y+j)) && 
			!b->getSquare(x,y+j)->getPiece()) {
			unsigned int move = 0;
			move |= ((unsigned int)getSquare()->getX() << 9);
			move |= ((unsigned int)getSquare()->getY() << 6);
			move |= ((unsigned int)(x) << 3);
			move |= (unsigned int)(y+j);
			if(((getColor()==COLOR_WHITE)&&(y+j) == (MAX_HEIGHT - 1)) ||
					((getColor()==COLOR_BLACK) && ((y+j) == 0))) {
				addMoveOptions((move|(PROMOTION_BISHOP << 12)));
				addMoveOptions((move|(PROMOTION_KNIGHT << 12)));
				addMoveOptions((move|(PROMOTION_ROOK << 12)));
				addMoveOptions((move|(PROMOTION_QUEEN << 12)));
			}
			else if(((getColor() == COLOR_WHITE) && y >= 1) ||
				((getColor() == COLOR_BLACK) && y <= 6)) {
				addMoveOptions(move);
			}
			if((((getColor() == COLOR_WHITE) && y == 1) ||
				((getColor() == COLOR_BLACK) && y == 6)) && (!b->getSquare(x,y+(2*j))->getPiece())) {
				move = 0;
				move |= ((unsigned int)getSquare()->getX() << 9);
				move |= ((unsigned int)getSquare()->getY() << 6);
				move |= ((unsigned int)(x) << 3);
				move |= (unsigned int)(y+(2*j));
				addMoveOptions(move);
			}
		}
	}
	catch (char * str) {
		cout << "Exception raised: " << str << '\n';
	}
}

void Pawn::update(Move* m) {
	//TODO: update piece state with just the last 
	//move to avoid calculating everything again

}

int Pawn::getPond() {
	getPond(getSquare()->getX(), getSquare()->getY());
}

int Pawn::getPond(int x, int y) {
	if(getColor() == COLOR_WHITE) {
		return pawnpond[MAX_HEIGHT-y-1][x];
	}
	else {
		return pawnpond[y][x];
	}
}

/*********/
/* KNIGHT */
/*********/

Knight::Knight(Color color) : Piece(color, TYPE_KNIGHT) {
	setAbsoluteValue(300);
	setPositionalValue(300);
}

Knight::Knight(Square* square, Color color) : Piece(square, color, TYPE_KNIGHT) {
	setAbsoluteValue(300);
	setPositionalValue(300);
}

void Knight::calculate() {
	Board* b = getSquare()->getBoard();
	int x = getSquare()->getX();
	int y = getSquare()->getY();

	clearMoveOptions();
	clearAttackedSquares();

	try {
		for(int i = -2; i < 3; i++) 
			for(int j = -2; j < 3; j++)
				if((abs(i) == 1 && abs(j) == 2) || (abs(i) == 2 && abs(j) == 1)) {
					if(b->getSquare(x+i,y+j)) {
						addAttackedSquares(b->getSquare(x+i,y+j));
						unsigned int move = 0;
						move |= ((unsigned int)getSquare()->getX() << 9);
						move |= ((unsigned int)getSquare()->getY() << 6);
						move |= ((unsigned int)(x+i) << 3);
						move |= (unsigned int)(y+j);
						if(b->getSquare(x+i,y+j)->getPiece() && 
							(b->getSquare(x+i,y+j)->getPiece()->getColor() != getColor())) {
							addMoveOptions(move);
						}
						else if(!b->getSquare(x+i,y+j)->getPiece()) {
							addMoveOptions(move);
						}
					}
				}
	}
	catch (char * str) {
		cout << "Exception raised: " << str << '\n';
	}
}

void Knight::update(Move* m) {
	//TODO: update piece state with just the last 
	//move to avoid calculating everything again

}

int Knight::getPond() {
	getPond(getSquare()->getX(), getSquare()->getY());
}

int Knight::getPond(int x, int y) {
	if(getColor() == COLOR_WHITE) {
		return knightpond[MAX_HEIGHT-y-1][x];
	}
	else {
		return knightpond[y][x];
	}
}

/*********/
/* BISHOP */
/*********/

Bishop::Bishop(Color color) : Piece(color, TYPE_BISHOP) {
	setAbsoluteValue(300);
	setPositionalValue(300);
}

Bishop::Bishop(Square* square, Color color) : Piece(square, color, TYPE_BISHOP) {
	setAbsoluteValue(300);
	setPositionalValue(300);
}

void Bishop::calculate() {
	Board* b = getSquare()->getBoard();
	int x = getSquare()->getX();
	int y = getSquare()->getY();

	clearMoveOptions();
	clearAttackedSquares();

	try {
		for(int s1 = -1; s1 < 2; s1+= 2) 
			for(int s2 = -1; s2 < 2; s2+= 2) 
				for(int i = 1; i < MAX_WIDTH; i++) 
					if(b->getSquare(x+i*s1,y+i*s2)) {
						unsigned int move = 0;
						move |= ((unsigned int)getSquare()->getX() << 9);
						move |= ((unsigned int)getSquare()->getY() << 6);
						move |= ((unsigned int)(x+i*s1) << 3);
						move |= (unsigned int)(y+i*s2);
						if(b->getSquare(x+i*s1,y+i*s2)->getPiece() && 
							(b->getSquare(x+i*s1,y+i*s2)->getPiece()->getColor() != getColor())) {
							addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
							addMoveOptions(move);
							break;
						}
						else if(!b->getSquare(x+i*s1,y+i*s2)->getPiece()) {
							addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
							addMoveOptions(move);
						}
						else {
							addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
							break;
						}
					}
	}
	catch (char * str) {
		cout << "Exception raised: " << str << '\n';
	}
}

void Bishop::update(Move* m) {
	//TODO: update piece state with just the last 
	//move to avoid calculating everything again
}

int Bishop::getPond() {
	getPond(getSquare()->getX(), getSquare()->getY());
}

int Bishop::getPond(int x, int y) {
	if(getColor() == COLOR_WHITE) {
		return bishoppond[MAX_HEIGHT-y-1][x];
	}
	else {
		return bishoppond[y][x];
	}
}


/*********/
/* ROOK */
/*********/

Rook::Rook(Color color) : Piece(color, TYPE_ROOK) {
	setAbsoluteValue(500);
	setPositionalValue(500);
}

Rook::Rook(Square* square, Color color) : Piece(square, color, TYPE_ROOK) {
	setAbsoluteValue(500);
	setPositionalValue(500);
}

void Rook::calculate() {
	Board* b = getSquare()->getBoard();
	int x = getSquare()->getX();
	int y = getSquare()->getY();

	clearMoveOptions();
	clearAttackedSquares();

	try {
		for(int s1 = -1; s1 < 2; s1++) 
			for(int s2 = -1; s2 < 2; s2++) 
				for(int i = 1; i < MAX_WIDTH; i++) 
					if((s1 == 0 || s2 == 0) && (s1 != s2)) {
						if(b->getSquare(x+i*s1,y+i*s2)) {
							unsigned int move = 0;
							move |= ((unsigned int)getSquare()->getX() << 9);
							move |= ((unsigned int)getSquare()->getY() << 6);
							move |= ((unsigned int)(x+i*s1) << 3);
							move |= (unsigned int)(y+i*s2);
							if(b->getSquare(x+i*s1,y+i*s2)->getPiece() && 
								(b->getSquare(x+i*s1,y+i*s2)->getPiece()->getColor() != getColor())) {
								addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
								addMoveOptions(move);
								break;
							}
							else if(!b->getSquare(x+i*s1,y+i*s2)->getPiece()) {
								addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
								addMoveOptions(move);
							}
							else {
								addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
								break;
							}
						}
					}
	}
	catch (char * str) {
		cout << "Exception raised: " << str << '\n';
	}
}

void Rook::update(Move* m) {
	//TODO: update piece state with just the last 
	//move to avoid calculating everything again
}

int Rook::getPond() {
	getPond(getSquare()->getX(), getSquare()->getY());
}

int Rook::getPond(int x, int y) {
	if(getColor() == COLOR_WHITE) {
		return rookpond[MAX_HEIGHT-y-1][x];
	}
	else {
		return rookpond[y][x];
	}
}

/*********/
/* QUEEN */
/*********/

Queen::Queen(Color color) : Piece(color, TYPE_QUEEN) {
	setAbsoluteValue(900);
	setPositionalValue(900);
}

Queen::Queen(Square* square, Color color) : Piece(square, color, TYPE_QUEEN) {
	setAbsoluteValue(900);
	setPositionalValue(900);
}

void Queen::calculate() {
	Board* b = getSquare()->getBoard();
	int x = getSquare()->getX();
	int y = getSquare()->getY();

	clearMoveOptions();
	clearAttackedSquares();

	try {
		//bishop moves
		for(int s1 = -1; s1 < 2; s1+= 2) 
			for(int s2 = -1; s2 < 2; s2+= 2) 
				for(int i = 1; i < MAX_WIDTH; i++) 
					if(b->getSquare(x+i*s1,y+i*s2)) {
						unsigned int move = 0;
						move |= ((unsigned int)getSquare()->getX() << 9);
						move |= ((unsigned int)getSquare()->getY() << 6);
						move |= ((unsigned int)(x+i*s1) << 3);
						move |= (unsigned int)(y+i*s2);
						if(b->getSquare(x+i*s1,y+i*s2)->getPiece() && 
							(b->getSquare(x+i*s1,y+i*s2)->getPiece()->getColor() != getColor())) {
							addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
							addMoveOptions(move);
							break;
						}
						else if(!b->getSquare(x+i*s1,y+i*s2)->getPiece()) {
							addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
							addMoveOptions(move);
						}
						else {
							addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
							break;
						}
					}

		//rook moves
		for(int s1 = -1; s1 < 2; s1++) 
			for(int s2 = -1; s2 < 2; s2++) 
				for(int i = 1; i < MAX_WIDTH; i++) 
					if((s1 == 0 || s2 == 0) && (s1 != s2)) {
						if(b->getSquare(x+i*s1,y+i*s2)) {
							unsigned int move = 0;
							move |= ((unsigned int)getSquare()->getX() << 9);
							move |= ((unsigned int)getSquare()->getY() << 6);
							move |= ((unsigned int)(x+i*s1) << 3);
							move |= (unsigned int)(y+i*s2);
							if(b->getSquare(x+i*s1,y+i*s2)->getPiece() && 
								(b->getSquare(x+i*s1,y+i*s2)->getPiece()->getColor() != getColor())) {
								addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
								addMoveOptions(move);
								break;
							}
							else if(!b->getSquare(x+i*s1,y+i*s2)->getPiece()) {
								addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
								addMoveOptions(move);
							}
							else {
								addAttackedSquares(b->getSquare(x+i*s1,y+i*s2));
								break;
							}
						}
					}
	}
	catch (char * str) {
		cout << "Exception raised: " << str << '\n';
	}
}

void Queen::update(Move* m) {
	//TODO: update piece state with just the last 
	//move to avoid calculating everything again
}

int Queen::getPond() {
	getPond(getSquare()->getX(), getSquare()->getY());
}

int Queen::getPond(int x, int y) {
	if(getColor() == COLOR_WHITE) {
		return queenpond[MAX_HEIGHT-y-1][x];
	}
	else {
		return queenpond[y][x];
	}
}

/*********/
/* KING */
/*********/
King::King(Color color) : Piece(color, TYPE_KING) {
	setAbsoluteValue(10000);
	setPositionalValue(10000);
}

King::King(Square* square, Color color) : Piece(square, color, TYPE_KING) {
	setAbsoluteValue(10000);
	setPositionalValue(10000);
}

void King::calculate() {
	Board* b = getSquare()->getBoard();
	int x = getSquare()->getX();
	int y = getSquare()->getY();

	clearMoveOptions();
	clearAttackedSquares();

	vector<Piece *>::iterator i;

	try {
		for(int i = -1; i < 2; i++) 
			for(int j = -1; j < 2; j++) 
				if(i != 0 || j != 0) {
						if(b->getSquare(x+i,y+j)) {
							vector<Piece *>* l = b->getSquare(x+i,y+j)->getAttackingPieces(getOppColor());
								unsigned int move = 0;
								move |= ((unsigned int)getSquare()->getX() << 9);
								move |= ((unsigned int)getSquare()->getY() << 6);
								move |= ((unsigned int)(x+i) << 3);
								move |= (unsigned int)(y+j);
								if(b->getSquare(x+i,y+j)->getPiece() && 
									(b->getSquare(x+i,y+j)->getPiece()->getColor() != getColor())) {
									addAttackedSquares(b->getSquare(x+i,y+j));
									if(l->empty())
										addMoveOptions(move);
								}
								else if(!b->getSquare(x+i,y+j)->getPiece()) {
									addAttackedSquares(b->getSquare(x+i,y+j));
									if(l->empty()) 
										addMoveOptions(move);
								}
								else {
									addAttackedSquares(b->getSquare(x+i,y+j));
								}
						}
					}
		if(!getMoves() && b->getSquare(0,y)->getPiece() &&
			b->getSquare(0,y)->getPiece()->getType() == TYPE_ROOK && 
			!b->getSquare(0,y)->getPiece()->getMoves()&& getSquare()->getAttackingPieces(getOppColor())->empty())
			if(!b->getSquare(x-1,y)->getPiece() && !b->getSquare(x-2,y)->getPiece() && !b->getSquare(x-3,y)->getPiece() &&
				b->getSquare(x-1,y)->getAttackingPieces(getOppColor())->empty() &&
				b->getSquare(x-2,y)->getAttackingPieces(getOppColor())->empty()) {
				unsigned int move = 0;
				move |= ((unsigned int)getSquare()->getX() << 9);
				move |= ((unsigned int)getSquare()->getY() << 6);
				move |= ((unsigned int)(x-2) << 3);
				move |= (unsigned int)(y);
				addMoveOptions(move);
			}

		if(!getMoves() && b->getSquare(MAX_WIDTH-1,y)->getPiece() &&
			b->getSquare(MAX_WIDTH-1,y)->getPiece()->getType() == TYPE_ROOK && 
			!b->getSquare(MAX_WIDTH-1,y)->getPiece()->getMoves() && getSquare()->getAttackingPieces(getOppColor())->empty())
			if(!b->getSquare(x+1,y)->getPiece() && !b->getSquare(x+2,y)->getPiece() &&
				b->getSquare(x+1,y)->getAttackingPieces(getOppColor())->empty() &&
				b->getSquare(x+2,y)->getAttackingPieces(getOppColor())->empty()) {
					unsigned int move = 0;
					move |= ((unsigned int)getSquare()->getX() << 9);
					move |= ((unsigned int)getSquare()->getY() << 6);
					move |= ((unsigned int)(x+2) << 3);
					move |= (unsigned int)(y);
					addMoveOptions(move);
			}
	}
	catch (char * str) {
		cout << "Exception raised: " << str << '\n';
	}
}

void King::update(Move* m) {
	//TODO: update piece state with just the last 
	//move to avoid calculating everything again
}

int King::getPond() {
	getPond(getSquare()->getX(), getSquare()->getY());
}

int King::getPond(int x, int y) {
	if(getColor() == COLOR_WHITE) {
		return kingpond[MAX_HEIGHT-y-1][x];
	}
	else {
		return kingpond[y][x];
	}
}







