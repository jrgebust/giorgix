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
struct Stats;

class MoveNode {
public:
	unsigned int move;
	forward_list<string> moveString;
	int eval;
	bool valid;
};

class Option {
public:
	forward_list<string> path;
	int eval;
};

struct transTableEntry;

class GameState 
{
private:
	Board* board;
	Color turn;
	//TODO: implement hashtable positions for checking repetitions
	//Hashtable potitions;
	
	forward_list<unsigned int> moveOptions;
	list<string> pastMoves;
	Square* squareEnPassant;

	void copyObj(const GameState& gSource);
	
public:
	static unsigned int keybitstrings[1000];
	static unsigned int lockbitstrings[1000];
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

	void addMoveOptions(unsigned int move);
	void removeMoveOptions(unsigned int move);
	forward_list<unsigned int>* getMoveOptions();
	int getNumberOptions();
	void orderList(unordered_map<unsigned int,int>* hisheuristics);
	void orderQuiesceList(unordered_map<unsigned int,int>* hisheuristics);
	Piece* getPieceMinVal(forward_list<Piece*>* pieces);

	int makeMove(Move* move);
	int undoMove(Move* move);
	int makeBlindMove(Move* move);
	unsigned int makeBestMove();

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

	MoveNode getAlphaBeta(GameState* gameState, int depth, int alpha, int beta, forward_list<Option*>* topOptions, int topdepth, unordered_map<unsigned int,transTableEntry>* transTable, unordered_map<unsigned int,int>* hisheuristics, Stats* stats);
	unsigned int getHash();
	unsigned int getLock();
	static void getRandomBitStrings();
	int getQuiesce(GameState* gameState, int alpha, int beta);
	bool getShortCastle(Color color);
	bool getLongCastle(Color color);
};
#endif
