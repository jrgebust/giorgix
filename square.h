#ifndef SQUARE_H
#define SQUARE_H

#include <vector>
#include "piece.h"

using namespace std;

class Board;
class Piece;

class Square
{
private:
	Board* board = nullptr;
	Piece* piece = nullptr;
	vector<Piece*> attackingWhitePieces;
	vector<Piece*> attackingBlackPieces;
	int positionalValue;
	int x = 0;
	int y = 0;
	Piece* minAttWhitePiece = nullptr;
	Piece* minAttBlackPiece = nullptr;

public:
	Square() = default;
	Square(int x, int y);
	Square(Board* board, int x, int y);
	Square(const Square& sSource);
	~Square();

	vector<Piece *>* getAttackingPieces(Color color);

	Board* getBoard();
	void setBoard(Board* board);

	Piece* getPiece() const;
	void setPiece(Piece* piece);

	int getPositionalValue();
	void setPositionalValue(int value);

	int getX();
	void setX(int x);

	int getY();
	void setY(int y);

	bool getEnPassant();

	void addAttackingPiece(Piece* piece);
	void removeAttackingPiece(Piece* piece);
	void displayAttackingPieces(Color color);

	string getString();

	Piece* getMinAttackingPiece(Color c);
	void setMinAttackingPiece(Color c, Piece* piece);
};

#endif
