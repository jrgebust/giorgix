#include <iostream>
#include <iterator>
#include <cstdlib>
#include <cstdio>
#include <cmath>
#include <ctime>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <forward_list>
#include <list>
#include "gamestate.h"
#include "board.h"
#include "piece.h"
#include "square.h"
#include "move.h"	

using namespace std;

struct transTableEntry {
	unsigned int lock;
	int eval;
	bool valid;
};

class Compare {
	public:
    bool operator()(Move* m1, Move* m2) { return m1->getEval() >= m2->getEval(); }
};

bool MyDataSortPredicate(unsigned int& m1, unsigned int& m2) {
  return (m1>>16) > (m2>>16);
}

bool TopOptionsSortPredicate(Option*& o1, Option*& o2) {
  return o1->eval < o2->eval;
}

int bestEval;
unsigned int GameState::keybitstrings[1000];
unsigned int GameState::lockbitstrings[1000];
unordered_map <unsigned int,transTableEntry> transtable;
typedef pair <unsigned int, int> int_pair;
typedef pair <unsigned int, transTableEntry> tentry_pair;

struct Stats{
	int totalnodes;
	int illegalnodes;
	int leafnodes;
	int terminalnodes;
	int cutoffs;
	int transpositions;
	int quiescenodes;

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
	quiescenodes = 0;
}

void Stats::update(Stats &stats) {
	totalnodes = stats.totalnodes;
	illegalnodes = stats.illegalnodes;
	leafnodes = stats.leafnodes;
	terminalnodes = stats.terminalnodes;
	cutoffs = stats.cutoffs;
	transpositions = stats.transpositions;
	quiescenodes = stats.quiescenodes;
}

GameState::GameState() {
	setBoard(new Board());
	getBoard()->setInitialPosition();
	setTurn(COLOR_WHITE);
	squareEnPassant = NULL;
}

GameState::GameState(Color turn) {
	setBoard(new Board());
	getBoard()->setInitialPosition();
	setTurn(turn);
	squareEnPassant = NULL;
}

void GameState::copyObj(const GameState& gSource) {
	/* TODO: is this algorithm better than copying each square and each piece? */

	Board* sourceBoard = gSource.board; 	
	GameState* origin = sourceBoard->getGameState(); 

	setBoard(new Board());
	
	setTurn(origin->getTurn());
	
	forward_list<Piece*>* whitePieces = origin->getBoard()->getPieces(COLOR_WHITE);
	forward_list<Piece*>* blackPieces = origin->getBoard()->getPieces(COLOR_BLACK);

	forward_list<Piece*>::iterator i;
	forward_list<Square*>::iterator si;

	for(i = whitePieces->begin(); i != whitePieces->end(); i++) {
		Piece* p = *i;
		Square* s = getBoard()->getSquare(p->getSquare()->getX(), p->getSquare()->getY());
		switch(p->getType()) {
			case TYPE_PAWN:
				s->setPiece(new Pawn(s, p->getColor()));
				break;
			case TYPE_BISHOP:
				s->setPiece(new Bishop(s, p->getColor()));
				break;
			case TYPE_KNIGHT:
				s->setPiece(new Knight(s, p->getColor()));
				break;
			case TYPE_ROOK:
				s->setPiece(new Rook(s, p->getColor()));
				break;
			case TYPE_QUEEN:
				s->setPiece(new Queen(s, p->getColor()));
				break;
			case TYPE_KING:
				s->setPiece(new King(s, p->getColor()));
				getBoard()->setKing(p->getColor(), s->getPiece());
				break;
		}
		s->getPiece()->setMoves(p->getMoves());
	}

	for(i = blackPieces->begin(); i != blackPieces->end(); i++) {
		Piece* p = *i;
		Square* s = getBoard()->getSquare(p->getSquare()->getX(), p->getSquare()->getY());
		switch(p->getType()) {
			case TYPE_PAWN:
				s->setPiece(new Pawn(s, p->getColor()));
				break;
			case TYPE_BISHOP:
				s->setPiece(new Bishop(s, p->getColor()));
				break;
			case TYPE_KNIGHT:
				s->setPiece(new Knight(s, p->getColor()));
				break;
			case TYPE_ROOK:
				s->setPiece(new Rook(s, p->getColor()));
				break;
			case TYPE_QUEEN:
				s->setPiece(new Queen(s, p->getColor()));
				break;
			case TYPE_KING:
				s->setPiece(new King(s, p->getColor()));
				getBoard()->setKing(p->getColor(), s->getPiece());
				break;
		}
		s->getPiece()->setMoves(p->getMoves());
	}

	//Board* sourceBoard = gSource.board;
	squareEnPassant = NULL;
	Square *sOrigin = gSource.squareEnPassant;
	if(sOrigin) {
		Square* s = getBoard()->getSquare(sOrigin->getX(), sOrigin->getY());
		setSquareEnPassant(s);
	}

	getBoard()->setEval(origin->getBoard()->getEval());
}

GameState::GameState(const GameState& gSource) {
	copyObj(gSource);
}

GameState& GameState::operator= (const GameState& gSource) {
	copyObj(gSource);
	return *this;
}

GameState::~GameState() {
	/* TODO: check if delete is fine */
	delete getBoard();
	setBoard(NULL);
}

Board* GameState::getBoard() {
	return board;
}

void GameState::setBoard(Board* board) {
	this->board = board;
	if(board)
		board->setGameState(this);
}

Color GameState::getTurn() {
	return turn;
}

Color GameState::getOppTurn() {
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
	pastMoves.pop_back();
}

list<string>* GameState::getPastMoves() {
	return &pastMoves;
}

void GameState::addMoveOptions(unsigned int move) {
	moveOptions.push_front(move);
}

void GameState::removeMoveOptions(unsigned int move) {
	moveOptions.remove(move);
}

forward_list<unsigned int>* GameState::getMoveOptions() {
	return &moveOptions;
}

void GameState::displayBoard() {
	getBoard()->display();
}

void GameState::displayPastMoves() {
	list<string>::iterator i;
	cout << "#PastMoves=[ ";
	for(i=pastMoves.begin(); i != pastMoves.end(); i++) {
		string s = *i;
		cout << s << " "; 
	}
	cout << "]" << endl;
}

void GameState::displayMoveOptions() {
	forward_list<unsigned int>::iterator i;
	cout << "#MoveOptions=[ ";
	for(i=moveOptions.begin(); i != moveOptions.end(); i++) {
		Move m(getBoard(), (*i));
		cout << m.getString() << " ";
	}
	cout << "]" << endl;
}

Square* GameState::getSquareEnPassant() {
	return squareEnPassant;
}

void GameState::setSquareEnPassant(Square* square) {
	if(getSquareEnPassant())
		getSquareEnPassant()->setEnPassant(false);
	if(square)	
		square->setEnPassant(true);
	this->squareEnPassant = square;
}

bool GameState::isLegal(Move* move) {
	/* We do not call this one frequently so it is fine to
	 * compare strings and go through all the list */
	forward_list<unsigned int>::iterator i;
	displayMoveOptions();
	for(i=moveOptions.begin(); i != moveOptions.end(); i++) {
		Move m(getBoard(), (*i));
		if (m.getString() == move->getString()) return true;
	}

	return false;
}

void GameState::updateOtherStuff(Move* move) {
	Piece* pieceMoved = move->getNewSquare()->getPiece();

	if(pieceMoved && pieceMoved->getType() == TYPE_PAWN) {
		int oldy = move->getOldSquare()->getY();
		int newy =  move->getNewSquare()->getY();

		/* if it is a long pawn move, update square en passant */
		if(abs((oldy - newy)) == 2) {
			int x =  move->getOldSquare()->getX();
			Color color = pieceMoved->getColor();
			setSquareEnPassant(getBoard()->getSquare(
				x,
				color == COLOR_WHITE ? (oldy + 1) : (oldy - 1)));
			return;
		}
	}
	setSquareEnPassant(NULL);
}

int GameState::getNumberOptions() {
	return 0;
	//moveOptions.size();
}

void GameState::orderQuiesceList() {
	forward_list<unsigned int>::iterator i;
	unsigned int val;
	unordered_map<unsigned int,int>::iterator hi;

	for(i = moveOptions.begin(); i != moveOptions.end(); i++) {
		Move move(getBoard(), (*i));
		Move *m = &move;

		if(m->getNewSquare()->getPiece() || (m->getOldSquare()->getPiece()->getType() == TYPE_PAWN && getSquareEnPassant() == m->getNewSquare())) {

			val = 32000;

			Piece* me = m->getOldSquare()->getPiece();
			Piece* captured = m->getNewSquare()->getPiece();
			GameState* g = m->getOldSquare()->getBoard()->getGameState();

			forward_list<Piece*>* oldAttackingPieces = m->getOldSquare()->getAttackingPieces(g->getOppTurn());
			forward_list<Piece*>* newAttackingPieces = m->getNewSquare()->getAttackingPieces(g->getOppTurn());
			forward_list<Piece*>* myOldGuards = m->getOldSquare()->getAttackingPieces(g->getTurn());
			forward_list<Piece*>* myNewGuards = m->getNewSquare()->getAttackingPieces(g->getTurn());

			me->removeAttackedSquares(m->getNewSquare());

			/* give captures importance... too good to be true so we
			* need to check if this is real
			*/
			if(captured)
				val+= captured->getAbsoluteValue();
			else if (me->getType() == TYPE_PAWN && m->getNewSquare() == g->getSquareEnPassant())
				val+= 100;

			/* if I am being attacked  I should give this one importance
			* as I can probably get out of the way and save material.
			*/
			if(!oldAttackingPieces->empty()) {
				Piece* minPiece = getPieceMinVal(oldAttackingPieces);
				if(myOldGuards->empty()) {
					val+= me->getAbsoluteValue();
				}
				else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) {
					val+= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
			}

			/* If I will be attacked on next move better dont go there
			* and it should be a bad move so we dont care about more
			* combinations, right?
			*/
			if(!newAttackingPieces->empty()) {
				Piece* minPiece = getPieceMinVal(newAttackingPieces);
				Piece* minGuard = getPieceMinVal(myNewGuards);
				if(myNewGuards->empty()){
					val-= me->getAbsoluteValue();
				}
				else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) {
					val-= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
				else if(minPiece->getAbsoluteValue() < me->getAbsoluteValue() + minGuard->getAbsoluteValue()) {
					val-= me->getAbsoluteValue() + minGuard->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
			}

			me->addAttackedSquares(m->getNewSquare());

			*i|=(val << 16);

		}
	}

	moveOptions.sort(MyDataSortPredicate);
}

void GameState::orderList(unordered_map<unsigned int,int>* hisheuristics) {
	forward_list<unsigned int>::iterator i;
	unsigned int val;
	unordered_map<unsigned int,int>::iterator hi;

	for(i = moveOptions.begin(); i != moveOptions.end(); i++) {
		Move move(getBoard(), (*i));
		Move *m = &move;
		val = 32000;
		if ((((*i)&0xFFFF0000)>>16) >= 42000) {
			continue;
		}

		if(hisheuristics) {
			unsigned int hash = m->getHash();
			hi = hisheuristics->find(hash);
			if(hi != hisheuristics->end()) {
				val+= 1000 - hi->second*3/2;
				//val+= hi->second;
			}
		}
		
		Piece* me = m->getOldSquare()->getPiece();
		Piece* captured = m->getNewSquare()->getPiece();
		GameState* g = m->getOldSquare()->getBoard()->getGameState();

		forward_list<Piece*>* oldAttackingPieces = m->getOldSquare()->getAttackingPieces(g->getOppTurn());
		forward_list<Piece*>* newAttackingPieces = m->getNewSquare()->getAttackingPieces(g->getOppTurn());
		forward_list<Piece*>* myOldGuards = m->getOldSquare()->getAttackingPieces(g->getTurn());
		forward_list<Piece*>* myNewGuards = m->getNewSquare()->getAttackingPieces(g->getTurn());

		me->removeAttackedSquares(m->getNewSquare());

		/* give captures importance... too good to be true so we
		 * need to check if this is real
		 */
		if(captured)
			val+= captured->getAbsoluteValue();
		else if (me->getType() == TYPE_PAWN && m->getNewSquare() == g->getSquareEnPassant())
			val+= 100;

		/* if I am being attacked  I should give this one importance
		 * as I can probably get out of the way and save material.
		 */
		if(!oldAttackingPieces->empty()) {
			Piece* minPiece = getPieceMinVal(oldAttackingPieces);
			if(myOldGuards->empty()) {
				val+= me->getAbsoluteValue();
			}
			else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) { 
				val+= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
		}

		/* If I will be attacked on next move better dont go there
		 * and it should be a bad move so we dont care about more
		 * combinations, right?
		 */
		if(!newAttackingPieces->empty()) {
			Piece* minPiece = getPieceMinVal(newAttackingPieces);
			Piece* minGuard = getPieceMinVal(myNewGuards);
			if(myNewGuards->empty()){
				val-= me->getAbsoluteValue();
			}
			else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) { 
				val-= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
			else if(minPiece->getAbsoluteValue() < me->getAbsoluteValue() + minGuard->getAbsoluteValue()) {
				val-= me->getAbsoluteValue() + minGuard->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
		}

		me->addAttackedSquares(m->getNewSquare());

		/*Move* move = new Move(g->getBoard(), m->getString());
		makeBlindMove(move);
		calculatePartialOptions(move);
		forward_list<Square*>::iterator sqi;
		forward_list<Square*>* aSquares = me->getAttackedSquares();
		for(sqi = aSquares->begin(); sqi != aSquares->end(); sqi++) {
			Square* s = *sqi;
			if(getBoard()->getKing(getTurn()) == s->getPiece())
				val+= 1000; 
		}
		undoMove(move);
		calculatePartialOptions(move);*/

		*i|=(val << 16);

		//cout << "move=" << m->getString() << ", eval=" << val << endl;
		//m->setEval(val);
	}

	moveOptions.sort(MyDataSortPredicate);
}


/* TODO: make it work with a sorted set so we don't have to search for it */
Piece* GameState::getPieceMinVal(forward_list<Piece*>* pieces) {
	forward_list<Piece*>::iterator i;
	int min = MAX_EVAL;
	Piece* winner;
	for(i = pieces->begin(); i != pieces->end(); i++) {
		Piece* p = *i;
		if(p->getAbsoluteValue() < min) {
			winner = p;
			min = p->getAbsoluteValue();
		}
	}
	return winner;
}

MoveNode GameState::getAlphaBeta(GameState* gameState, int depth, int alpha, int beta, forward_list<Option*>* topOptions, int topdepth, unordered_map<unsigned int,transTableEntry>* transTable, unordered_map<unsigned int,int>* hisheuristics, Stats* stats) {
	forward_list<unsigned int> sortedList;
	forward_list<Piece*>* attackingPieces;
	forward_list<unsigned int>::iterator i;
	unordered_map<unsigned int,transTableEntry>::iterator hi;
	MoveNode node, analyzedNode;
	transTableEntry entry;
	unsigned int hash, lock;
	Piece* king;
	
	Move* move = NULL;
	node.move = 0;

	/* increment total node count */
	stats->totalnodes++;

	/* prepare king to see if it is an invalid move */
	king = gameState->getBoard()->getKing(gameState->getOppTurn());
	attackingPieces = king->getSquare()->getAttackingPieces(gameState->getTurn());
	
	/* check illegal moves since we are doing Raw Options */
	if(!attackingPieces->empty()) {
		node.valid = false;
		stats->illegalnodes++;
		return node;
	}

	/* order the forward_list to help the algorithm do better cut-offs, we
	 * need to make a copy on sortedList so that deeper depths search can
	 * continue modifying the original moveOptions list
	 */
// 	if(depth == topdepth) {
// 		cout << "before, ";
// 		gameState->displayMoveOptions();
// 	}
 	gameState->orderList(hisheuristics);
// 	if(1 == topdepth && depth==topdepth) {
// 		for(i = gameState->moveOptions.begin(); i != gameState->moveOptions.end(); i++) {
// 			Move m(gameState->getBoard(), (*i));
// 			cout << "Move=" << m.getString() << ", eval=" << (*i >> 16) << endl;
// 		}
// 		cout << "after, ";
// 		gameState->displayMoveOptions();
// 	}
 	sortedList = gameState->moveOptions;

	/* everything deeper than 0 we can just return since we will do
	 * quiescence search instead
	 */
	if(depth < 0) {
		node.valid = true;
		return node;
	}

	/* get into the alpha-beta base algorithm */
		bool anyvalid = false;
		for(i = sortedList.begin(); i != sortedList.end(); i++) {
			Move m(gameState->getBoard(), (*i));
			Move* move = &m;

			//cout << "depth=" << depth << ", move=" << move->getString() << endl;

			gameState->makeBlindMove(move);
			gameState->calculatePartialOptions(move);

			hash = gameState->getHash() ^ keybitstrings[900+(depth-1)];
			lock = gameState->getLock() ^ lockbitstrings[900+(depth-1)];
			hi = transTable->find(hash);
			if(hi != transTable->end() && ((*hi).second).lock == lock) {
				analyzedNode.eval = ((*hi).second).eval;
				analyzedNode.valid = ((*hi).second).valid;
				stats->transpositions++;
			}
			else {
				analyzedNode = getAlphaBeta(gameState, (depth-1), -beta, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);
				
				entry.eval = analyzedNode.eval;
				entry.lock = lock;
				entry.valid = analyzedNode.valid;
				transTable->insert(tentry_pair(hash, entry));
			}
			//analyzedNode = getAlphaBeta(gameState, (depth-1), -beta, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);

			gameState->undoMove(move);
			gameState->calculatePartialOptions(move);
			
			if(depth==topdepth)
			{
					Option* o = new Option();
					if(!analyzedNode.moveString.empty())
						o->path = analyzedNode.moveString;
					o->path.push_front(move->getString());
					o->eval = -analyzedNode.eval;
					topOptions->push_front(o);
			}

			if(analyzedNode.valid) {
				anyvalid = true;
				/* base case */
				if(depth == 0) {
					//gameState->getBoard()->calculateEval();
					//node.eval = gameState->getBoard()->getEval();
					node.eval = getQuiesce(gameState, alpha, beta, stats);
					node.move = 0;
					node.valid = true;
					stats->leafnodes++;
					return node;
				}
			}
			
			if((-analyzedNode.eval) > alpha && analyzedNode.valid) {
				node.move = (*i);
				node.moveString.clear();
				if(analyzedNode.move)
					node.moveString = analyzedNode.moveString;
				node.moveString.push_front(move->getString());
				alpha = -analyzedNode.eval;

				if(alpha >= beta) {
					stats->cutoffs++;
					hisheuristics->insert(int_pair(move->getHash(), (alpha-beta)));
					break;
				}
			}
		}
		
		if(!anyvalid) {
			/* validate terminal node (checkmate or draw) */
			Piece* king = gameState->getBoard()->getKing(gameState->getTurn());
			if(!king->getSquare()->getAttackingPieces(gameState->getOppTurn())->empty()) {
				node.eval = -(MAX_EVAL+depth);
			}
			else {
				node.eval = 0;
			}
			stats->terminalnodes++;
			node.move = 0;
			node.valid = true;
			return node;
		}
	
		node.eval = alpha;
		node.valid = true;
		return node;
}

int GameState::getQuiesce(GameState* gameState, int alpha, int beta, Stats* stats) {
	forward_list<unsigned int> sortedList;
	forward_list<unsigned int>::iterator i;
	Move* move = NULL;

	gameState->getBoard()->calculateEval();
	int stand_pat = gameState->getBoard()->getEval();

	stats->quiescenodes++;

	if(stand_pat >= beta)
		return beta;
	if(stand_pat > alpha)
		alpha = stand_pat;

	if(gameState->getPastMoves()->size() >= 4) {
		//gameState->displayPastMoves();
	}

	gameState->orderQuiesceList();
// 	for(i = gameState->moveOptions.begin(); i != gameState->moveOptions.end(); i++) {
// 		Move m(gameState->getBoard(), (*i));
// 		cout << "Move=" << m.getString() << ", eval=" << (*i >> 16) << endl;
// 	}
	//cout << "after, ";
	//gameState->displayMoveOptions();

	
	sortedList = gameState->moveOptions;

	for(i = sortedList.begin(); i != sortedList.end(); i++) {
		Move m(gameState->getBoard(), (*i));
		move = &m;
		if(move->getNewSquare()->getPiece() || (move->getOldSquare()->getPiece()->getType() == TYPE_PAWN && gameState->getSquareEnPassant() == move->getNewSquare())) {
			//cout << "Trying move " << move->getString() << endl;

			if(move->getNewSquare()->getPiece()) {
				if(stand_pat + move->getNewSquare()->getPiece()->getAbsoluteValue() + 200 < alpha) {
					continue;
				}
			}
			else if (move->getOldSquare()->getPiece()->getType() == TYPE_PAWN && gameState->getSquareEnPassant() == move->getNewSquare()) {
				if(stand_pat + 300 < alpha) {
					continue;
				}
			}
					
			gameState->makeBlindMove(move);
			gameState->calculatePartialOptions(move);

			int score = -getQuiesce(gameState, -beta, -alpha, stats);

			gameState->undoMove(move);
			gameState->calculatePartialOptions(move);

			if(score >= beta) {
				return beta;
			}
			if(score > alpha)
				alpha = score;
		}
	}
	return alpha;
}

unsigned int GameState::makeBestMove() {
	int depth = 4;
	forward_list<unsigned int>::iterator i;
	forward_list<Option*> topOptions;
	forward_list<Option*>::iterator ti;
	forward_list<string>::iterator si;
	Stats totalstats;
	MoveNode node;
	unsigned int best;
	clock_t t1, t2;
	unordered_map <unsigned int,int> hisheuristics;
	double elapsed = 0;
	
	for(int d = 1; d <= depth; d++){

		GameState testGame = *this;
		GameState* pTestGame = &testGame;

		pTestGame->calculateOptions();
		
		topOptions.clear();

		Stats stats;
		
		if (d > 1) {
			for(i = pTestGame->moveOptions.begin(); i != pTestGame->moveOptions.end(); i++) {
				if(*i == (best & 0x0000FFFF)) {
					*i|= (42000 << 16);
				}
			}
		}

		t1 = clock();
		
		node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);

		t2 = clock();

		elapsed+= ((double)t2-(double)t1)/(CLOCKS_PER_SEC);

		if(!node.move)
			return NULL;

		Move m(pTestGame->getBoard(), node.move); 
		best = node.move;
		totalstats.update(stats);

		cout << "depth=" << d << ", move=" << m.getString() << ", nodes=" << stats.totalnodes << endl;
	}
	
	topOptions.sort(TopOptionsSortPredicate);

	Option* o;
	Move bestMove(getBoard(), best);
	forward_list<string> path;
	for(ti = topOptions.begin(); ti != topOptions.end(); ti++) {
		o = *ti;
		if(o->path.front() == bestMove.getString()) {
			path = o->path;
			break;
		}
	}
	topOptions.remove(o);

	o = new Option();
	o->eval = node.eval;
	o->path = path;
	topOptions.push_front(o);

	cout << "PV = [ ";
	forward_list<string> spath = topOptions.front()->path;
	for(si = spath.begin(); si != spath.end(); si++) {
			string s = *si;
			cout << s << " ";
		}
	cout << "]" << endl;

	//cout << "options=" << moveOptions.size() << endl;
	cout << "total nodes=" << totalstats.totalnodes << endl;
	cout << "illegal nodes=" << totalstats.illegalnodes << endl;
	cout << "terminal nodes=" << totalstats.terminalnodes << endl;
	cout << "leaf nodes=" << totalstats.leafnodes << endl;
	cout << "quiesce nodes=" << totalstats.quiescenodes << endl;
	cout << "cut-offs=" << totalstats.cutoffs << endl;
	cout << "transpositions=" << totalstats.transpositions << endl;
	cout << "time elapsed=" << elapsed*1000 << "msecs" << endl;
	cout << "knods/s=" << (int)(totalstats.totalnodes)/(elapsed*1000) << endl;
	
	/*
	int c = 0;
	for(ti = topOptions.begin(); ti != topOptions.end(); ti++) {
		Option* o = *ti;
		cout << "5 " << o->eval << " 0 0 ";
		for(si = o->path.begin(); si != o->path.end(); si++) {
			string s = *si;
			cout << s << " ";
		}
		cout << endl;
		c++;
	}*/

	if(!best) {
		 return NULL;
	}

	Move m(getBoard(), best);
	
	makeMove(&m);

	return best;
}

int GameState::makeMove(Move* move) {

	if(!move->getOldSquare())
		return -1;
	
	if(!move->getOldSquare()->getPiece())
		return -1;

	if(move->getOldSquare()->getPiece()->getColor() != getTurn())
		return -1;

	/* validate move */
	if(!isLegal(move))
		return -1;

	/* add move to history */
	addPastMoves(move->getString());

	/* make move */
	move->makeMove();

	/* update other stuff like castle, en_passant, etc */
	updateOtherStuff(move);
	
	/* switch turn */
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}

	cout << "here end of makeMove!!" << endl;

	return 0;
}

int GameState::undoMove(Move* move) {

	/* remove move(last) from history */
	removePastMoves();

	/* undo move */
	move->undoMove();

	/* switch turn */
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}
	
	return 0;
}

int GameState::makeBlindMove(Move* move) {

	/* add move to history */
	addPastMoves(move->getString());

	/* make move */
	move->makeMove();

	/* update other stuff like castle, en_passant, etc */
	updateOtherStuff(move);

	/* switch turn */
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}

	return 0;
}

void GameState::calculatePartialOptions(Move* m) {
	Square* oldS = m->getOldSquare();
	Square* newS = m->getNewSquare();
	Board* b = getBoard();
	forward_list<Piece*>::iterator i;
	forward_list<Piece*> pieces, *own;
	Piece* me = NULL;

	/* get own piece moved */
	if(!oldS->getPiece())
		me = newS->getPiece();
	else
		me = oldS->getPiece();

	if(b->getGameState()->getSquareEnPassant()) {
		pieces = *b->getGameState()->getSquareEnPassant()->getAttackingPieces(COLOR_WHITE);
		for(i = pieces.begin(); i != pieces.end(); i++) {
			Piece* p = *i;
			if(p->getType() == TYPE_PAWN)
				p->calculate();
		}

		pieces = *b->getGameState()->getSquareEnPassant()->getAttackingPieces(COLOR_BLACK);
		for(i = pieces.begin(); i != pieces.end(); i++) {
			Piece* p = *i;
			if(p->getType() == TYPE_PAWN)
				p->calculate();
		}
	}

	if(m->getEnPassant()) {
		pieces = *m->getEnPassant()->getAttackingPieces(COLOR_WHITE);
		for(i = pieces.begin(); i != pieces.end(); i++) {
			Piece* p = *i;
			if(p->getType() == TYPE_PAWN)
				p->calculate();
		}

		pieces = *m->getEnPassant()->getAttackingPieces(COLOR_BLACK);
		for(i = pieces.begin(); i != pieces.end(); i++) {
			Piece* p = *i;
			if(p->getType() == TYPE_PAWN)
				p->calculate();
		}
	}

	if(me->getType() == TYPE_PAWN && abs(newS->getY() - oldS->getY()) == 2) {
		if(b->getSquare(oldS->getX()-1, newS->getY()) && b->getSquare(oldS->getX()-1, newS->getY())->getPiece() && b->getSquare(oldS->getX()-1, newS->getY()) && b->getSquare(oldS->getX()-1, newS->getY())->getPiece()->getType() == TYPE_PAWN) {
			b->getSquare(oldS->getX()-1, newS->getY())->getPiece()->calculate();
		}
			
		if(b->getSquare(oldS->getX()+1, newS->getY()) && b->getSquare(oldS->getX()+1, newS->getY())->getPiece() && b->getSquare(oldS->getX()+1, newS->getY()) && b->getSquare(oldS->getX()+1, newS->getY())->getPiece()->getType() == TYPE_PAWN) {
			b->getSquare(oldS->getX()+1, newS->getY())->getPiece()->calculate();
		}
	}
	 
	pieces = *oldS->getAttackingPieces(COLOR_WHITE);
	for(i = pieces.begin(); i != pieces.end(); i++) {
		Piece* p = *i;
		p->calculate();
	}

	pieces = *oldS->getAttackingPieces(COLOR_BLACK);
	for(i = pieces.begin(); i != pieces.end(); i++) {
		Piece* p = *i;
		p->calculate();
	}

	pieces = *newS->getAttackingPieces(COLOR_WHITE);
	for(i = pieces.begin(); i != pieces.end(); i++) {
		Piece* p = *i;
		p->calculate();
	}

	pieces = *newS->getAttackingPieces(COLOR_BLACK);
	for(i = pieces.begin(); i != pieces.end(); i++) {
		Piece* p = *i;
		p->calculate();
	}

	me->calculate();

	int oldx = oldS->getX();
	int oldy = oldS->getY();
	int newx = newS->getX();
	int newy = newS->getY();

	/* check king castle movements */
	Piece* king = NULL;
	king = b->getKing(getTurn());
	if(me != king) {
		king->calculate();
		/*int kingx = king->getSquare()->getX();
		int kingy = king->getSquare()->getY();
		if((!king->getMoves() && (oldy == kingy || newy == kingy)) || !king->getSquare()->getAttackingPieces(getOppTurn())->empty())
			king->calculate();*/
		//if(king->getColor()==COLOR_WHITE) { cout << "kingmoves="; king->displayMoveOptions(); }
	}

	king = b->getKing(getOppTurn());
	if(me != king) {
		king->calculate();
		/*int kingx = king->getSquare()->getX();
		int kingy = king->getSquare()->getY();
		if((!king->getMoves() && (oldy == kingy || newy == kingy)) || !king->getSquare()->getAttackingPieces(getTurn())->empty())
			king->calculate();*/
		//if(king->getColor()==COLOR_WHITE) { cout << "kingmoves="; king->displayMoveOptions(); }
	}
	
	/* calculate pawn moves on same file as old and new square */
	for(int i = -2; i<3; i++) {
	if(b->getSquare(oldx, oldy+i) && b->getSquare(oldx, oldy+i)->getPiece() && b->getSquare(oldx, oldy+i)->getPiece()->getType() == TYPE_PAWN && i != 0)
		b->getSquare(oldx, oldy+i)->getPiece()->calculate();
	if(b->getSquare(newx, newy+i) && b->getSquare(newx, newy+i)->getPiece() && b->getSquare(newx, newy+i)->getPiece()->getType() == TYPE_PAWN && i != 0)
		b->getSquare(newx, newy+i)->getPiece()->calculate();
	}

	moveOptions.clear();

	own = getBoard()->getPieces(getTurn());
	for(i=own->begin(); i != own->end(); i++) {
		Piece *p = *i;
		forward_list<unsigned int> pieceMoveOptions = *(p->getMoveOptions());
		/*cout << p->getLongString() << ":";
		p->displayMoveOptions();*/
		moveOptions.merge(pieceMoveOptions);
	}
	//displayMoveOptions();
}

void GameState::calculateRawOptions() {
	forward_list<Piece *>::iterator ip;
	forward_list<Piece *>* lp;
	Board* b = getBoard();
	
	moveOptions.clear();

	/* calculate opponent possible moves first */
	lp = b->getPieces(getOppTurn());
	for(ip=lp->begin(); ip != lp->end(); ip++) {
		Piece *p = *ip;
		p->calculate();
	}

	/* get own move options */
	lp = b->getPieces(getTurn());
	for(ip=lp->begin(); ip != lp->end(); ip++) {
		Piece *p = *ip;
		p->calculate();
		forward_list<unsigned int> pieceMoveOptions = *(p->getMoveOptions());
		moveOptions.merge(pieceMoveOptions);
	}
}

/* TODO: improve king check validation cycles
 */
void GameState::calculateOptions() {
	forward_list<Piece *>::iterator ip;
	forward_list<unsigned int>::iterator im;
	forward_list<Square *>::iterator is;
	forward_list<Piece *>* lp;
	forward_list<Square *>* ls;
	Board* b = getBoard();
	Piece* king = b->getKing(getTurn());
	moveOptions.clear();

	/* calculate opponent possible moves first */
	lp = b->getPieces(getOppTurn());
	for(ip=lp->begin(); ip != lp->end(); ip++) {
		Piece *p = *ip;
		p->calculate();
	}

	king->calculate();
	forward_list<unsigned int> kingOptions = *(king->getMoveOptions());
	forward_list<Piece *>* ap = king->getSquare()->getAttackingPieces(getOppTurn());

	int attacking = 0;

	for(ip = ap->begin(); ip != ap->end(); ip++) {
		attacking++;
	}

	if(attacking >= 2) {
		moveOptions.merge(kingOptions);
		return;
	}

	/* Get own move options */
	lp = b->getPieces(getTurn());
	for(ip=lp->begin(); ip != lp->end(); ip++) {
		Piece *p = *ip;
		if(p != king) {
			p->calculate();
		}
		forward_list<unsigned int> pieceMoveOptions = *(p->getMoveOptions());
		moveOptions.merge(pieceMoveOptions);
	}

	/* Validate king check */
	if(attacking == 1) {
		forward_list<unsigned int> mOptions;
		Piece* enemy = ap->front();
		switch(enemy->getType()) {
			case TYPE_KING:
			case TYPE_PAWN:
			case TYPE_KNIGHT:
				mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
				for(im=mOptions.begin(); im != mOptions.end(); im++) {
					Move move(getBoard(), (*im));
					Move* m = &move;
					if(m->getOldSquare()->getPiece()->getType() != TYPE_KING && enemy->getSquare() != m->getNewSquare()) {
						removeMoveOptions((*im));
					}
					else if (m->getOldSquare()->getPiece()->getType() == TYPE_KING && abs(m->getNewSquare()->getX() - m->getOldSquare()->getX()) == 2) {
						removeMoveOptions((*im));
					}
				}
				break;
			case TYPE_BISHOP:
			case TYPE_ROOK:
			case TYPE_QUEEN:
				ls = enemy->getAttackedSquares();
				mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
				for(im=mOptions.begin(); im != mOptions.end(); im++) {
					Move move(getBoard(), (*im));
					Move* m = &move;
					bool saved = false;
					for(is=ls->begin(); is != ls->end(); is++) {
						Square* s = *is;
						//bishop squares
						if(((s->getX() < king->getSquare()->getX() && s->getX() > enemy->getSquare()->getX()) ||
							(s->getX() > king->getSquare()->getX() && s->getX() < enemy->getSquare()->getX())) &&
							((s->getY() < king->getSquare()->getY() && s->getY() > enemy->getSquare()->getY()) ||
							(s->getY() > king->getSquare()->getY() && s->getY() < enemy->getSquare()->getY()))) {
							if(s == m->getNewSquare()) saved = true;
						}
						//rook squares
						if(((s->getX() < king->getSquare()->getX() && s->getX() > enemy->getSquare()->getX()) ||
							(s->getX() > king->getSquare()->getX() && s->getX() < enemy->getSquare()->getX())) &&
							(s->getY() == king->getSquare()->getY())) {
							if(s == m->getNewSquare()) saved = true;
						}
						if(((s->getY() < king->getSquare()->getY() && s->getY() > enemy->getSquare()->getY()) ||
							(s->getY() > king->getSquare()->getY() && s->getY() < enemy->getSquare()->getY())) &&
							(s->getX() == king->getSquare()->getX())) {
							if(s == m->getNewSquare()) saved = true;
						}
					}
					if(m->getOldSquare()->getPiece()->getType() != TYPE_KING && enemy->getSquare() != m->getNewSquare() && !saved) {
						removeMoveOptions((*im));
					}
				}

				/* Check king corner case */
				/* TODO: find a better way */
				int diffx = king->getSquare()->getX() - enemy->getSquare()->getX();
				int diffy = king->getSquare()->getY() - enemy->getSquare()->getY();
				if((enemy->getType() == TYPE_BISHOP) || (enemy->getType() == TYPE_QUEEN && (diffx && diffy)))
					for(im=kingOptions.begin(); im != kingOptions.end(); im++) {
						Move move(getBoard(), (*im));
						Move* m = &move;
						if(abs(m->getNewSquare()->getX()-enemy->getSquare()->getX()) == abs(m->getNewSquare()->getY()-enemy->getSquare()->getY())) {
							if(m->getNewSquare() != enemy->getSquare())  {
								removeMoveOptions((*im));
							}
						} else if (abs(m->getNewSquare()->getX() - m->getOldSquare()->getX()) == 2) {
							removeMoveOptions((*im));
						}
					}
				else if (enemy->getType() == TYPE_ROOK || (enemy->getType() == TYPE_QUEEN && ((!diffx && diffy) || (diffx && !diffy)))) {
					for(im = kingOptions.begin(); im != kingOptions.end(); im++) {
						Move move(getBoard(), (*im));
						Move* m = &move;
						if((m->getNewSquare()->getX()==enemy->getSquare()->getX()) || m->getNewSquare()->getY()==enemy->getSquare()->getY()) {
							if(m->getNewSquare() != enemy->getSquare()) {
								removeMoveOptions((*im));
							}
						} else if (abs(m->getNewSquare()->getX() - m->getOldSquare()->getX()) == 2) {
							removeMoveOptions((*im));
						}
					}
				}
				break;

		}
	}

	/* Validate not moving if allowing king check */
	forward_list<unsigned int> mOptions = moveOptions;
	for(im=mOptions.begin(); im != mOptions.end(); im++) {
		Move move(getBoard(), (*im));
		Move* m = &move;
		Piece* p = m->getOldSquare()->getPiece();
		if(p->getType() != TYPE_KING) {
			forward_list<Piece *>* ap = p->getSquare()->getAttackingPieces(getOppTurn());
			if(!ap->empty()) {
				forward_list<Piece *>::iterator i;
				for(i = ap->begin(); i != ap->end(); i++) {
					Piece* op = *i;
					bool foundOne = false;					
					switch(op->getType()) {
						default:
							break;
						case TYPE_BISHOP:
						case TYPE_ROOK:
						case TYPE_QUEEN:
							int diffx = p->getSquare()->getX() - op->getSquare()->getX();
							int diffy = p->getSquare()->getY() - op->getSquare()->getY();
							int s1 = diffx > 0 ? 1 : -1;
							int s2 = diffy > 0 ? 1 : -1;		
							if((op->getType() == TYPE_BISHOP) || (op->getType() == TYPE_QUEEN && (diffx && diffy))) {
								for(int i = 1; i < MAX_WIDTH; i++) {
									Square* s = b->getSquare(op->getSquare()->getX()+(i*s1), op->getSquare()->getY()+(i*s2));
									if(s && s != m->getNewSquare()) {
										if(s == king->getSquare()) {
												foundOne=true;
												break;
										}
										else if(s->getPiece() && s->getPiece() != p)
												break;
									}
									else {
										break;
									}
								}
							}
							else {
								for(int i = 1; i < MAX_WIDTH; i++) {
									if(diffx) {
										Square* s = b->getSquare(op->getSquare()->getX()+(i*s1), op->getSquare()->getY());
										if(s && s != m->getNewSquare()) {
											if(s == king->getSquare()) {
													foundOne=true;
													break;
											}
											else if(s->getPiece() && s->getPiece() != p)
													break;
										}
										else {
											break;
										}
									}
									if(diffy) {
										Square* s = b->getSquare(op->getSquare()->getX(), op->getSquare()->getY()+(i*s2));
										if(s && s != m->getNewSquare()) {
											if(s == king->getSquare()) {
													foundOne=true;
													break;
											}
											else if(s->getPiece() && s->getPiece() != p)
													break;
										}
										else {
											break;
										}
									}
								}
							}
						
							
							break;
					}

					if(foundOne && (m->getNewSquare()->getPiece() && m->getNewSquare()->getPiece() != op)) {
						removeMoveOptions((*im));
						break;
					}
				}
			}
			
		}
	}
	
}

void GameState::getRandomBitStrings() {
		srand(time(NULL));

		if(GameState::keybitstrings[0] != 0)
			return;
		int i = 0;
		while (i < 1000) {
			unsigned int r = rand();
			bool found=false;
			for(int j = 0; j < i; j++) {
				if(GameState::keybitstrings[j] == r) {
					found = true;
					break;
				}
			}
			if(!found) {
				GameState::keybitstrings[i] = r;
				i++;
			}
		}

		if(GameState::lockbitstrings[0] != 0)
			return;
		i = 0;
		while (i < 1000) {
			unsigned int r = rand();
			bool found=false;
			for(int j = 0; j < i; j++) {
				if(GameState::lockbitstrings[j] == r) {
					found = true;
					break;
				}
			}
			if(!found) {
				GameState::lockbitstrings[i] = r;
				i++;
			}
		}
}

unsigned int GameState::getHash() {
	unsigned int hash = 0;
	int pos;
	for(int i=0;i<MAX_WIDTH;i++)
		for(int j=0;j<MAX_HEIGHT;j++) {
			pos = (i*MAX_WIDTH+j)*13;
			Piece* p = getBoard()->getSquare(i,j)->getPiece();
			if(p != NULL) {
				if(p->getColor() == COLOR_BLACK)
					pos+=6;
				if(p->getType() == TYPE_PAWN)
					pos+=1;
				if(p->getType() == TYPE_BISHOP)
					pos+=2;
				if(p->getType() == TYPE_KNIGHT)
					pos+=3;
				if(p->getType() == TYPE_ROOK)
					pos+=4;
				if(p->getType() == TYPE_QUEEN)
					pos+=5;
				if(p->getType() == TYPE_KING)
					pos+=6;
			}
			hash = hash ^ keybitstrings[pos];
		}

	/* color to move */	
	pos = (64 * 13);
	if(getTurn() == COLOR_WHITE)
		hash = hash ^ keybitstrings[pos];
	else
		hash = hash ^ keybitstrings[pos+1];

	/* short castle for white */	
	if(getShortCastle(COLOR_WHITE))
		hash = hash ^ keybitstrings[pos+2];
	else 
		hash = hash ^ keybitstrings[pos+3];

	/* short castle for black */
	if(getShortCastle(COLOR_BLACK))
		hash = hash ^ keybitstrings[pos+4];
	else 
		hash = hash ^ keybitstrings[pos+5];

	/* long castle for white */
	if(getLongCastle(COLOR_WHITE))
		hash = hash ^ keybitstrings[pos+6];
	else 
		hash = hash ^ keybitstrings[pos+7];

	/* long castle for black */
	if(getLongCastle(COLOR_BLACK))
		hash = hash ^ keybitstrings[pos+8];
	else 
		hash = hash ^ keybitstrings[pos+9];

	/* square en passant */
	if(!getSquareEnPassant())
		hash = hash ^ keybitstrings[pos+10];
	else 
		hash = hash ^ keybitstrings[pos+11+getSquareEnPassant()->getX()];

	return hash;
}

unsigned int GameState::getLock() {
	unsigned int hash = 0;
	int pos;
	for(int i=0;i<MAX_WIDTH;i++)
		for(int j=0;j<MAX_HEIGHT;j++) {
			pos = (i*MAX_WIDTH+j)*13;
			Piece* p = getBoard()->getSquare(i,j)->getPiece();
			if(p != NULL) {
				if(p->getColor() == COLOR_BLACK)
					pos+=6;
				if(p->getType() == TYPE_PAWN)
					pos+=1;
				if(p->getType() == TYPE_BISHOP)
					pos+=2;
				if(p->getType() == TYPE_KNIGHT)
					pos+=3;
				if(p->getType() == TYPE_ROOK)
					pos+=4;
				if(p->getType() == TYPE_QUEEN)
					pos+=5;
				if(p->getType() == TYPE_KING)
					pos+=6;
			}
			hash = hash ^ lockbitstrings[pos];
		}

	/* color to move */	
	pos = (64 * 13);
	if(getTurn() == COLOR_WHITE)
		hash = hash ^ lockbitstrings[pos];
	else
		hash = hash ^ lockbitstrings[pos+1];

	/* short castle for white */	
	if(getShortCastle(COLOR_WHITE))
		hash = hash ^ lockbitstrings[pos+2];
	else 
		hash = hash ^ lockbitstrings[pos+3];

	/* short castle for black */
	if(getShortCastle(COLOR_BLACK))
		hash = hash ^ lockbitstrings[pos+4];
	else 
		hash = hash ^ lockbitstrings[pos+5];

	/* long castle for white */
	if(getLongCastle(COLOR_WHITE))
		hash = hash ^ lockbitstrings[pos+6];
	else 
		hash = hash ^ lockbitstrings[pos+7];

	/* long castle for black */
	if(getLongCastle(COLOR_BLACK))
		hash = hash ^ lockbitstrings[pos+8];
	else 
		hash = hash ^ lockbitstrings[pos+9];

	/* square en passant */
	if(!getSquareEnPassant())
		hash = hash ^ lockbitstrings[pos+10];
	else 
		hash = hash ^ lockbitstrings[pos+11+getSquareEnPassant()->getX()];

	return hash;
}

bool GameState::getShortCastle(Color color) {
	Piece* king = getBoard()->getKing(color);
	Piece* rook = getBoard()->getSquare(7,((color == COLOR_WHITE) ? 0 : 7))->getPiece();

	if(!rook || rook->getType() != TYPE_ROOK)
		return false;
	
	if(king->getMoves() == 0 && rook->getMoves() == 0)
		return true;

	return false;
}

bool GameState::getLongCastle(Color color) {
	Piece* king = getBoard()->getKing(color);
	Piece* rook = getBoard()->getSquare(0,((color == COLOR_WHITE) ? 0 : 7))->getPiece();

	if(!rook || rook->getType() != TYPE_ROOK)
		return false;
	
	if(king->getMoves() == 0 && rook->getMoves() == 0)
		return true;

	return false;
}