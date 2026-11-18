#ifndef BOARD_H
#define BOARD_H

#include "square.h"
#include "piece.h"
#include "gamestate.h"

#include <memory>
#include <vector>

#define MAX_WIDTH	8
#define MAX_HEIGHT	8\

using namespace std;

class GameState;	
class Piece;
class King;

class Board
{
private:
	Square square[MAX_WIDTH][MAX_HEIGHT];

	vector<unique_ptr<Piece>> ownedPieces;

	vector<Piece*> whitePieces;
	vector<Piece*> blackPieces;
	GameState* gameState = nullptr;
	int eval;
	King* whiteKing = nullptr;
	King* blackKing = nullptr;

public:
	template<typename T> T& createPiece(int x, int y, Color color);

	Board();
	~Board();
	void addPiece(Piece* piece);
	void removePiece(Piece* piece);
	void displayWhitePieces() const;
	void displayBlackPieces() const;

	King* getKing(Color color) const;
	void setKing(Color color, King& king);

	const std::vector<Piece*>& getPieces(Color color) const;

	GameState* getGameState() const;
	void setGameState(GameState& gameState);
	int getEval() const;
	void setEval(int eval);
	int calculateEval();
	Square* getSquare(int x, int y);
	const Square* getSquare(int x, int y) const;
	int getHash() const;
	void display() const;
	void setInitialPosition();
	void setRandomPosition();

	bool getCheckMate();
	bool getDraw();
};

#endif
