#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <list>
#include <set>
#include <string>
#include "piece.h"

#define MAX_EVAL 100000000

using namespace std;

class Board;
class Piece;
class Square;
class Move;

class MoveNode {
public:
	Move* move;
	list<string> moveString;
	int eval;
	bool valid;
};

class Option {
public:
	list<string> path;
	int eval;
};

class GameState 
{
private:
	Board* board;
	Color turn;
	//TODO: implement hashtable positions for checking repetitions
	//Hashtable potitions;
	
	list<Move *> moveOptions;
	list<string> pastMoves;
	Square* squareEnPassant;

	void copyObj(const GameState& gSource);
	
public:
	static unsigned int bitstrings[1000];
	GameState();
	GameState(Color turn);
	GameState(const GameState& gSource);
	~GameState();

	GameState& operator= (const GameState& gSource);
	
	Board* getBoard();
	void setBoard(Board* board);
	
	Color getTurn();
	Color getOppTurn();
	void setTurn(Color turn);
	
	void addPastMoves(string move);
	void removePastMoves(string move);
	void removePastMoves();
	list<string>* getPastMoves();

	void addMoveOptions(Move* move);
	void removeMoveOptions(Move* move);
	list<Move*>* getMoveOptions();
	int getNumberOptions();
	void orderList();
	Piece* getPieceMinVal(list<Piece*>* pieces);

	int makeMove(Move* move);
	int undoMove(Move* move);
	int makeBlindMove(Move* move);
	Move* makeBestMove();

	void displayBoard();
	void displayPastMoves();
	void displayMoveOptions();

	Square* getSquareEnPassant();
	void setSquareEnPassant(Square* square);

	bool isLegal(Move* move);
	void calculateOptions();
	void calculateRawOptions();
	void calculatePartialOptions(Move* m);
	void updateOtherStuff(Move* move);

	int getEval(GameState* gamestate, Move* m, int depth);
	MoveNode getAlphaBeta(GameState* gameState, int depth, int alpha, int beta, list<Option*>* topOptions, int topdepth, unordered_map<unsigned int,int>* transTable, int* nodes);
	unsigned int getHash();
	static void getRandomBitStrings();
};

#endif
