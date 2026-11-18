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
	Piece* promoted;
	bool consumed;
	Square* oldSquare;
	Square* newSquare;
	Square* enPassant;
	int eval;

public:
	Move(Square* oldSquare, Square* newSquare);
	Move(Square* oldSquare, Square* newSquare, Promotion promotion);
	Move(Board* board, string movestr);
	Move(Board* board, unsigned short id);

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
	string getString();
	bool operator < (Move*& m);
	unsigned int getHash();
};



#endif

