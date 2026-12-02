// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#include <iostream>
#include <iomanip>
#include <iterator>
#include <cmath>
#include <ctime>
#include <vector>
#include <set>
#include <list>
#include <unordered_map>
#include <unordered_set>
#include <forward_list>
#include <algorithm>
#include <random>
#include <cassert>
#include <format>
#include <chrono>
#include <limits>
#include <cstdint>
#include <array>

#include "gamestate.h"
#include "board.h"
#include "piece.h"
#include "square.h"
#include "move.h"

#include "constants.h"

using namespace std;

enum class TTFlag {
    EXACT,
    LOWER_BOUND,
    UPPER_BOUND
};

struct transTableEntry {
	unsigned int lock;
	int depth;
	int eval;
	TTFlag flag;
	bool valid;
	uint16_t bestMove = 0;

	[[nodiscard]] bool canCutoff(int searchDepth, int alpha, int beta) const noexcept {
		if (depth < searchDepth)
			return false;

		switch (flag) {
			case TTFlag::EXACT:
				return true;

			case TTFlag::LOWER_BOUND:
				return eval >= beta;

			case TTFlag::UPPER_BOUND:
				return eval <= alpha;
		}

		return false;
	}

	[[nodiscard]] static constexpr TTFlag calculateFlag(int eval, int alpha, int beta) noexcept {
		if (eval <= alpha)
			return TTFlag::UPPER_BOUND;

		if (eval >= beta)
			return TTFlag::LOWER_BOUND;

		return TTFlag::EXACT;
	}

	[[nodiscard]] bool canReplace(const transTableEntry& entry) const noexcept {
		return lock != entry.lock || depth <= entry.depth;
	}
};



class Compare {
	public:
    bool operator()(Move* m1, Move* m2) { return m1->getEval() >= m2->getEval(); }
};

bool MyDataSortPredicate(unsigned int m1, unsigned int m2) {
  return (m1>>16) > (m2>>16);
}

bool TopOptionsSortPredicate(Option& a, Option& b) {
  return a.eval < b.eval;
}

int bestEval;
unsigned int GameState::keybitstrings[1000];
unsigned int GameState::lockbitstrings[1000];
unordered_map <unsigned int, transTableEntry> transtable;
typedef pair <unsigned int, int> int_pair;
typedef pair <unsigned int, transTableEntry> tentry_pair;
std::chrono::steady_clock::time_point searchStart;

struct Stats{
	uint64_t totalnodes;
	uint64_t illegalnodes;
	uint64_t leafnodes;
	uint64_t terminalnodes;
	uint64_t cutoffs;
	uint64_t ttProbes;
	uint64_t ttHits;
	uint64_t ttCutoffs;
	uint64_t quiescenodes;
	uint64_t pvsNullWindowSearches;
	uint64_t pvsResearches;

	Stats();
	void update(Stats &stats);
};

Stats::Stats() {
	totalnodes = 0;
	illegalnodes = 0;
	leafnodes = 0;
	terminalnodes = 0;
	cutoffs = 0;
	ttProbes = 0;
	ttHits = 0;
	ttCutoffs = 0;
	quiescenodes = 0;
	pvsNullWindowSearches = 0;
	pvsResearches = 0;
}

void Stats::update(Stats &stats) {
	totalnodes += stats.totalnodes;
	quiescenodes += stats.quiescenodes;
	leafnodes += stats.leafnodes;
	illegalnodes += stats.illegalnodes;
	terminalnodes += stats.terminalnodes;
	cutoffs += stats.cutoffs;
	ttProbes += stats.ttProbes;
	ttHits += stats.ttHits;
	ttCutoffs += stats.ttCutoffs;
	pvsNullWindowSearches += stats.pvsNullWindowSearches;
	pvsResearches += stats.pvsResearches;
}

void Option::send() {
	auto elapsed = std::chrono::duration_cast<std::chrono::duration<int64_t, std::centi>>(std::chrono::steady_clock::now() - searchStart).count();
	cout << depth << " " << eval << " " << elapsed << " " << nodes;
	for (const auto& moveStr : path)
		cout << " " << moveStr;
	cout << endl;
}

GameState::GameState() {
	board.setGameState(*this);
	board.setInitialPosition();
	setTurn(COLOR_WHITE);
	squareEnPassant = nullptr;
	transtable.max_load_factor(0.7f);
	transtable.reserve(1000000);
}

GameState::GameState(Color turn) {
	board.setGameState(*this);
	board.setInitialPosition();
	setTurn(turn);
	squareEnPassant = nullptr;
	transtable.max_load_factor(0.7f);
	transtable.reserve(1000000);
}

GameState::GameState(const GameState& gSource) {
	board.setGameState(*this);
	copyObj(gSource);
}

GameState::~GameState() = default;

GameState& GameState::operator= (const GameState& gSource) {
	if (this != &gSource) {
        copyObj(gSource);
    }
    return *this;
}

void GameState::copyObj(const GameState& gSource) {
	const Board* srcBoard = gSource.getBoard();

	board.reset();
	Board* dstBoard = getBoard();

	setTurn(gSource.getTurn());
	
	pastMoves = gSource.pastMoves;

	const auto& whitePieces = srcBoard->getPieces(COLOR_WHITE);
	const auto& blackPieces = srcBoard->getPieces(COLOR_BLACK);

	auto copyPieces = [&](const auto& pieces) {
        for (const auto& p : pieces) {
            Square* s = p->getSquare();

            int x = s->getX();
            int y = s->getY();

            Piece* newPiece = nullptr;

            switch (p->getType()) {
                case TYPE_PAWN:
                    newPiece = &dstBoard->createPiece<Pawn>(x, y, p->getColor());
                    break;
                case TYPE_BISHOP:
                    newPiece = &dstBoard->createPiece<Bishop>(x, y, p->getColor());
                    break;
                case TYPE_KNIGHT:
                    newPiece = &dstBoard->createPiece<Knight>(x, y, p->getColor());
                    break;
                case TYPE_ROOK:
                    newPiece = &dstBoard->createPiece<Rook>(x, y, p->getColor());
                    break;
                case TYPE_QUEEN:
                    newPiece = &dstBoard->createPiece<Queen>(x, y, p->getColor());
                    break;
                case TYPE_KING: {
                    newPiece = &dstBoard->createPiece<King>(x, y, p->getColor());
                    break;
                }
            }

            if (newPiece)
                newPiece->setMoves(p->getMoves());
        }
    };

	copyPieces(whitePieces);
	copyPieces(blackPieces);
	
	if(gSource.squareEnPassant) {
		int x = gSource.squareEnPassant->getX();
		int y = gSource.squareEnPassant->getY();
		setSquareEnPassant(dstBoard->getSquare(x, y));
	} else {
		setSquareEnPassant(nullptr);	
	}

	searchConfig = gSource.searchConfig;

	getBoard()->setEval(srcBoard->getEval());

	assert(dstBoard->getKing(COLOR_WHITE) != nullptr);
	assert(dstBoard->getKing(COLOR_BLACK) != nullptr);
}

Board* GameState::getBoard() {
	return &board;
}

const Board* GameState::getBoard() const {
	return &board;
}

Color GameState::getTurn() const {
	return turn;
}

Color GameState::getOppTurn() const {
	return (turn == COLOR_WHITE) ? COLOR_BLACK : COLOR_WHITE;
}

void GameState::setTurn(Color turn) {
	this->turn = turn;
}

void GameState::addPastMoves(string move) {
	pastMoves.push_back(move);
}

void GameState::removePastMoves(string move) {
	pastMoves.remove(move);
}

void GameState::removePastMoves() {
	if(!pastMoves.empty())
		pastMoves.pop_back();
}

list<string>* GameState::getPastMoves() {
	return &pastMoves;
}

void GameState::addMoveOptions(unsigned int move) {
	moveOptions.push_back(move);
}

void GameState::removeMoveOptions(unsigned int move) {
	erase(moveOptions, move);
}

vector<unsigned int>* GameState::getMoveOptions() {
	return &moveOptions;
}

void GameState::displayBoard() {
	getBoard()->display();
}

void GameState::displayPastMoves() {
	cout << "# PastMoves=[ ";
	for(auto s : pastMoves) {
		cout << s << " "; 
	}
	cout << "]" << endl;
}

void GameState::displayMoveOptions() {
	cout << "# MoveOptions=[ ";
	for(auto moveOption : moveOptions) {
		Move m(getBoard(), moveOption);
		cout << m.getString() << " ";
	}
	cout << "]" << endl;
}

string GameState::getFEN() {
	stringstream fen;
	for(int j = MAX_HEIGHT - 1; j >= 0; j--) {
		int emptySquares=0;
		for(int i = 0; i < MAX_WIDTH; i++) {
			Piece* p = getBoard()->getSquare(i, j)->getPiece();
			if(p == nullptr)
				emptySquares++;
			else {
				if(emptySquares)
					fen << emptySquares;
				emptySquares = 0;
				fen << p->getFENString();
			}
		}
		if(emptySquares)
			fen << emptySquares;
		if(j)
			fen << "/";
	}
	
	fen << " ";
	fen << (getTurn() == COLOR_WHITE ? "w" : "b");
	fen << " ";
	if(getShortCastle(COLOR_WHITE))
		fen << "K";
	if(getLongCastle(COLOR_WHITE))
		fen << "Q";
	if(getShortCastle(COLOR_BLACK))
		fen << "k";
	if(getLongCastle(COLOR_BLACK))
		fen << "q";
	fen << " ";	
	Square *s = nullptr;
    if(s != nullptr)
		fen << s->getString();	
	else
		fen << "-";
	
	//TODO: halfmoves and fullmoves

	return fen.str();
}

bool GameState::setFEN(const std::string& fen) {
	std::istringstream stream(fen);

	std::string placement;
	std::string activeColor;
	std::string castling;
	std::string enPassant;

	int halfmoveClock;
	int fullmoveNumber;

	if (!(stream >> placement >> activeColor >> castling >> enPassant
		>> halfmoveClock >> fullmoveNumber)) {
		return false;
	}

	auto board = getBoard();
	if(!board)
		return false;

	board->reset();

	// Piece placement
	int whiteKingCount = 0;
	int blackKingCount = 0;
	int row = 0;
	int col = 0;
	for(auto c : placement) {
		if(c == '/') {
			if(col != 8 || row >= 7)
				return false;
			row++;
			col = 0;
		} else if(c >= '1' && c <= '8') {
			col += c - '0';
			if(col > 8)
				return false;
		} else {
			if(row >= 8 || col >= 8)
				return false;

			Color color = isupper(c) ? COLOR_WHITE : COLOR_BLACK;

			switch(toupper(c)) {
				case 'K': {
					King& king = board->createPiece<King>(col, 7 - row, color);
					if(color == COLOR_WHITE)
						whiteKingCount++;
					else
						blackKingCount++;

					if(whiteKingCount > 1 || blackKingCount > 1)
						return false;

					// By default, increase count so castle is not allowed.
					// This will be overwritten by castling part in FEN.
					king.setMoves(1);
					break;
				}
				case 'Q':
					board->createPiece<Queen>(col, 7 - row, color);
					break;
				case 'B':
					board->createPiece<Bishop>(col, 7 - row, color);
					break;
				case 'N':
					board->createPiece<Knight>(col, 7 - row, color);
					break;
				case 'R': {
					Rook& rook = board->createPiece<Rook>(col, 7 - row, color);
					// By default, increase count so castle is not allowed.
					// This will be overwritten by castling part in FEN.
					rook.setMoves(1);
					break;
				}
				case 'P':
					board->createPiece<Pawn>(col, 7 - row, color);
					break;
				default:
					return false;
			}

			col++;
		}
	}

	if(row != 7 || col != 8)
		return false;

	if(whiteKingCount != 1 || blackKingCount != 1)
		return false;

	// Turn
	if(activeColor.size() != 1)
		return false;

	char turn = toupper(activeColor[0]);
	if(turn == 'W')
		setTurn(COLOR_WHITE);
	else if (turn == 'B')
		setTurn(COLOR_BLACK);
	else
		return false;

	// Castling
	if(castling.size() < 1 || castling.size() > 4)
		return false;

	if(castling != "-") {
		for(auto c : castling) {
			Color color = isupper(c) ? COLOR_WHITE : COLOR_BLACK;
			Piece* king = getBoard()->getKing(color);
			const int y = (color == COLOR_WHITE) ? 0 : 7;
			int x = 0;
			switch(toupper(c)) {
				case 'K':
					x = 7;
					break;
				case 'Q':
					x = 0;
					break;
				default:
					return false;
			}
			Piece* rook = getBoard()->getSquare(x, y)->getPiece();
			if(!king)
				return false;
			king->setMoves(0);
			if(rook)
				rook->setMoves(0);
		}
	}

	// En passant
	if(enPassant.size() != 2)
		return false;

	if(enPassant[0] < 'a' || enPassant[0] > 'h')
		return false;

	if(enPassant[1] < '1' || enPassant[1] > '8')
		return false;

	const char expectedRank = getTurn() == COLOR_WHITE ? '6' : '3';
	if(enPassant[1] != expectedRank)
		return false;

	if(enPassant == "-") {
		setSquareEnPassant(nullptr);
	} else {
		int x = enPassant[0] - 'a';
		int y = enPassant[1] - '1';
		setSquareEnPassant(board->getSquare(x, y));
	}

	// HalfmoveClock and fullMoveNumber
	if(halfmoveClock < 0 || fullmoveNumber < 1)
    return false;
	// TODO: what to do with halfMoveClock and fullmoveNumber?

	return true;
}

Square* GameState::getSquareEnPassant() {
	return squareEnPassant;
}

void GameState::setSquareEnPassant(Square* square) {
	squareEnPassant = square;
}

bool GameState::isLegal(Move* move) {
	// We do not call this one frequently so it is fine to compare strings and go through all the list */
	for(auto moveOption : moveOptions) {
		Move m(getBoard(), moveOption);
		if (m.getString() == move->getString())
			return true;
	}

	return false;
}

void GameState::updateOtherStuff(Move* move) {
	Piece* pieceMoved = move->getNewSquare()->getPiece();

	if(pieceMoved && pieceMoved->getType() == TYPE_PAWN) {
		int oldy = move->getOldSquare()->getY();
		int newy =  move->getNewSquare()->getY();

		// If it is a long pawn move, update square en passant
		if(abs((oldy - newy)) == 2) {
			int x =  move->getOldSquare()->getX();
			Color color = pieceMoved->getColor();
			setSquareEnPassant(getBoard()->getSquare(x, color == COLOR_WHITE ? (oldy + 1) : (oldy - 1)));
			return;
		}
	}
	setSquareEnPassant(nullptr);
}

void GameState::orderQuiesceList() {
	unsigned int val;

	for(auto& moveOption : moveOptions) {
		Move move(getBoard(), moveOption);
		Move *m = &move;

		if(m->getNewSquare()->getPiece() || (m->getOldSquare()->getPiece()->getType() == TYPE_PAWN && getSquareEnPassant() == m->getNewSquare())) {

			val = 32000;

			Piece* me = m->getOldSquare()->getPiece();
			Piece* captured = m->getNewSquare()->getPiece();
			GameState* g = m->getOldSquare()->getBoard()->getGameState();

			vector<Piece*>& oldAttackingPieces = m->getOldSquare()->getAttackingPieces(g->getOppTurn());
			vector<Piece*>& newAttackingPieces = m->getNewSquare()->getAttackingPieces(g->getOppTurn());
			vector<Piece*>& myOldGuards = m->getOldSquare()->getAttackingPieces(g->getTurn());
			vector<Piece*>& myNewGuards = m->getNewSquare()->getAttackingPieces(g->getTurn());

			me->removeAttackedSquares(m->getNewSquare());

			// Give captures importance... too good to be true so we need to check if this is real
			if(captured)
				val+= captured->getAbsoluteValue() + 30;
			else if (me->getType() == TYPE_PAWN && m->getNewSquare() == g->getSquareEnPassant())
				val+= 130;

			// if I am being attacked I should give this one importance as I can probably get out of the way and save material
			if(!oldAttackingPieces.empty()) {
				Piece* minPiece = m->getOldSquare()->getMinAttackingPiece(g->getOppTurn());
				if(myOldGuards.empty()) {
					val+= me->getAbsoluteValue();
				}
				else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) {
					val+= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
			}

			// If I will be attacked on next move better dont go there and it should be a bad move so we dont care about more combinations, right?
			if(!newAttackingPieces.empty()) {
				Piece* minPiece = m->getNewSquare()->getMinAttackingPiece(g->getOppTurn());
				Piece* minGuard = m->getNewSquare()->getMinAttackingPiece(g->getTurn());
				if(myNewGuards.empty()){
					val-= me->getAbsoluteValue();
				}
				else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) {
					val-= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
				else if((minPiece->getAbsoluteValue() < me->getAbsoluteValue() + minGuard->getAbsoluteValue()) &&
					(minGuard->getAbsoluteValue() < minPiece->getAbsoluteValue())) {
					val-= me->getAbsoluteValue() + minGuard->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
			}

			me->addAttackedSquares(m->getNewSquare());

			moveOption |= (val << 16);
		}
	}

	sort(moveOptions.begin(), moveOptions.end(), MyDataSortPredicate);
}

void GameState::orderList(unordered_map<unsigned int,int>* hisheuristics, uint16_t ttMove) {
	unsigned int val;
	
	for(auto& moveOption : moveOptions) {
		// Give the TT move highest priority
		if (ttMove != 0 &&
			(moveOption & 0xFFFFu) == ttMove) {

			moveOption = (moveOption & 0xFFFFu) | 0xFFFF0000u;
			continue;
		}

		Move move(getBoard(), moveOption);
		Move *m = &move;
		val = 32000;
		if (((moveOption&0xFFFF0000)>>16) >= 42000) {
			val+= 20;
		}

		Piece* me = m->getOldSquare()->getPiece();
		Piece* captured = m->getNewSquare()->getPiece();
		GameState* g = m->getOldSquare()->getBoard()->getGameState();

		const bool isCapture = captured != nullptr;

		const bool isEnPassant = me->getType() == TYPE_PAWN && m->getNewSquare() == g->getSquareEnPassant();

		const bool isPromotion = me->getType() == TYPE_PAWN && (m->getNewSquare()->getY() == 7 || m->getNewSquare()->getY() == 0);

		const bool isQuiet = !isCapture && !isEnPassant && !isPromotion;

		if (hisheuristics && isQuiet) {
			auto hi = hisheuristics->find(m->getHash());

			if (hi != hisheuristics->end()) {
				val += (hi->second * searchConfig.historyMaxBonus) / searchConfig.historyMaxScore;
			}
		}

		vector<Piece*>& oldAttackingPieces = m->getOldSquare()->getAttackingPieces(g->getOppTurn());
		vector<Piece*>& newAttackingPieces = m->getNewSquare()->getAttackingPieces(g->getOppTurn());
		vector<Piece*>& myOldGuards = m->getOldSquare()->getAttackingPieces(g->getTurn());
		vector<Piece*>& myNewGuards = m->getNewSquare()->getAttackingPieces(g->getTurn());

		me->removeAttackedSquares(m->getNewSquare());

		// Give captures importance... too good to be true so we need to check if this is real
		if(captured)
			val+= captured->getAbsoluteValue() + 30;
		else if (me->getType() == TYPE_PAWN && m->getNewSquare() == g->getSquareEnPassant())
			val+= 130;

		// If I am being attacked I should give this one importance  as I can probably get out of the way and save material
		if(!oldAttackingPieces.empty()) {
			Piece* minPiece = m->getOldSquare()->getMinAttackingPiece(g->getOppTurn());
			if(myOldGuards.empty()) {
				val+= me->getAbsoluteValue();
			}
			else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) { 
				val+= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
		}

		// If I will be attacked on next move better dont go there and it should be a bad move so we dont care about more combinations, right?
		if(!newAttackingPieces.empty()) {
			Piece* minPiece = m->getNewSquare()->getMinAttackingPiece(g->getOppTurn());
			Piece* minGuard = m->getNewSquare()->getMinAttackingPiece(g->getTurn());
			if(myNewGuards.empty()){
				val-= me->getAbsoluteValue();
			}
			else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) { 
				val-= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
			else if((minPiece->getAbsoluteValue() < me->getAbsoluteValue() + minGuard->getAbsoluteValue()) && (minGuard->getAbsoluteValue() < minPiece->getAbsoluteValue())) {
				val-= me->getAbsoluteValue() + minGuard->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
		}

		if(!me->getMoves() && me->getType()!= TYPE_PAWN && me->getType()!= TYPE_KING) {
			val+=30;
		}

		val+= me->getPond(m->getNewSquare()->getX(), m->getNewSquare()->getY());

		me->addAttackedSquares(m->getNewSquare());

		if(val > 0xFFFF) {
			val = 0xFFFF;
			cout << "#overflow!!!" << endl;
		}
		
		moveOption &= 0x0000FFFF;
		moveOption |= (val << 16);
	}

	sort(moveOptions.begin(), moveOptions.end(), MyDataSortPredicate);
}

MoveNode GameState::getAlphaBeta(GameState* gameState, int depth, int alpha, int beta, forward_list<Option>* topOptions, int topdepth, unordered_map<unsigned int,transTableEntry>* transTable, unordered_map<unsigned int,int>* hisheuristics, Stats* stats) {
	vector<unsigned int> sortedList;
	MoveNode node, analyzedNode;
	transTableEntry entry;
	unsigned int hash = 0;
	unsigned int lock = 0;
	Piece* king;
	
	bool betaCutoff = false;

	uint16_t bestMove = 0;
	int bestScore = std::numeric_limits<int>::min();

	node.move = 0;
	node.bestMove = 0;

	// Increment total node count
	stats->totalnodes++;

	// Prepare king to see if it is an invalid move
	king = gameState->getBoard()->getKing(gameState->getOppTurn());
	vector<Piece*>& attackingPieces = king->getSquare()->getAttackingPieces(gameState->getTurn());
	
	// Check illegal moves since we are doing Raw Options
	if(!attackingPieces.empty()) {
		node.valid = false;
		stats->illegalnodes++;
		node.eval = alpha;
		return node;
	}

	// Base case
	if (depth <= 0) {
		node.eval = getQuiesce(gameState, alpha, beta, stats);
		node.move = 0;
		node.valid = true;
		stats->leafnodes++;
		return node;
	}

	/* order the vector to help the algorithm do better cut-offs, we
	 * need to make a copy on sortedList so that deeper depths search can
	 * continue modifying the original moveOptions list
	 */
	if (gameState->searchConfig.moveOrdering) {
		uint16_t ttMove = 0;

		if (gameState->searchConfig.transpositionTable) {
			gameState->calculateHashes();

			const auto it = transTable->find(gameState->getHashKey());

			if (it != transTable->end() &&
				it->second.lock == gameState->getHashLock() &&
				it->second.valid) {

				ttMove = it->second.bestMove;
			}
		}

		gameState->orderList(gameState->searchConfig.historyHeuristic ? hisheuristics : nullptr, ttMove);
	}

 	sortedList = gameState->moveOptions;

	// Get into the alpha-beta base algorithm
	bool anyvalid = false;
	bool firstMove = true;
	for(auto moveOption : sortedList) {
		Move m(gameState->getBoard(), moveOption);
		Move* move = &m;

		const bool isCapture = move->getNewSquare()->getPiece() != nullptr;
		const bool isEnPassant = move->getOldSquare()->getPiece()->getType() == TYPE_PAWN &&
		gameState->getSquareEnPassant() == move->getNewSquare();
		const bool isPromotion = move->getOldSquare()->getPiece()->getType() == TYPE_PAWN &&
			(move->getNewSquare()->getY() == 7 || move->getNewSquare()->getY() == 0);

		const bool isQuiet = !isCapture && !isEnPassant && !isPromotion;

		gameState->makeBlindMove(move);
		gameState->calculatePartialOptions(move);

		const bool usePVS = gameState->searchConfig.principalVariation && !firstMove && beta - alpha > 1;
		const int childDepth = depth - 1;
		int childAlpha = usePVS ? -alpha - 1 : -beta;
		int childBeta = -alpha;
		auto hi = transTable->end();

		bool foundInTT = false;

		if (gameState->searchConfig.transpositionTable) {
			gameState->calculateHashes();
			hash = gameState->getHashKey();
			lock = gameState->getHashLock();

			stats->ttProbes++;
			hi = transTable->find(hash);


			if(hi != transTable->end()) {
				const auto& tt = hi->second;

				if(tt.valid && tt.lock == lock) {
					stats->ttHits++;

					if (tt.canCutoff(childDepth, childAlpha, childBeta)) {
						analyzedNode.eval = tt.eval;
						analyzedNode.valid = true;
						analyzedNode.move = 0;
						analyzedNode.bestMove = tt.bestMove;
						analyzedNode.moveString.clear();

						stats->ttCutoffs++;
						foundInTT = true;
					}
				}
			}
		}

		if(!foundInTT) {
			if(!usePVS) {
				analyzedNode = getAlphaBeta(gameState, childDepth, childAlpha, childBeta, topOptions, topdepth, transTable, hisheuristics, stats);

				if(analyzedNode.valid && gameState->searchConfig.transpositionTable) {
					entry.eval = analyzedNode.eval;
					entry.lock = lock;
					entry.depth = childDepth;
					entry.flag = transTableEntry::calculateFlag(analyzedNode.eval, childAlpha, childBeta);
					entry.valid = true;
					entry.bestMove = analyzedNode.bestMove;

					// Basic depth-preferred replacement
					auto it = transTable->find(hash);
					if (it == transTable->end() || it->second.canReplace(entry)) {
						transTable->insert_or_assign(hash, entry);
					}
				}
			} else {
				stats->pvsNullWindowSearches++;

				childAlpha = -alpha - 1;
				analyzedNode = getAlphaBeta(gameState, childDepth, childAlpha, childBeta, topOptions, topdepth, transTable, hisheuristics, stats);

				if(analyzedNode.valid && gameState->searchConfig.transpositionTable) {
					entry.eval = analyzedNode.eval;
					entry.lock = lock;
					entry.depth = childDepth;
					entry.flag = transTableEntry::calculateFlag(analyzedNode.eval, childAlpha, childBeta);
					entry.valid = true;
					entry.bestMove = analyzedNode.bestMove;

					// Basic depth-preferred replacement
					auto it = transTable->find(hash);
					if (it == transTable->end() || it->second.canReplace(entry)) {
						transTable->insert_or_assign(hash, entry);
					}
				}

				int eval = -analyzedNode.eval;
				if (analyzedNode.valid && eval > alpha && eval < beta) {
					stats->pvsResearches++;

					childAlpha = -beta;

					analyzedNode = getAlphaBeta(gameState, childDepth, childAlpha, childBeta, topOptions, topdepth, transTable, hisheuristics, stats);

					if(analyzedNode.valid && gameState->searchConfig.transpositionTable) {
						entry.eval = analyzedNode.eval;
						entry.lock = lock;
						entry.depth = childDepth;
						entry.flag = transTableEntry::calculateFlag(analyzedNode.eval, childAlpha, childBeta);
						entry.valid = true;
						entry.bestMove = analyzedNode.bestMove;

						// Basic depth-preferred replacement
						auto it = transTable->find(hash);
						if (it == transTable->end() || it->second.canReplace(entry)) {
							transTable->insert_or_assign(hash, entry);
						}
					}
				}
			}
		}

		gameState->undoMove(move);

		if (analyzedNode.valid) {
			firstMove = false;
			anyvalid = true;

			// Track the best move independently of alpha
			const int score = -analyzedNode.eval;

			if (score > bestScore) {
				bestScore = score;
				bestMove = static_cast<uint16_t>(moveOption & 0xFFFFu);
			}
		}

		if((-analyzedNode.eval) > alpha && analyzedNode.valid) {
			// Add move to topOption
			if(depth == topdepth) {
				auto& option = topOptions->emplace_front();
				option.depth = depth;
				option.path = analyzedNode.moveString;
				option.path.push_front(move->getString());
				option.eval = getTurn() == COLOR_WHITE ? -analyzedNode.eval : analyzedNode.eval;
				option.nodes = stats->totalnodes + stats->quiescenodes - stats->leafnodes;

				option.send();
			}

			node.move = moveOption;
			node.moveString.clear();
			if(analyzedNode.move)
				node.moveString = analyzedNode.moveString;
			node.moveString.push_front(move->getString());

			alpha = -analyzedNode.eval;

			// Check if this is a alpha-beta cutoff
			if(alpha >= beta) {
				stats->cutoffs++;
				betaCutoff = true;

				if (gameState->searchConfig.historyHeuristic && isQuiet) {
					const unsigned int hash = move->getHash();

					int& history = (*hisheuristics)[hash];
					const int bonus = std::min(depth * depth, searchConfig.historyMaxScore);

					history += bonus - (history * bonus) / searchConfig.historyMaxScore;
				}

				// No need to continue checking other move options since this is a cutoff
				break;
			}
		}
	}

	// Validate terminal node (checkmate or stalemate)
	if(!anyvalid) {
		stats->terminalnodes++;
		node.move = 0;
		node.valid = true;

		Piece* king = gameState->getBoard()->getKing(gameState->getTurn());
		bool kingIsAttacked = !king->getSquare()->getAttackingPieces(gameState->getOppTurn()).empty();
		node.eval = kingIsAttacked ? -(MAX_EVAL + depth) : 0;

		return node;
	}

	node.eval = bestScore;
	node.valid = true;
	node.bestMove = bestMove;
	return node;
}

int GameState::getQuiesce(GameState* gameState, int alpha, int beta, Stats* stats) {
	vector<unsigned int> sortedList;
	Move* move = nullptr;

	Piece* king = gameState->getBoard()->getKing(gameState->getTurn());
	bool inCheck = !king->getSquare()->getAttackingPieces(gameState->getOppTurn()).empty();

	stats->quiescenodes++;

	const int originalAlpha = alpha;
	int bestScore = std::numeric_limits<int>::min();
	int stand_pat = 0;
	bool deltaPruned = false;

	if (!inCheck) {

		gameState->getBoard()->calculateEval();
		stand_pat = gameState->getBoard()->getEval();

		bestScore = stand_pat;

		if(stand_pat >= beta)
			return beta;

		if(stand_pat > alpha)
			alpha = stand_pat;
	}

	gameState->orderQuiesceList();

	sortedList = gameState->moveOptions;

	bool anyLegalMove = false;

	for(auto moveOption : sortedList) {
		Move m(gameState->getBoard(), moveOption);
		move = &m;

		const bool isPawn = move->getOldSquare()->getPiece()->getType() == TYPE_PAWN;
		const bool isCapture = move->getNewSquare()->getPiece() != nullptr;
		const bool isEnPassant = isPawn && gameState->getSquareEnPassant() == move->getNewSquare();
		const bool isPromotion = isPawn && (move->getNewSquare()->getY() == 7 || move->getNewSquare()->getY() == 0);

		// Only search tactical moves unless in check
		if (!inCheck && !isCapture && !isEnPassant && !isPromotion)
			continue;

		// Delta pruning
		if (!inCheck && !isPromotion) {
			if (isCapture) {
				if (stand_pat +
					move->getNewSquare()->getPiece()->getAbsoluteValue() +
					200 < alpha) {
					deltaPruned = true;
					continue;
				}
			}
			else if (isEnPassant) {
				if (stand_pat + 300 < alpha) {
					deltaPruned = true;
					continue;
				}
			}
		}

					
		gameState->makeBlindMove(move);
		gameState->calculatePartialOptions(move);

		// Check whether the player who just moved left their own king in check
		Piece* king = gameState->getBoard()->getKing(gameState->getOppTurn());
		bool illegal = !king->getSquare()->getAttackingPieces(gameState->getTurn()).empty();

		if (illegal) {
			gameState->undoMove(move);

			stats->illegalnodes++;
			continue;
		}

		anyLegalMove = true;
		int score = -getQuiesce(gameState, -beta, -alpha, stats);

		gameState->undoMove(move);

		bestScore = std::max(bestScore, score);

		if(score >= beta) {
			return beta;
		}
		if(score > alpha)
			alpha = score;

	}

	// Checkmate
	if (inCheck && !anyLegalMove) {
		return -MAX_EVAL;
	}

	// Avoid returning an overly tight fail-low bound
	// when moves were skipped by delta pruning
	if (deltaPruned && bestScore <= originalAlpha)
		return originalAlpha;

	return bestScore;
}

unsigned int GameState::makeBestMove(unsigned int depth) {
	if(depth > 10) {
		depth = 6;
	}

	forward_list<Option> topOptions;
	Stats totalstats;
	MoveNode node;
	unsigned int best = 0;
	clock_t t1, t2;
	unordered_map <unsigned int,int> hisheuristics;
	double elapsed = 0;

	int oldeval;
	int aspiration = 20;

	for(unsigned int d = 1; d <= depth; d++){

		GameState testGame = *this;
		GameState* pTestGame = &testGame;

		pTestGame->calculateOptions();
		
		topOptions.clear();

		Stats stats;
		
		if (d > 1) {
			for(auto& moveOption : pTestGame->moveOptions) {
				if(moveOption == (best & 0x0000FFFF)) {
					moveOption |= (42000 << 16);
				}
			}
		}

		t1 = clock();
		searchStart = std::chrono::steady_clock::now();

		if(d <= 1) {
			node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);
		} else {
			node = getAlphaBeta(pTestGame, d, oldeval-aspiration, oldeval+aspiration, &topOptions, d, &transtable, &hisheuristics, &stats);
			if((node.eval > oldeval+aspiration)) {
				cout << "# Recalculating" << endl;
				testGame = *this;
				pTestGame = &testGame;
				pTestGame->calculateOptions();
				topOptions.clear();
				if (d > 1) {
					for(auto& moveOption : pTestGame->moveOptions) {
						if(moveOption == (best & 0x0000FFFF)) {
							moveOption |= (42000 << 16);
						}
					}
				}
				node = getAlphaBeta(pTestGame, d, oldeval-aspiration, MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);
				if((node.eval < oldeval-aspiration) || (!node.move)) {
					cout << "# Recalculating" << endl;
					testGame = *this;
					pTestGame = &testGame;
					pTestGame->calculateOptions();
					topOptions.clear();
					if (d > 1) {
						for(auto& moveOption : pTestGame->moveOptions) {
							if(moveOption == (best & 0x0000FFFF)) {
								moveOption |= (42000 << 16);
							}
						}
					}
					node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);
				}
			}
			else if((node.eval < oldeval-aspiration) || (!node.move)) {
				cout << "# Recalculating" << endl;
				testGame = *this;
				pTestGame = &testGame;
				pTestGame->calculateOptions();
				topOptions.clear();
				if (d > 1) {
					for(auto& moveOption : pTestGame->moveOptions) {
						if(moveOption == (best & 0x0000FFFF)) {
							moveOption |= (42000 << 16);
						}
					}
				}
				node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), oldeval+aspiration, &topOptions, d, &transtable, &hisheuristics, &stats);
				if((node.eval > oldeval+aspiration) || (!node.move)) {
					cout << "# Recalculating" << endl;
					testGame = *this;
					pTestGame = &testGame;
					pTestGame->calculateOptions();
					topOptions.clear();
					if (d > 1) {
						for(auto& moveOption : pTestGame->moveOptions) {
							if(moveOption == (best & 0x0000FFFF)) {
								moveOption |= (42000 << 16);
							}
						}
					}
					node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);
				}
			}
		}

		oldeval = node.eval;

		t2 = clock();

		elapsed+= ((double)t2-(double)t1)/(CLOCKS_PER_SEC);

		if(!node.move)
			return 0;

		Move m(pTestGame->getBoard(), node.move); 
		best = node.move;
		totalstats.update(stats);

		float eval = (getTurn() == COLOR_WHITE ? oldeval : -oldeval) / 100.0;
		cout << "# depth=" << d << ", move=" << m.getString() << ", eval=" <<
			showpos << fixed << setprecision(2) << eval << noshowpos << defaultfloat << ", nodes=" << stats.totalnodes << endl;
	}
	
	topOptions.sort(TopOptionsSortPredicate);

	Move bestMove(getBoard(), best);
	const auto bestString = bestMove.getString();

	auto previous = topOptions.before_begin();

	for (auto it = topOptions.begin(); it != topOptions.end(); ++it) {
		if (!it->path.empty() && it->path.front() == bestString) {
			it->eval = node.eval;

			if (it != topOptions.begin()) {
				topOptions.splice_after(topOptions.before_begin(), topOptions, previous);
			}

			break;
		}

		++previous;
	}

	cout << "# PV = [ ";
	auto topOption = topOptions.front();
	for(auto moveStr : topOption.path) {
		cout << moveStr << " ";
	}
	cout << "]" << endl;
	cout << "# Eval=" << showpos << fixed << setprecision(2) << topOption.eval / 100.0 << noshowpos << defaultfloat << endl;

	const uint64_t searchNodes = totalstats.totalnodes + totalstats.quiescenodes - totalstats.leafnodes;
	const double knps = searchNodes / (elapsed * 1000);
	const double ttHitRate = totalstats.ttProbes > 0 ? 100.0 * totalstats.ttHits / totalstats.ttProbes : 0.0;
	const double ttCutoffRate = totalstats.ttProbes > 0 ? 100.0 * totalstats.ttCutoffs / totalstats.ttProbes : 0.0;
	const double ttHitUtilization = totalstats.ttHits > 0 ? 100.0 * totalstats.ttCutoffs / totalstats.ttHits : 0.0;
	const uint64_t internalNodes = totalstats.totalnodes - totalstats.leafnodes - totalstats.illegalnodes - totalstats.terminalnodes;
	const double internalCutoffRate = internalNodes > 0 ? 100.0 * totalstats.cutoffs / internalNodes : 0.0;
	const double pvsResearchRate = totalstats.pvsNullWindowSearches > 0 ? 100.0 * totalstats.pvsResearches / totalstats.pvsNullWindowSearches : 0.0;

	cout << "# --- Search statistics ---" << endl;
	cout << format("# Search depth:             {:>12}\n", depth);
	cout << format("# Alpha-beta nodes:         {:>12}\n", totalstats.totalnodes);
	cout << format("# Quiescence nodes:         {:>12}\n", totalstats.quiescenodes);
	cout << format("# Leaf nodes:               {:>12}\n", totalstats.leafnodes);
	cout << format("# Total search nodes:       {:>12}\n", searchNodes);
	cout << format("# Illegal moves rejected:   {:>12}\n", totalstats.illegalnodes);
	cout << format("# Terminal nodes:           {:>12}\n", totalstats.terminalnodes);
	cout << format("# Beta cutoffs:             {:>12}\n", totalstats.cutoffs);
	cout << format("# Internal nodes:           {:>12}\n", internalNodes);
	cout << format("# Internal cutoff rate:     {:>11.2f}%\n", internalCutoffRate);
	cout << format("# PVS null-window searches: {:>12}\n", totalstats.pvsNullWindowSearches);
	cout << format("# PVS re-searches:          {:>12}\n", totalstats.pvsResearches);
	cout << format("# PVS re-search rate:       {:>11.4f}%\n", pvsResearchRate);

	cout << "# --- Transposition table ---" << endl;

	cout << format("# TT entries:               {:>12}\n", transtable.size());
	cout << format("# TT hit utilization:       {:>11.2f}%\n", ttHitUtilization);
	cout << format("# TT probes:                {:>12}\n", totalstats.ttProbes);
	cout << format("# TT hits:                  {:>12}\n", totalstats.ttHits);
	cout << format("# TT cutoffs:               {:>12}\n", totalstats.ttCutoffs);
	cout << format("# TT hit rate:              {:>11.2f}%\n", ttHitRate);
	cout << format("# TT cutoff rate:           {:>11.2f}%\n", ttCutoffRate);

	cout << "# --- Performance ---" << endl;

	cout << format("# Search time:              {:>9.2f} ms\n", elapsed*1000);
	cout << format("# Search speed:             {:>9.2f} kN/s\n", knps);

	if(!best) {
		 return 0;
	}

	Move m(getBoard(), best);
	
	makeMove(&m);

	return best;
}

bool GameState::makeMove(Move* move, bool validate) {
	// Old Square should exist, have a piece to move, and the piece should be our color
	if(!move->getOldSquare() ||
		!move->getOldSquare()->getPiece() ||
		move->getOldSquare()->getPiece()->getColor() != getTurn())
		return false;

	// Validate legal move
	if(validate && !isLegal(move)) {
		return false;
	}

	// Add move to history
	addPastMoves(move->getString());

	// Make move on the board
	move->makeMove();

	// Update other stuff like castle, en_passant, etc
	updateOtherStuff(move);
	
	// Switch turn
	setTurn(getOppTurn());

	return true;
}

bool GameState::undoMove(Move* move) {
	// Remove last move from history
	removePastMoves();

	// Undo move
	move->undoMove();

	// Switch turn
	setTurn(getOppTurn());
	
	// Restore move-generation state
    calculatePartialOptions(move);

	return true;
}

bool GameState::makeBlindMove(Move* move) {

	// Add move to history
	addPastMoves(move->getString());

	// Make move
	move->makeMove();

	// Update other stuff like castle, en_passant, etc
	updateOtherStuff(move);

	// Switch turn
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}

	return true;
}


void GameState::rebuildMoveOptions() {
	Board* b = getBoard();
	Piece* king = b->getKing(getTurn());

	assert(king != nullptr);

	moveOptions.clear();

	// Calculate king moves using updated attack information
	king->calculate();

	vector<Piece *>& ap = king->getSquare()->getAttackingPieces(getOppTurn());

	const auto attacking = ap.size();

	// Collect pseudo-legal moves
    if (attacking >= 2) {
        // Double check: only king moves are allowed
        const auto& options = *king->getMoveOptions();
        moveOptions.insert(moveOptions.end(), options.begin(), options.end());
    } else {
        const auto& ownPieces = b->getPieces(getTurn());

        for (const auto& p : ownPieces) {
            const auto& options = *p->getMoveOptions();

            moveOptions.insert(moveOptions.end(), options.begin(), options.end());
        }
    }

	// Validate king moves against X-ray attacks
	std::erase_if(moveOptions, [&](unsigned int moveId) {
		Move m(b, moveId);

		Square* from = m.getOldSquare();
		Square* to = m.getNewSquare();

		if (from->getPiece() != king)
            return false;

		for (const auto* attacker : ap) {
			const auto type = attacker->getType();
			if (type != TYPE_QUEEN && type != TYPE_ROOK && type != TYPE_BISHOP)
				continue;

			Square* enemy = attacker->getSquare();

			int dx = from->getX() - enemy->getX();
			int dy = from->getY() - enemy->getY();

			int tx = to->getX() - from->getX();
			int ty = to->getY() - from->getY();

			// Is the king moving along the same attack ray, away from the attacker?
			if (dx * ty == dy * tx && dx * tx + dy * ty > 0)
				return true;
		}

		return false;
	});

	if (attacking >= 2) {
		return;
	}

	// Validate single check
	if (attacking == 1) {
		Piece* enemy = ap.front();
		switch(enemy->getType()) {
			case TYPE_KING:
			case TYPE_PAWN:
			case TYPE_KNIGHT:
				erase_if(moveOptions, [&](unsigned int moveId) {
					Move m(b, moveId);

					Square* from = m.getOldSquare();
					Square* to = m.getNewSquare();
					Piece* piece = from->getPiece();

					// Castling is illegal while in check
					if (piece->getType() == TYPE_KING)
						return abs(to->getX() - from->getX()) == 2;

					// Normal capture of the checking piece
					if (to == enemy->getSquare())
						return false;

					// En passant capture of the checking pawn
					if (enemy->getType() == TYPE_PAWN &&
						piece->getType() == TYPE_PAWN &&
						to == getSquareEnPassant() &&
						!to->getPiece() &&
						from->getX() != to->getX()) {

						Square* capturedSquare =
							b->getSquare(to->getX(), from->getY());

						if (capturedSquare == enemy->getSquare())
							return false;
					}

					// The move does not resolve the check
					return true;
				});
				break;
			case TYPE_BISHOP:
			case TYPE_ROOK:
			case TYPE_QUEEN:
				const int kx = king->getSquare()->getX();
				const int ky = king->getSquare()->getY();

				const int ex = enemy->getSquare()->getX();
				const int ey = enemy->getSquare()->getY();

				const int diffx = kx - ex;
				const int diffy = ky - ey;

				// Direction toward the king: -1, 0, or 1
				const int dx = (diffx > 0) - (diffx < 0);
				const int dy = (diffy > 0) - (diffy < 0);

				std::unordered_set<Square*> blockingSquares;

				for (int x = ex + dx, y = ey + dy; x != kx || y != ky; x += dx, y += dy) {
					blockingSquares.insert(b->getSquare(x, y));
				}

				erase_if(moveOptions, [&](unsigned int moveId) {
					Move m(b, moveId);

					if (m.getOldSquare()->getPiece()->getType() == TYPE_KING) {
						// Castling is illegal while in check.
						return abs(m.getNewSquare()->getX() - m.getOldSquare()->getX()) == 2;
					}

					// Non-king moves must capture the attacker or block the check
					return m.getNewSquare() != enemy->getSquare() && !blockingSquares.contains(m.getNewSquare());
				});
		}
	}

	// Validate not moving other piece if allowing king check (absolute pins)
	std::erase_if(moveOptions, [&](unsigned int moveId) {
		Move m(b, moveId);

		Square* from = m.getOldSquare();
		Square* to = m.getNewSquare();
		Piece* piece = from->getPiece();

		if (piece->getType() == TYPE_KING)
			return false;

		Square* k = king->getSquare();

		// Special legality validation for en passant captures
		if (piece->getType() == TYPE_PAWN && to == getSquareEnPassant() && !to->getPiece() && from->getX() != to->getX()) {

			Square* captured = b->getSquare(to->getX(), from->getY());

			// Check sliding attacks using the resulting board occupancy
			for (int sx = -1; sx <= 1; ++sx) {
				for (int sy = -1; sy <= 1; ++sy) {
					if (sx == 0 && sy == 0)
						continue;

					const bool diagonal = sx != 0 && sy != 0;

					for (int x = k->getX() + sx, y = k->getY() + sy;
						x >= 0 && x < MAX_WIDTH && y >= 0 && y < MAX_HEIGHT;
						x += sx, y += sy) {

						Square* square = b->getSquare(x, y);

						// Both squares become empty after en passant
						if (square == from || square == captured)
							continue;

						// The destination becomes occupied by our pawn
						if (square == to)
							break;

						Piece* attacker = square->getPiece();

						if (!attacker)
							continue;

						if (attacker->getColor() != piece->getColor()) {
							const auto type = attacker->getType();

							if (type == TYPE_QUEEN ||
								(diagonal && type == TYPE_BISHOP) ||
								(!diagonal && type == TYPE_ROOK)) {
								return true;
							}
						}

						// The first occupied square blocks the ray
						break;
					}
				}
			}

			// No sliding attack against the king after en passant
			return false;
		}

		int dx = from->getX() - k->getX();
		int dy = from->getY() - k->getY();

		bool diagonal = abs(dx) == abs(dy);
		bool straight = dx == 0 || dy == 0;

		if (!diagonal && !straight)
			return false;

		int sx = (dx > 0) - (dx < 0);
		int sy = (dy > 0) - (dy < 0);

		// Check that nothing is between the king and the moving piece
		for (int x = k->getX() + sx, y = k->getY() + sy;
			x != from->getX() || y != from->getY();
			x += sx, y += sy) {

			if (b->getSquare(x, y)->getPiece())
				return false;
		}

		// Find the first piece beyond the moving piece
		for (int x = from->getX() + sx, y = from->getY() + sy;
			x >= 0 && x < MAX_WIDTH && y >= 0 && y < MAX_HEIGHT;
			x += sx, y += sy) {

			Piece* attacker = b->getSquare(x, y)->getPiece();

			if (!attacker)
				continue;

			if (attacker->getColor() == piece->getColor())
				return false;

			bool slider = diagonal ?
						attacker->getType() == TYPE_BISHOP || attacker->getType() == TYPE_QUEEN :
						attacker->getType() == TYPE_ROOK || attacker->getType() == TYPE_QUEEN;

			if (!slider)
				return false;

			// Is the destination still on the pin line?
			int tx = to->getX() - k->getX();
			int ty = to->getY() - k->getY();

			return tx * sy != ty * sx || tx * dx + ty * dy <= 0;
		}

		return false;
	});
}

void GameState::calculatePartialOptions(Move* m) {
	Square* oldS = m->getOldSquare();
	Square* newS = m->getNewSquare();
	Board* b = getBoard();
	std::array<Piece*, 32> pieces;
	size_t count = 0;
	uint64_t collected = 0;

	auto collect = [&](Piece* p) {
		if (!p)
			return;

		auto* s = p->getSquare();
		const uint64_t mask = uint64_t{1} << (s->getY() * 8 + s->getX());

		if (collected & mask)
			return;

		collected |= mask;
		pieces[count++] = p;
	};

	// Get own piece moved
	Piece* me = m->getConsumed() ? newS->getPiece() : oldS->getPiece();
	assert(me != nullptr);

	// Add pawns attacking the square en passant generated by pawn move (2-square advance)
	if(Square* square = m->getEnPassant()) {
		for (Color color : {COLOR_WHITE, COLOR_BLACK}) {
			for(auto* p : square->getAttackingPieces(color)) {
				if(p->getType() == TYPE_PAWN)
					collect(p);
			}
		}
	}

	// Move is pawn advancing two squares, add adyacent pawns that could capture en passant
	if(me->getType() == TYPE_PAWN && abs(newS->getY() - oldS->getY()) == 2) {
		if(Square* leftSquare = b->getSquare(oldS->getX()-1, newS->getY())) {
			if(Piece* piece = leftSquare->getPiece()) {
				if(piece->getType() == TYPE_PAWN)
					collect(piece); // do we need to recalculate? maybe just add the extra move option in update
			}
		}

		if(Square* rightSquare = b->getSquare(oldS->getX()+1, newS->getY())) {
			if(Piece* piece = rightSquare->getPiece()) {
				if(piece->getType() == TYPE_PAWN)
					collect(piece); // do we need to recalculate? maybe just add the extra move option in update
			}
		}
	}

	const auto affected = m->getAffectedSquares();

	// Collect pieces affected by occupancy changes.
	for (auto* square : affected) {
		for (Color color : {COLOR_WHITE, COLOR_BLACK}) {
			for (auto* p : square->getAttackingPieces(color)) {
				collect(p);
			}
		}

		// Collect moved and restored pieces.
		if (auto* p = square->getPiece()) {
			collect(p);
		}
	}
	
	// Collect pawns whose forward moves may be affected.
	for (auto* affectedSquare : affected) {
		const int x = affectedSquare->getX();
		const int y = affectedSquare->getY();

		for (Color color : {COLOR_WHITE, COLOR_BLACK}) {
			const int direction = color == COLOR_WHITE ? 1 : -1;
			const int startRank = color == COLOR_WHITE ? 1 : 6;

			for (int distance = 1; distance <= 2; ++distance) {
				const int py = y - direction * distance;

				// Double advances are only possible from the starting rank.
				if (distance == 2 && py != startRank)
					continue;

				if (Square* square = b->getSquare(x, py)) {
					if (Piece* piece = square->getPiece()) {
						if (piece->getType() == TYPE_PAWN && piece->getColor() == color) {
							collect(piece);
						}
					}
				}
			}
		}
	}

	moveOptions.clear();

	// Update move options by each piece that might be impacted by this move
	for (size_t i = 0; i < count; ++i) {
		pieces[i]->update(m);
	}

	// Generate and filter legal moves
	rebuildMoveOptions();
}

void GameState::calculateRawOptions() {
	Board* b = getBoard();
	moveOptions.clear();

	// Calculate opponent possible moves first
	const auto& opponentPieces = b->getPieces(getOppTurn());
	for(const auto& p : opponentPieces) {
		p->calculate();
	}

	// Get own move options
	const auto& ownPieces = b->getPieces(getTurn());
	for(const auto& p : ownPieces) {
		p->calculate();
		moveOptions.insert(moveOptions.begin(), p->getMoveOptions()->begin(), p->getMoveOptions()->end());
	}
}

void GameState::calculateOptions() {
	Board* b = getBoard();

	Piece* king = b->getKing(getTurn());

	assert(king != nullptr);

	moveOptions.clear();

	// Calculate opponent possible moves first
	const auto& opponentPieces = b->getPieces(getOppTurn());
	for(const auto& p : opponentPieces) {
		p->calculate();
	}

	// Calculate own pieces move options except king
	const auto& ownPieces = b->getPieces(getTurn());
	for(const auto& p : ownPieces) {
		if(p != king) {
			p->calculate();
		}
	}

	// Generate and filter legal moves
	rebuildMoveOptions();
}

void GameState::getRandomBitStrings() {
	static std::mt19937 rng(0x12345678); //use fixed seed for reproducible tests
    //static std::mt19937 rng(std::random_device{}());
    static bool initialized = false;

    if (initialized)
        return;

    for (int i = 0; i < 1000; ++i) {
        keybitstrings[i] = rng();
        lockbitstrings[i] = rng();
    }

    initialized = true;
}

void GameState::calculateHashes() {
	unsigned int hash = 0;
	unsigned int lock = 0;

	int pos;
	for(int i=0;i<MAX_WIDTH;i++)
		for(int j=0;j<MAX_HEIGHT;j++) {
			Piece* p = getBoard()->getSquare(i,j)->getPiece();
			if (p == nullptr)
				continue;

			pos = (i * MAX_HEIGHT + j) * 12;

			if (p->getColor() == COLOR_BLACK)
				pos += 6;

			switch (p->getType()) {
				case TYPE_PAWN:   pos += 0; break;
				case TYPE_BISHOP: pos += 1; break;
				case TYPE_KNIGHT: pos += 2; break;
				case TYPE_ROOK:   pos += 3; break;
				case TYPE_QUEEN:  pos += 4; break;
				case TYPE_KING:   pos += 5; break;
				default: assert(false && "Invalid piece type");
			}

			hash ^= keybitstrings[pos];
			lock ^= lockbitstrings[pos];
		}

	// Color to move
	pos = (64 * 12);
	if(getTurn() == COLOR_WHITE) {
		hash ^= keybitstrings[pos];
		lock ^= lockbitstrings[pos];
	} else {
		hash ^= keybitstrings[pos+1];
		lock ^= lockbitstrings[pos+1];
	}

	// Short castle for white
	if(getShortCastle(COLOR_WHITE)) {
		hash ^= keybitstrings[pos+2];
		lock ^= lockbitstrings[pos+2];
	} else {
		hash ^= keybitstrings[pos+3];
		lock ^= lockbitstrings[pos+3];
	}

	// Short castle for black
	if(getShortCastle(COLOR_BLACK)) {
		hash ^= keybitstrings[pos+4];
		lock ^= lockbitstrings[pos+4];
	} else {
		hash ^= keybitstrings[pos+5];
		lock ^= lockbitstrings[pos+5];
	}

	// Long castle for white
	if(getLongCastle(COLOR_WHITE)){
		hash ^= keybitstrings[pos+6];
		lock ^= lockbitstrings[pos+6];
	} else {
		hash ^= keybitstrings[pos+7];
		lock ^= lockbitstrings[pos+7];
	}

	// Long castle for black
	if(getLongCastle(COLOR_BLACK)){
		hash ^= keybitstrings[pos+8];
		lock ^= lockbitstrings[pos+8];
	} else {
		hash ^= keybitstrings[pos+9];
		lock ^= lockbitstrings[pos+9];
	}

	// Square en passant
	if(!getSquareEnPassant()) {
		hash ^= keybitstrings[pos+10];
		lock ^= lockbitstrings[pos+10];
	} else {
		hash ^= keybitstrings[pos+11+getSquareEnPassant()->getX()];
		lock ^= lockbitstrings[pos+11+getSquareEnPassant()->getX()];
	}

	setHashKey(hash);
	setHashLock(lock);
}

unsigned int GameState::getHashKey() {
	return hashkey;
}

unsigned int GameState::getHashLock() {
	return hashlock;
}

void GameState::setHashKey(unsigned int hash) {
	hashkey = hash;
}

void GameState::setHashLock(unsigned int lock) {
	hashlock = lock;
}

bool GameState::getShortCastle(Color color) {
	const int y = (color == COLOR_WHITE) ? 0 : 7;

	Piece* king = getBoard()->getKing(color);
	Piece* rook = getBoard()->getSquare(7, y)->getPiece();

	if(!king || !rook)
		return false;

	if(king->getType() != TYPE_KING || king->getColor() != color || king->getSquare() != getBoard()->getSquare(4, y))
		return false;

	if(rook->getType() != TYPE_ROOK || rook->getColor() != color)
		return false;

	return king->getMoves() == 0 && rook->getMoves() == 0;
}

bool GameState::getLongCastle(Color color) {
	const int y = (color == COLOR_WHITE) ? 0 : 7;

	Piece* king = getBoard()->getKing(color);
	Piece* rook = getBoard()->getSquare(0, y)->getPiece();

	if(!king || !rook)
		return false;

	if(king->getType() != TYPE_KING || king->getColor() != color || king->getSquare() != getBoard()->getSquare(4, y))
		return false;

	if(rook->getType() != TYPE_ROOK || rook->getColor() != color)
		return false;

	return king->getMoves() == 0 && rook->getMoves() == 0;
}

void GameState::setSearchConfig(const SearchConfig& config) {
	searchConfig = config;
}

const SearchConfig& GameState::getSearchConfig() {
	return searchConfig;
}

void GameState::clearTranspositionTable() {
    transtable.clear();
}