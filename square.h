#ifndef SQUARE_H
#define SQUARE_H

#include <forward_list>
#include "piece.h"

using namespace std;

class Board;
class Piece;

class Square
{
private:
	Board* board;
	Piece* piece;
	forward_list<Piece *> attackingWhitePieces;
	forward_list<Piece *> attackingBlackPieces;
	int positionalValue;
	int x;
	int y;
	bool en_passant;
	Piece* minAttWhitePiece;
	Piece* minAttBlackPiece;

public:
	
	Square(int x, int y);
	Square(Board* board, int x, int y);
	Square(const Square& sSource);
	~Square();

	forward_list<Piece *>* getAttackingPieces(Color color);

	Board* getBoard();
	void setBoard(Board* board);

	Piece* getPiece();
	void setPiece(Piece* piece);

	int getPositionalValue();
	void setPositionalValue(int value);

	int getX();
	void setX(int x);

	int getY();
	void setY(int y);

	bool getEnPassant();
	void setEnPassant(bool en_passant);

	void addAttackingPiece(Piece* piece);
	void removeAttackingPiece(Piece* piece);
	void displayAttackingPieces(Color color);

	string getString();

	Piece* getMinAttackingPiece(Color c);
	void setMinAttackingPiece(Color c, Piece* piece);
};

#endif
