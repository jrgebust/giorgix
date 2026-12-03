// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <vector>
#include <forward_list>
#include <list>
#include <string>
#include <sstream>
#include <unordered_map>

#include "piece.h"
#include "board.h"

#define MAX_EVAL 100000000

using namespace std;

class Board;
class Piece;
class Square;
class Move;
struct Stats;
struct TranspositionTable;

struct MoveNode {
	unsigned int move;
	forward_list<string> moveString;
	int eval;
	bool valid;
	uint16_t bestMove = 0;
};

struct Option {
	forward_list<string> path;
	int eval;
	unsigned int depth;
	uint64_t nodes;

	void send();
};

struct SearchConfig {
	bool moveOrdering = true;
	bool transpositionTable = true;
	bool historyHeuristic = true;
	bool principalVariation = true;

	int historyMaxBonus = 15;
	int historyMaxScore = 1024;
};

class GameState {
public:
	static unsigned int keybitstrings[1000];
	static unsigned int lockbitstrings[1000];
	GameState();
	GameState(Color turn);
	GameState(const GameState& gSource);
	~GameState();

	GameState& operator= (const GameState& gSource);
	
	Board* getBoard();
	const Board* getBoard() const;

	Color getTurn() const;
	Color getOppTurn() const;
	void setTurn(Color turn);
	
	void addPastMoves(string move);
	void removePastMoves(string move);
	void removePastMoves();
	list<string>* getPastMoves();

	void addMoveOptions(unsigned int move);
	void removeMoveOptions(unsigned int move);
	vector<unsigned int>* getMoveOptions();
	void orderList(unordered_map<unsigned int,int>* hisheuristics, uint16_t ttMove = 0);
	void orderQuiesceList();

	bool makeMove(Move* move, bool validate=true);
	bool undoMove(Move* move);
	bool makeBlindMove(Move* move);
#ifdef NDEBUG
	unsigned int makeBestMove(unsigned int depth = 6);
#else
	unsigned int makeBestMove(unsigned int depth = 5);
#endif

	void displayBoard();
	void displayPastMoves();
	void displayMoveOptions();
	string getFEN();
	bool setFEN(const std::string& fen);

	Square* getSquareEnPassant();
	void setSquareEnPassant(Square* square);

	bool isLegal(Move* move);
	void rebuildMoveOptions();
	void calculateOptions();
	void calculateRawOptions();
	void calculatePartialOptions(Move* m);
	void updateOtherStuff(Move* move);

	MoveNode getAlphaBeta(GameState* gameState, int depth, int alpha, int beta, forward_list<Option>* topOptions, int topdepth, TranspositionTable* transTable, unordered_map<unsigned int,int>* hisheuristics, Stats* stats);
	void calculateHashes();
	unsigned int getHashKey();
	unsigned int getHashLock();
	uint64_t getTranspositionKey();
	void setHashKey(unsigned int hash);
	void setHashLock(unsigned int lock);
	static void getRandomBitStrings();
	int getQuiesce(GameState* gameState, int alpha, int beta, Stats* stats);
	bool getShortCastle(Color color);
	bool getLongCastle(Color color);

	void setSearchConfig(const SearchConfig& config);
	const SearchConfig& getSearchConfig();

	void clearTranspositionTable();

private:
	void copyObj(const GameState& gSource);

private:
	Board board;
	Color turn;
	vector<unsigned int> moveOptions;
	list<string> pastMoves;
	Square* squareEnPassant = nullptr;
	unsigned int hashkey;
	unsigned int hashlock;

	SearchConfig searchConfig;
};
#endif
