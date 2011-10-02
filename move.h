#ifndef MOVE_H
#define MOVE_H

#include <string>
#include <sstream>

using namespace std;

enum Promotion { PROMOTION_NONE, PROMOTION_BISHOP, PROMOTION_KNIGHT, PROMOTION_ROOK, PROMOTION_QUEEN };

class Piece;
class Square;
class Board;

class Move {
private:
	Promotion promotion;
	Piece* piece;
	Piece* captured;
	Square* oldSquare;
	Square* newSquare;

public:
	Move(Square* oldSquare, Square* newSquare);
	Move(Square* oldSquare, Square* newSquare, Promotion promotion);
	Move(Board* board, string movestr);

	Piece* makeMove();

	Promotion getPromotion();
	void setPromotion(Promotion promotion);
	Piece* getPiece();
	void setPiece(Piece* piece);
	Piece* getCaptured();
	void setCaptured(Piece* piece);
	Square* getOldSquare();
	void setOldSquare(Square* square);
	Square* getNewSquare();
	void setNewSquare(Square* square);
	string getString();
};



#endif

