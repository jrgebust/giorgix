#ifndef PIECE_H
#define PIECE_H

#include <string>
#include <vector>

#include "constants.h"

using namespace std;

enum Color { COLOR_WHITE, COLOR_BLACK };
enum PieceType { TYPE_PAWN, TYPE_KNIGHT, TYPE_BISHOP, TYPE_ROOK, TYPE_QUEEN, TYPE_KING };

class Square;
class Move;

class Piece
{
private:
	Color color;
	PieceType type;
	int absoluteValue;
	int positionalValue;
	Square* currentSquare;
	vector<Square*> attackedSquares;
	vector<unsigned int> moveOptions;
	int moves;

protected:
	const int (*pondTable)[MAX_WIDTH];

public:

	Piece(Color color, PieceType type);
	Piece(Square* square, Color color, PieceType type);

	virtual ~Piece() = default;

	Color getColor() const;
	void setColor(Color color);

	Color getOppColor() const;
	int getMoves();
	void setMoves(int moves);

	PieceType getType();
	void setType(PieceType type);

	int	getAbsoluteValue();
	void setAbsoluteValue(int value);

	int getPositionalValue();
	void setPositionalValue(int value);

	Square* getSquare() const;
	void setSquare(Square* square);

	void addAttackedSquares(Square* square);
	void removeAttackedSquares(Square* square);
	void clearAttackedSquares();
	vector<Square *>* getAttackedSquares();

	void addMoveOptions(unsigned int move);
	void removeMoveOptions(unsigned int move);
	void clearMoveOptions();
	vector<unsigned int>* getMoveOptions();

	void displayMoveOptions();
	void displayAttackedSquares();

	virtual void calculate() = 0;
	virtual void update(Move* m) = 0;
	int getPond() const;
	int getPond(int x, int y) const;

	string getString();
	string getFENString();
	string getLongString();
};

class Pawn : public Piece {
public:
	Pawn(Color color);
	Pawn(Square* square, Color color);
	void calculate();
	void update(Move* m);
	int getPond();
	int getPond(int x, int y);
};

class Knight : public Piece {
public:
	Knight(Color color);
	Knight(Square* square, Color color);
	void calculate();
	void update(Move* m);
	int getPond();
	int getPond(int x, int y);
};

class Bishop : public Piece {
public:
	Bishop(Color color);
	Bishop(Square* square, Color color);
	void calculate();
	void update(Move* m);
	int getPond();
	int getPond(int x, int y);
};

class Rook : public Piece {
public:
	Rook(Color color);
	Rook(Square* square, Color color);
	void calculate();
	void update(Move* m);
	int getPond();
	int getPond(int x, int y);
};

class Queen : public Piece {
public:
	Queen(Color color);
	Queen(Square* square, Color color);
	void calculate();
	void update(Move* m);
	int getPond();
	int getPond(int x, int y);
};

class King : public Piece {
public:
	King(Color color);
	King(Square* square, Color color);
	void calculate();
	void update(Move* m);
	int getPond();
	int getPond(int x, int y);
};


#endif
