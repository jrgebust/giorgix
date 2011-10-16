#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <forward_list>
#include <list>
#include <set>
#include <string>
#include "piece.h"
#include <unordered_map>

#define MAX_EVAL 100000000

using namespace std;

class Board;
class Piece;
class Square;
class Move;

struct Stats{
	int totalnodes;
	int illegalnodes;
	int leafnodes;
	int terminalnodes;
	int cutoffs;
	int transpositions;

	Stats();
	void update(Stats &stats);
};

Stats::Stats() {
	totalnodes = 0;
	illegalnodes = 0;
	leafnodes = 0;
	terminalnodes = 0;
	cutoffs = 0;
	transpositions = 0;
}

void Stats::update(Stats &stats) {
	totalnodes = stats.totalnodes;
	illegalnodes = stats.illegalnodes;
	leafnodes = stats.leafnodes;
	terminalnodes = stats.terminalnodes;
	cutoffs = stats.cutoffs;
	transpositions = stats.transpositions;
}

class MoveNode {
public:
	Move* move;
	forward_list<string> moveString;
	int eval;
	bool valid;
};

class Option {
public:
	forward_list<string> path;
	int eval;
};

class GameState 
{
private:
	Board* board;
	Color turn;
	//TODO: implement hashtable positions for checking repetitions
	//Hashtable potitions;
	
	forward_list<Move *> moveOptions;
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
	forward_list<Move*>* getMoveOptions();
	int getNumberOptions();
	void orderList();
	Piece* getPieceMinVal(forward_list<Piece*>* pieces);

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
	MoveNode getAlphaBeta(GameState* gameState, int depth, int alpha, int beta, forward_list<Option*>* topOptions, int topdepth, unordered_map<unsigned int,int>* transTable, Stats* stats);
	unsigned int getHash();
	static void getRandomBitStrings();
};

#endif
