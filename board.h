#ifndef BOARD_H
#define BOARD_H

#include "piece.h"
#include "gamestate.h"

#define MAX_WIDTH	8
#define MAX_HEIGHT	8\

using namespace std;

//class GameState;	
class Square;
class Piece;

class Board
{
private:
	Square* square[MAX_WIDTH][MAX_HEIGHT];
	vector<Piece *> whitePieces;
	vector<Piece *> blackPieces;
	GameState* gameState;	
	int eval;
	Piece* whiteKing;
	Piece* blackKing;

public:
	Board();
	~Board();
	void addPiece(Piece* piece);
	void removePiece(Piece* piece);
	void displayWhitePieces();
	void displayBlackPieces();

	Piece* getKing(Color color);
	void setKing(Color color, Piece* king);

	vector<Piece *>* getPieces(Color color);

	GameState* getGameState();
	void setGameState(GameState* gameState);
	int getEval();
	void setEval(int eval);
	int calculateEval();
	Square* getSquare(int x, int y);
	void setSquare(Square* s, int x, int y);
	int getHash();
	void display();
	void setInitialPosition();
	void setRandomPosition();

	bool getCheckMate();
	bool getDraw();
};

#endif
